/* The RatchetRelay\Cluster classes: nodes, data groups, settings and the founding of a cluster. */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <unistd.h>

#include "php.h"
#include "Zend/zend_enum.h"
#include "Zend/zend_exceptions.h"
#include "ext/spl/spl_exceptions.h"
#include "php_ratchet.h"

/* Room for "what failed" texts that name a group or a node. */
#define WHAT_MAX (RRC_NODE_HOST_MAX + RRC_TOPIC_NAME_MAX + 96)

/* How often a wait reads the state again. */
#define WAIT_STEP_US 50000

_Static_assert(RRC_HEALTH_OK == 0 && RRC_HEALTH_DEGRADED == 1 && RRC_HEALTH_UNHEALTHY == 2,
               "state_cases is in value order");
_Static_assert(RRC_HEALTH_EXT_MISSING == 1 && RRC_HEALTH_APPLY_STOPPED == 2 &&
                   RRC_HEALTH_GROUP_NOT_OPEN == 4 && RRC_HEALTH_CLUSTER_HELD_OUT == 8 &&
                   RRC_HEALTH_LOG_FULL == 16,
               "reason_cases is in bit order");

static const char *const state_cases[] = {"Ok", "Degraded", "Unhealthy"};
static const char *const reason_cases[] = {"ExtensionMissing", "ApplyStopped", "GroupNotOpen",
                                           "ClusterHeldOut", "LogFull"};

#define REASON_COUNT 5u
#define REASON_KNOWN ((1u << REASON_COUNT) - 1u)

/* Property helpers. The classes are final and have no parent, so the class is the scope. */

#define SET_LONG(zv, name, v) \
	zend_update_property_long(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (zend_long) (v))
#define SET_BOOL(zv, name, v) \
	zend_update_property_bool(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (v) ? 1 : 0)
#define SET_STRING(zv, name, s) \
	zend_update_property_string(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (s))
#define SET_NULL(zv, name) zend_update_property_null(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name))
#define SET_ZVAL(zv, name, value) \
	zend_update_property(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (value))

/* Set a property to a new value that the property then owns. */
static void set_owned(zval *obj, const char *name, size_t len, zval *value)
{
	zend_update_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, value);
	zval_ptr_dtor(value);
}

/* Read a property. NULL with an exception when it is not set. */
static zval *get(zval *obj, const char *name, size_t len, zval *rv)
{
	zval *zv = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, 0, rv);

	return EG(exception) ? NULL : zv;
}

/* The constructors of the service objects: the extension makes them, a program does not. */
#define PRIVATE_CONSTRUCTOR(cls)      \
	ZEND_METHOD(cls, __construct)     \
	{                                 \
		ZEND_PARSE_PARAMETERS_NONE(); \
	}

/* The constructors of the result values, which a test uses to fake a server. */
#define VALUE_CONSTRUCTOR(cls)                                     \
	ZEND_METHOD(cls, __construct)                                  \
	{                                                              \
		ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU); \
	}

PRIVATE_CONSTRUCTOR(RatchetRelay_Cluster_Cluster)
PRIVATE_CONSTRUCTOR(RatchetRelay_Cluster_Nodes)
PRIVATE_CONSTRUCTOR(RatchetRelay_Cluster_DataGroups)
PRIVATE_CONSTRUCTOR(RatchetRelay_Cluster_Settings)
VALUE_CONSTRUCTOR(RatchetRelay_Cluster_NodeInfo)
VALUE_CONSTRUCTOR(RatchetRelay_Cluster_NodeHealth)
VALUE_CONSTRUCTOR(RatchetRelay_Cluster_ClusterHealth)
VALUE_CONSTRUCTOR(RatchetRelay_Cluster_DataGroupInfo)
VALUE_CONSTRUCTOR(RatchetRelay_Cluster_SettingResult)

/* The service objects */

ZEND_METHOD(RatchetRelay_Client, cluster)
{
	ZEND_PARSE_PARAMETERS_NONE();

	if (!ratchet_client_check_open(Z_OBJ_P(ZEND_THIS))) {
		RETURN_THROWS();
	}

	ratchet_service_new(return_value, ratchet_ce_cluster, Z_OBJ_P(ZEND_THIS));
}

static void cluster_service(INTERNAL_FUNCTION_PARAMETERS, zend_class_entry *ce)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client = ratchet_service_client(ZEND_THIS);

	if (client == NULL) {
		RETURN_THROWS();
	}

	ratchet_service_new(return_value, ce, client);
}

ZEND_METHOD(RatchetRelay_Cluster_Cluster, nodes)
{
	cluster_service(INTERNAL_FUNCTION_PARAM_PASSTHRU, ratchet_ce_nodes);
}

ZEND_METHOD(RatchetRelay_Cluster_Cluster, groups)
{
	cluster_service(INTERNAL_FUNCTION_PARAM_PASSTHRU, ratchet_ce_data_groups);
}

ZEND_METHOD(RatchetRelay_Cluster_Cluster, settings)
{
	cluster_service(INTERNAL_FUNCTION_PARAM_PASSTHRU, ratchet_ce_settings);
}

/* The connection of the client of a service object. NULL with an exception. */
static rrc_conn_t *service_acquire(zval *this, zend_object **client)
{
	*client = ratchet_service_client(this);

	return *client != NULL ? ratchet_client_acquire(*client) : NULL;
}

/* Check a timeout argument. False with a ValueError. */
static bool timeout_check(zend_long timeout_ms, uint32_t arg_num)
{
	if (timeout_ms < 1 || timeout_ms > UINT32_MAX) {
		zend_argument_value_error(arg_num, "must be from 1 to %u", UINT32_MAX);
		return false;
	}

	return true;
}

/* The time after which a wait of timeout_ms is over. */
static zend_hrtime_t deadline_in(zend_long timeout_ms)
{
	return zend_hrtime() + (zend_hrtime_t) timeout_ms * 1000000u;
}

/* Health and nodes */

static void health_new(zval *rv, int state, uint32_t reasons)
{
	zval zstate, list;
	const char *name = state >= 0 && state <= RRC_HEALTH_UNHEALTHY ? state_cases[state] : "Unknown";

	object_init_ex(rv, ratchet_ce_node_health);
	ZVAL_OBJ(&zstate, zend_enum_get_case_cstr(ratchet_ce_health_state, name));
	SET_ZVAL(rv, "state", &zstate);

	array_init(&list);

	for (uint32_t i = 0; i < REASON_COUNT; i++) {
		if (reasons & (1u << i)) {
			zval c;

			ZVAL_OBJ_COPY(&c, zend_enum_get_case_cstr(ratchet_ce_health_reason, reason_cases[i]));
			add_next_index_zval(&list, &c);
		}
	}

	set_owned(rv, ZEND_STRL("reasons"), &list);
	SET_LONG(rv, "unknownReasonBits", reasons & ~REASON_KNOWN);
}

static void node_info_new(zval *rv, const rrc_node_t *n)
{
	zval address, health;

	object_init_ex(rv, ratchet_ce_node_info);
	SET_LONG(rv, "id", n->id);
	ratchet_node_address_new(&address, n->host, n->port);
	set_owned(rv, ZEND_STRL("address"), &address);
	SET_BOOL(rv, "voting", n->voting);
	SET_BOOL(rv, "readOnly", n->read_only);
	SET_BOOL(rv, "answeringNode", n->self);
	health_new(&health, n->state, n->reasons);
	set_owned(rv, ZEND_STRL("health"), &health);

	if (n->report_age_ms == RRC_NODE_REPORT_NONE) {
		SET_NULL(rv, "healthReportAgeMs");
	} else {
		SET_LONG(rv, "healthReportAgeMs", n->report_age_ms);
	}

	SET_BOOL(rv, "groupNotOpen", n->group_not_open);
}

static void node_list_new(zval *rv, const rrc_node_t *nodes, size_t count)
{
	array_init_size(rv, (uint32_t) count);

	for (size_t i = 0; i < count; i++) {
		zval info;

		node_info_new(&info, &nodes[i]);
		add_next_index_zval(rv, &info);
	}
}

/* Ok, Degraded, Unknown, Unhealthy: the higher, the worse. */
static int state_rank(int state)
{
	switch (state) {
		case RRC_HEALTH_OK:
			return 0;

		case RRC_HEALTH_DEGRADED:
			return 1;

		case RRC_HEALTH_UNHEALTHY:
			return 3;

		default:
			return 2;
	}
}

ZEND_METHOD(RatchetRelay_Cluster_Cluster, health)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	rrc_node_t *nodes = NULL;
	size_t count = 0;
	rrc_status_t rc = rrc_node_list(conn, &nodes, &count);

	if (!ratchet_client_finish(client, rc, "list the nodes", 0)) {
		RETURN_THROWS();
	}

	int worst = count > 0 ? RRC_HEALTH_OK : RRC_HEALTH_UNKNOWN;

	for (size_t i = 0; i < count; i++) {
		if (state_rank(nodes[i].state) > state_rank(worst)) {
			worst = nodes[i].state;
		}
	}

	zval zstate, list;
	const char *name = worst >= 0 && worst <= RRC_HEALTH_UNHEALTHY ? state_cases[worst] : "Unknown";

	object_init_ex(return_value, ratchet_ce_cluster_health);
	ZVAL_OBJ(&zstate, zend_enum_get_case_cstr(ratchet_ce_health_state, name));
	SET_ZVAL(return_value, "worstState", &zstate);
	node_list_new(&list, nodes, count);
	set_owned(return_value, ZEND_STRL("nodes"), &list);

	rrc_node_free(nodes);
}

/* These work on a Nodes, DataGroups or Settings object and on the Cluster object: each holds the
   client. */
static void nodes_list(INTERNAL_FUNCTION_PARAMETERS)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	rrc_node_t *nodes = NULL;
	size_t count = 0;
	rrc_status_t rc = rrc_node_list(conn, &nodes, &count);

	if (!ratchet_client_finish(client, rc, "list the nodes", 0)) {
		RETURN_THROWS();
	}

	node_list_new(return_value, nodes, count);
	rrc_node_free(nodes);
}

static void nodes_health(INTERNAL_FUNCTION_PARAMETERS)
{
	zval *node = NULL;
	zend_string *host = NULL;
	zend_long port = 0;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(node, ratchet_ce_node_address)
	ZEND_PARSE_PARAMETERS_END();

	if (node != NULL && !ratchet_node_address_read(node, &host, &port)) {
		RETURN_THROWS();
	}

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	int state = RRC_HEALTH_UNKNOWN;
	uint32_t reasons = 0;

	if (node != NULL) {
		/* A connection of its own to that node: the connection of the client stays where it is. */
		char what[WHAT_MAX];
		rrc_options_t opts;
		rrc_conn_t *own = NULL;
		int server_error = RRC_SRV_NONE;

		snprintf(what, sizeof(what), "read the health of node %s:%u", ZSTR_VAL(host),
		         (unsigned) port);
		ratchet_client_options(client, conn, &opts);
		opts.host = ZSTR_VAL(host);
		opts.port = (uint16_t) port;

		rrc_status_t rc = rrc_connect_ex(&opts, &own, &server_error);

		if (rc == RRC_OK) {
			rc = rrc_health(own, &state, &reasons);
			server_error = rc == RRC_ERR_SERVER ? rrc_last_server_error(own) : RRC_SRV_NONE;
			rrc_close(own);
		}

		if (rc != RRC_OK) {
			ratchet_throw_status(rc, server_error, NULL, what);
			RETURN_THROWS();
		}

		health_new(return_value, state, reasons);
		return;
	}

	rrc_status_t rc = rrc_health(conn, &state, &reasons);

	if (!ratchet_client_finish(client, rc, "read the health of the node", 0)) {
		RETURN_THROWS();
	}

	health_new(return_value, state, reasons);
}

/* What a wait on the node list waits for. */
enum { WANT_MEMBER, WANT_VOTER, WANT_GONE };

/*
 * A read of a wait after an accepted change got NO_LEADER, BUSY or STOPPING: the node did not take
 * it. The library answers that at once and no longer waits out an election, which a change such
 * as a leader transfer or a promotion can start. The change stands, so the wait reads again until
 * its deadline.
 */
static bool read_not_taken(const rrc_conn_t *conn, rrc_status_t rc)
{
	return rc == RRC_ERR_SERVER && conn != NULL && rrc_not_taken(rc, rrc_last_server_error(conn));
}

/*
 * After the leader accepted a membership change: read the node list until it shows the change.
 * With rv, the row of the node is stored there. False with an exception: a failed read, or a
 * ChangePendingException when timeout_ms passed first.
 */
static bool node_wait(zend_object *client, rrc_conn_t *conn, int32_t id, int want,
                      zend_long timeout_ms, const char *what, zval *rv)
{
	zend_hrtime_t deadline = deadline_in(timeout_ms);

	for (;;) {
		rrc_node_t *nodes = NULL;
		size_t count = 0;
		rrc_status_t rc = rrc_node_list(conn, &nodes, &count);

		if (!read_not_taken(conn, rc)) {
			if (!ratchet_client_finish(client, rc, what, 0)) {
				return false;
			}

			const rrc_node_t *found = NULL;

			for (size_t i = 0; i < count; i++) {
				if (nodes[i].id == id) {
					found = &nodes[i];
					break;
				}
			}

			bool done = want == WANT_GONE
			                ? found == NULL
			                : found != NULL && (want == WANT_MEMBER || found->voting);

			if (done) {
				if (rv != NULL && found != NULL) {
					node_info_new(rv, found);
				}

				rrc_node_free(nodes);
				return true;
			}

			rrc_node_free(nodes);
		}

		if (zend_hrtime() >= deadline) {
			zend_throw_exception_ex(
			    ratchet_ce_change_pending_exception, 0,
			    "%s: the leader accepted the change, but the node list did not show it in "
			    ZEND_LONG_FMT " ms",
			    what, timeout_ms);
			return false;
		}

		usleep(WAIT_STEP_US);
	}
}

/* Add a node: the member list to the node first, then the add on the leader, then the wait. */
static void nodes_add(INTERNAL_FUNCTION_PARAMETERS, zval *node, bool read_only, int want,
                      zend_long timeout_ms)
{
	zend_string *host = NULL;
	zend_long port = 0;

	if (!ratchet_node_address_read(node, &host, &port)) {
		RETURN_THROWS();
	}

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	rrc_options_t base;
	rrc_found_joiner_t joined = {0};

	snprintf(what, sizeof(what), "add node %s:%u", ZSTR_VAL(host), (unsigned) port);
	ratchet_client_options(client, conn, &base);

	rrc_status_t rc = rrc_found_joiner(conn, &base, ZSTR_VAL(host), (uint16_t) port, &joined);

	if (rc == RRC_ERR_ARG) {
		if (joined.voters < 2) {
			zend_throw_exception_ex(
			    spl_ce_LogicException, 0,
			    "%s: the cluster has %u voters and needs 2 or more to take a node (a standalone "
			    "server cannot grow): nothing was changed",
			    what, joined.voters);
		} else {
			zend_throw_exception_ex(spl_ce_LogicException, 0,
			                        "%s: the cluster has the most members it can have: nothing "
			                        "was changed",
			                        what);
		}

		RETURN_THROWS();
	}

	if (rc == RRC_ERR_SERVER && joined.server_error == RRC_SRV_NOT_FORMING) {
		zend_object *e = zend_throw_exception_ex(
		    ratchet_ce_node_holds_member_list_exception, 0,
		    "%s: the node does not wait to be founded, it holds a member list: wipe its data "
		    "folder and start it again; nothing was changed",
		    what);

		zend_update_property(ratchet_ce_node_holds_member_list_exception, e, ZEND_STRL("node"),
		                     node);
		RETURN_THROWS();
	}

	if (rc == RRC_ERR_SERVER && joined.server_error != RRC_SRV_NONE) {
		/* The new node refused, on a connection of its own. */
		ratchet_throw_status(rc, joined.server_error, NULL, what);
		RETURN_THROWS();
	}

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	int32_t id = 0;

	rc = rrc_node_add(conn, ZSTR_VAL(host), (uint16_t) port, read_only, &id);

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	if (!node_wait(client, conn, id, want, timeout_ms, what, return_value)) {
		RETURN_THROWS();
	}
}

ZEND_METHOD(RatchetRelay_Cluster_Nodes, add)
{
	zval *node, *wait_for = NULL;
	zend_long timeout_ms = 60000;

	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_OBJECT_OF_CLASS(node, ratchet_ce_node_address)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS(wait_for, ratchet_ce_wait_for)
		Z_PARAM_LONG(timeout_ms)
	ZEND_PARSE_PARAMETERS_END();

	if (!timeout_check(timeout_ms, 3)) {
		RETURN_THROWS();
	}

	bool voter = wait_for != NULL &&
	             zend_string_equals_literal(Z_STR_P(zend_enum_fetch_case_name(Z_OBJ_P(wait_for))),
	                                        "Voter");

	nodes_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, node, false, voter ? WANT_VOTER : WANT_MEMBER,
	          timeout_ms);
}

ZEND_METHOD(RatchetRelay_Cluster_Nodes, addReadOnly)
{
	zval *node;
	zend_long timeout_ms = 60000;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(node, ratchet_ce_node_address)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(timeout_ms)
	ZEND_PARSE_PARAMETERS_END();

	if (!timeout_check(timeout_ms, 2)) {
		RETURN_THROWS();
	}

	nodes_add(INTERNAL_FUNCTION_PARAM_PASSTHRU, node, true, WANT_MEMBER, timeout_ms);
}

/* Promote or remove a member, then wait until the node list shows it. */
static void nodes_change(INTERNAL_FUNCTION_PARAMETERS, bool remove)
{
	zval *node;
	zend_long timeout_ms = 60000;
	zend_string *host = NULL;
	zend_long port = 0;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(node, ratchet_ce_node_address)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(timeout_ms)
	ZEND_PARSE_PARAMETERS_END();

	if (!timeout_check(timeout_ms, 2) || !ratchet_node_address_read(node, &host, &port)) {
		RETURN_THROWS();
	}

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	int32_t id = 0;
	rrc_status_t rc = remove ? rrc_node_drop(conn, ZSTR_VAL(host), (uint16_t) port, &id)
	                         : rrc_node_promote(conn, ZSTR_VAL(host), (uint16_t) port, &id);

	snprintf(what, sizeof(what), "%s node %s:%u", remove ? "remove" : "promote", ZSTR_VAL(host),
	         (unsigned) port);

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	if (!node_wait(client, conn, id, remove ? WANT_GONE : WANT_VOTER, timeout_ms, what,
	               remove ? NULL : return_value)) {
		RETURN_THROWS();
	}
}

ZEND_METHOD(RatchetRelay_Cluster_Nodes, promote)
{
	nodes_change(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

ZEND_METHOD(RatchetRelay_Cluster_Nodes, remove)
{
	nodes_change(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

/* Data groups */

static void group_info_new(zval *rv, const rrc_group_t *g)
{
	zval members, voters, learners, tags;
	const rrc_node_t *leader = NULL;

	object_init_ex(rv, ratchet_ce_data_group_info);
	SET_STRING(rv, "name", g->name);

	array_init(&members);
	array_init(&voters);
	array_init(&learners);

	for (size_t i = 0; i < g->member_count; i++) {
		zval info;

		node_info_new(&info, &g->members[i]);
		Z_ADDREF(info);
		add_next_index_zval(&members, &info);
		add_next_index_zval(g->members[i].voting ? &voters : &learners, &info);

		if (g->members[i].leader && leader == NULL) {
			leader = &g->members[i];
		}
	}

	if (leader != NULL) {
		zval info;

		node_info_new(&info, leader);
		set_owned(rv, ZEND_STRL("leader"), &info);
	} else {
		SET_NULL(rv, "leader");
	}

	set_owned(rv, ZEND_STRL("members"), &members);
	set_owned(rv, ZEND_STRL("voters"), &voters);
	set_owned(rv, ZEND_STRL("learners"), &learners);
	SET_LONG(rv, "topicCount", g->topic_count);
	SET_LONG(rv, "txlogBytes", g->txlog_bytes);

	if (g->zone[0] != '\0') {
		SET_STRING(rv, "zoneFilter", g->zone);
	} else {
		SET_NULL(rv, "zoneFilter");
	}

	array_init(&tags);

	for (size_t i = 0; i < g->tag_count && i < RRC_TAGS_MAX; i++) {
		add_next_index_string(&tags, g->tags[i]);
	}

	set_owned(rv, ZEND_STRL("tagFilters"), &tags);
	SET_BOOL(rv, "clusterGroup", g->is_cluster);
	SET_BOOL(rv, "defaultGroup", g->is_default);
	SET_BOOL(rv, "degraded", g->degraded);
	SET_BOOL(rv, "hostedByAnsweringNode", g->hosted);
	SET_BOOL(rv, "leaderTransferRunning", g->transferring);
}

static void groups_list(INTERNAL_FUNCTION_PARAMETERS)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	rrc_group_t *groups = NULL;
	size_t count = 0;
	rrc_status_t rc = rrc_group_list(conn, &groups, &count);

	if (!ratchet_client_finish(client, rc, "list the data groups", 0)) {
		RETURN_THROWS();
	}

	array_init_size(return_value, (uint32_t) count);

	for (size_t i = 0; i < count; i++) {
		zval info;

		group_info_new(&info, &groups[i]);
		add_next_index_zval(return_value, &info);
	}

	rrc_group_free(groups);
}

ZEND_METHOD(RatchetRelay_Cluster_DataGroups, transferLeader)
{
	zend_string *group, *host = NULL;
	zval *to = NULL;
	zend_long timeout_ms = 60000, port = 0;

	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_PATH_STR(group)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(to, ratchet_ce_node_address)
		Z_PARAM_LONG(timeout_ms)
	ZEND_PARSE_PARAMETERS_END();

	if (ZSTR_LEN(group) == 0 || ZSTR_LEN(group) > RRC_TOPIC_NAME_MAX) {
		zend_argument_value_error(1, "must have 1 to %u bytes", (unsigned) RRC_TOPIC_NAME_MAX);
		RETURN_THROWS();
	}

	if (!timeout_check(timeout_ms, 3) ||
	    (to != NULL && !ratchet_node_address_read(to, &host, &port))) {
		RETURN_THROWS();
	}

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	rrc_leader_transfer_t started = {0};
	rrc_status_t rc = rrc_leader_transfer(conn, ZSTR_VAL(group), host != NULL ? ZSTR_VAL(host) : NULL,
	                                      (uint16_t) port, &started);

	snprintf(what, sizeof(what), "transfer the leader of group %s", ZSTR_VAL(group));

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	int32_t leader_id = 0;

	rc = rrc_group_wait_leader(conn, ZSTR_VAL(group), started.node_id, (uint32_t) timeout_ms,
	                           &leader_id);

	if (rc == RRC_ERR_TIMEOUT) {
		/* The wait of the library ended, not a read: the connection is as good as before. */
		zend_throw_exception_ex(ratchet_ce_change_pending_exception, 0,
		                        "%s: the transfer to node %d started, but was not over in "
		                        ZEND_LONG_FMT " ms",
		                        what, (int) started.node_id, timeout_ms);
		RETURN_THROWS();
	}

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	if (leader_id != started.node_id) {
		zend_class_entry *ce = ratchet_ce_leader_transfer_failed_exception;
		zend_object *e = leader_id != 0
		                     ? zend_throw_exception_ex(
		                           ce, 0, "%s: the transfer to node %d ended with node %d as the leader",
		                           what, (int) started.node_id, (int) leader_id)
		                     : zend_throw_exception_ex(
		                           ce, 0, "%s: the transfer to node %d ended with no known leader",
		                           what, (int) started.node_id);

		zend_update_property_str(ce, e, ZEND_STRL("group"), group);
		zend_update_property_null(ce, e, ZEND_STRL("leader"));

		/* The row of the leader, when the group lists it. A failed read leaves null. */
		rrc_group_t *rows = NULL;
		size_t n = 0;

		if (leader_id != 0 && rrc_group_list(conn, &rows, &n) == RRC_OK) {
			for (size_t i = 0; i < n; i++) {
				if (strcmp(rows[i].name, ZSTR_VAL(group)) != 0) {
					continue;
				}

				for (size_t m = 0; m < rows[i].member_count; m++) {
					if (rows[i].members[m].id == leader_id) {
						zval info;

						node_info_new(&info, &rows[i].members[m]);
						zend_update_property(ce, e, ZEND_STRL("leader"), &info);
						zval_ptr_dtor(&info);
					}
				}
			}

			rrc_group_free(rows);
		}

		RETURN_THROWS();
	}

	/* The new leader as the group lists it: the node that started the transfer runs the group. */
	rrc_group_t *groups = NULL;
	size_t count = 0;

	rc = rrc_group_list(conn, &groups, &count);

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	for (size_t i = 0; i < count; i++) {
		if (strcmp(groups[i].name, ZSTR_VAL(group)) != 0) {
			continue;
		}

		for (size_t m = 0; m < groups[i].member_count; m++) {
			if (groups[i].members[m].id == leader_id) {
				node_info_new(return_value, &groups[i].members[m]);
				rrc_group_free(groups);
				return;
			}
		}
	}

	rrc_group_free(groups);
	zend_throw_exception_ex(ratchet_ce_change_pending_exception, 0,
	                        "%s: node %d leads now, but the group does not list it yet", what,
	                        (int) leader_id);
}

/* Settings */

typedef struct setting_range {
	uint16_t key;
	uint64_t min;
	uint64_t max;
	const char *name;
} setting_range_t;

/* In the order of the fields of rrc_cluster_settings_t and of the properties of ClusterSettings. */
static const setting_range_t settings_ranges[] = {
    {RRC_SETTING_MAX_FRAME_BYTES, RRC_MAX_FRAME_BYTES_MIN, RRC_MAX_FRAME_BYTES_MAX, "maxFrameBytes"},
    {RRC_SETTING_MAX_INFLIGHT_APPENDS, RRC_MAX_INFLIGHT_APPENDS_MIN, RRC_MAX_INFLIGHT_APPENDS_MAX,
     "maxInflightAppends"},
    {RRC_SETTING_MIN_VOTERS, RRC_MIN_VOTERS_MIN, RRC_MIN_VOTERS_MAX, "minVoters"},
    {RRC_SETTING_MAX_GROUPS, RRC_MAX_GROUPS_MIN, RRC_MAX_GROUPS_MAX, "maxGroups"},
};

#define SETTING_COUNT 4u

/* The value of setting i (an index of settings_ranges) in s. */
static uint64_t *setting_field(rrc_cluster_settings_t *s, uint32_t i)
{
	switch (i) {
		case 0:
			return &s->max_frame_bytes;

		case 1:
			return &s->max_inflight_appends;

		case 2:
			return &s->min_voters;

		default:
			return &s->max_groups;
	}
}

static void cluster_settings_new(zval *rv, rrc_cluster_settings_t *s)
{
	object_init_ex(rv, ratchet_ce_cluster_settings);

	for (uint32_t i = 0; i < SETTING_COUNT; i++) {
		zend_update_property_long(ratchet_ce_cluster_settings, Z_OBJ_P(rv),
		                          settings_ranges[i].name, strlen(settings_ranges[i].name),
		                          (zend_long) *setting_field(s, i));
	}
}

/* Read a ClusterSettings object. False with an exception when it is not constructed. */
static bool cluster_settings_read(zval *obj, rrc_cluster_settings_t *s)
{
	for (uint32_t i = 0; i < SETTING_COUNT; i++) {
		zval rv;
		zval *zv = get(obj, settings_ranges[i].name, strlen(settings_ranges[i].name), &rv);

		if (zv == NULL || Z_TYPE_P(zv) != IS_LONG) {
			return false;
		}

		*setting_field(s, i) = (uint64_t) Z_LVAL_P(zv);
	}

	return true;
}

ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, __construct)
{
	zend_long values[SETTING_COUNT] = {0};
	bool nulls[SETTING_COUNT] = {true, true, true, true};
	rrc_cluster_settings_t s;

	ZEND_PARSE_PARAMETERS_START(0, 4)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(values[0], nulls[0])
		Z_PARAM_LONG_OR_NULL(values[1], nulls[1])
		Z_PARAM_LONG_OR_NULL(values[2], nulls[2])
		Z_PARAM_LONG_OR_NULL(values[3], nulls[3])
	ZEND_PARSE_PARAMETERS_END();

	rrc_cluster_settings_default(&s);

	for (uint32_t i = 0; i < SETTING_COUNT; i++) {
		const setting_range_t *r = &settings_ranges[i];

		if (nulls[i]) {
			continue;
		}

		if (values[i] < (zend_long) r->min || values[i] > (zend_long) r->max) {
			zend_argument_value_error(i + 1, "must be from %u to %u", (unsigned) r->min,
			                          (unsigned) r->max);
			RETURN_THROWS();
		}

		*setting_field(&s, i) = (uint64_t) values[i];
	}

	for (uint32_t i = 0; i < SETTING_COUNT; i++) {
		zend_update_property_long(ratchet_ce_cluster_settings, Z_OBJ_P(ZEND_THIS),
		                          settings_ranges[i].name, strlen(settings_ranges[i].name),
		                          (zend_long) *setting_field(&s, i));
	}
}

ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, defaults)
{
	rrc_cluster_settings_t s;

	ZEND_PARSE_PARAMETERS_NONE();

	rrc_cluster_settings_default(&s);
	cluster_settings_new(return_value, &s);
}

static void settings_get(INTERNAL_FUNCTION_PARAMETERS)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	rrc_cluster_settings_t s = {0};
	rrc_status_t rc = rrc_cluster_settings(conn, &s);

	if (!ratchet_client_finish(client, rc, "read the cluster settings", 0)) {
		RETURN_THROWS();
	}

	cluster_settings_new(return_value, &s);
}

/* Change setting i (an index of settings_ranges), then wait until the settings show the value. */
static void settings_set(INTERNAL_FUNCTION_PARAMETERS, uint32_t i)
{
	const setting_range_t *r = &settings_ranges[i];
	zend_long value, timeout_ms = 60000;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_LONG(value)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(timeout_ms)
	ZEND_PARSE_PARAMETERS_END();

	if (value < (zend_long) r->min || value > (zend_long) r->max) {
		zend_argument_value_error(1, "must be from %u to %u", (unsigned) r->min, (unsigned) r->max);
		RETURN_THROWS();
	}

	if (!timeout_check(timeout_ms, 2)) {
		RETURN_THROWS();
	}

	zend_object *client;
	rrc_conn_t *conn = service_acquire(ZEND_THIS, &client);

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	int restart = 0;
	rrc_status_t rc = rrc_set_setting(conn, r->key, (uint64_t) value, &restart);

	snprintf(what, sizeof(what), "set %s to " ZEND_LONG_FMT, r->name, value);

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	zend_hrtime_t deadline = deadline_in(timeout_ms);

	for (;;) {
		rrc_cluster_settings_t s = {0};

		rc = rrc_cluster_settings(conn, &s);

		if (!read_not_taken(conn, rc)) {
			if (!ratchet_client_finish(client, rc, what, 0)) {
				RETURN_THROWS();
			}

			if (*setting_field(&s, i) == (uint64_t) value) {
				break;
			}
		}

		if (zend_hrtime() >= deadline) {
			zend_throw_exception_ex(
			    ratchet_ce_change_pending_exception, 0,
			    "%s: the leader accepted the change, but the settings did not show it in "
			    ZEND_LONG_FMT " ms",
			    what, timeout_ms);
			RETURN_THROWS();
		}

		usleep(WAIT_STEP_US);
	}

	object_init_ex(return_value, ratchet_ce_setting_result);
	SET_BOOL(return_value, "restartRequired", restart);
}

ZEND_METHOD(RatchetRelay_Cluster_Settings, setMaxFrameBytes)
{
	settings_set(INTERNAL_FUNCTION_PARAM_PASSTHRU, 0);
}

ZEND_METHOD(RatchetRelay_Cluster_Settings, setMaxInflightAppends)
{
	settings_set(INTERNAL_FUNCTION_PARAM_PASSTHRU, 1);
}

ZEND_METHOD(RatchetRelay_Cluster_Settings, setMinVoters)
{
	settings_set(INTERNAL_FUNCTION_PARAM_PASSTHRU, 2);
}

ZEND_METHOD(RatchetRelay_Cluster_Settings, setMaxGroups)
{
	settings_set(INTERNAL_FUNCTION_PARAM_PASSTHRU, 3);
}

/* The methods of the services */

ZEND_METHOD(RatchetRelay_Cluster_Nodes, list)
{
	nodes_list(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

ZEND_METHOD(RatchetRelay_Cluster_Nodes, health)
{
	nodes_health(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

ZEND_METHOD(RatchetRelay_Cluster_DataGroups, list)
{
	groups_list(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

ZEND_METHOD(RatchetRelay_Cluster_Settings, get)
{
	settings_get(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

/* The founding of a cluster */

ZEND_METHOD(RatchetRelay_Cluster_ClusterFounder, __construct)
{
	HashTable *nodes;
	zval *tls, *settings = NULL;
	zend_string *server_id;
	zend_long voters = 3, timeout_ms = 10000;

	ZEND_PARSE_PARAMETERS_START(3, 6)
		Z_PARAM_ARRAY_HT(nodes)
		Z_PARAM_OBJECT_OF_CLASS(tls, ratchet_ce_tls_config)
		Z_PARAM_PATH_STR(server_id)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(voters)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(settings, ratchet_ce_cluster_settings)
		Z_PARAM_LONG(timeout_ms)
	ZEND_PARSE_PARAMETERS_END();

	uint32_t count = zend_hash_num_elements(nodes);

	if (count < RRC_FOUND_NODES_MIN || count > RRC_FOUND_NODES_MAX) {
		zend_argument_value_error(1, "must have %u to %u nodes", (unsigned) RRC_FOUND_NODES_MIN,
		                          (unsigned) RRC_FOUND_NODES_MAX);
		RETURN_THROWS();
	}

	zend_string *cert, *key, *ca;

	if (!ratchet_tls_files(tls, &cert, &key, &ca)) {
		if (!EG(exception)) {
			zend_argument_value_error(2, "must be a constructed RatchetRelay\\TlsConfig");
		}

		RETURN_THROWS();
	}

	if (!ratchet_server_identity_check(server_id, 3)) {
		RETURN_THROWS();
	}

	if ((voters != 3 && voters != 5) || voters > (zend_long) count) {
		zend_argument_value_error(4, "must be 3 or 5, and at most the number of nodes");
		RETURN_THROWS();
	}

	rrc_cluster_settings_t s;

	rrc_cluster_settings_default(&s);

	if (settings != NULL && !cluster_settings_read(settings, &s)) {
		if (!EG(exception)) {
			zend_argument_value_error(5, "must be a constructed RatchetRelay\\Cluster\\ClusterSettings");
		}

		RETURN_THROWS();
	}

	if (s.min_voters > (uint64_t) voters) {
		zend_argument_value_error(5, "must not have minVoters (%u) above the voters (%u)",
		                          (unsigned) s.min_voters, (unsigned) voters);
		RETURN_THROWS();
	}

	if (!timeout_check(timeout_ms, 6)) {
		RETURN_THROWS();
	}

	/* The nodes as NodeAddress objects, no address twice. */
	zval list, *entry;

	array_init_size(&list, count);

	ZEND_HASH_FOREACH_VAL(nodes, entry) {
		zend_string *host = NULL;
		zend_long port = 0;
		zval address, *seen;

		ZVAL_DEREF(entry);

		if (Z_TYPE_P(entry) == IS_STRING) {
			if (!ratchet_host_port_parse(Z_STRVAL_P(entry), Z_STRLEN_P(entry), 1, &host, &port)) {
				goto fail;
			}

			ratchet_node_address_new(&address, ZSTR_VAL(host), (uint16_t) port);
			zend_string_release(host);
		} else if (Z_TYPE_P(entry) == IS_OBJECT && Z_OBJCE_P(entry) == ratchet_ce_node_address) {
			if (!ratchet_node_address_read(entry, &host, &port)) {
				if (!EG(exception)) {
					zend_argument_value_error(1, "must hold constructed RatchetRelay\\NodeAddress objects");
				}

				goto fail;
			}

			ZVAL_COPY(&address, entry);
		} else {
			zend_argument_type_error(
			    1, "must hold only strings and RatchetRelay\\NodeAddress objects, %s found",
			    zend_zval_value_name(entry));
			goto fail;
		}

		ratchet_node_address_read(&address, &host, &port);

		ZEND_HASH_FOREACH_VAL(Z_ARRVAL(list), seen) {
			zend_string *seen_host = NULL;
			zend_long seen_port = 0;

			ratchet_node_address_read(seen, &seen_host, &seen_port);

			if (seen_port == port && zend_string_equals(seen_host, host)) {
				zend_argument_value_error(1, "names %s:%u twice", ZSTR_VAL(host), (unsigned) port);
				zval_ptr_dtor(&address);
				goto fail;
			}
		} ZEND_HASH_FOREACH_END();

		add_next_index_zval(&list, &address);
	} ZEND_HASH_FOREACH_END();

	zval *this = ZEND_THIS, zsettings;

	set_owned(this, ZEND_STRL("nodes"), &list);
	SET_ZVAL(this, "tls", tls);
	zend_update_property_str(Z_OBJCE_P(this), Z_OBJ_P(this), ZEND_STRL("serverIdentity"), server_id);
	SET_LONG(this, "voters", voters);
	cluster_settings_new(&zsettings, &s);
	set_owned(this, ZEND_STRL("settings"), &zsettings);
	SET_LONG(this, "timeoutMs", timeout_ms);
	return;

fail:
	zval_ptr_dtor(&list);
	RETURN_THROWS();
}

static void close_all(rrc_conn_t **conns, size_t count)
{
	for (size_t i = 0; i < count; i++) {
		rrc_close(conns[i]);
		conns[i] = NULL;
	}
}

/* Tell the nodes from index from on to drop the list they hold. A node that does not answer drops
   it by itself after a while. */
static void abort_all(rrc_conn_t **conns, size_t from, size_t count)
{
	for (size_t i = from; i < count; i++) {
		if (conns[i] != NULL) {
			rrc_found_abort(conns[i]);
		}
	}
}

/* Throw for a failed request to one node of a founding. */
static void throw_node(rrc_status_t rc, int server_error, const char *verb,
                       const rrc_found_node_t *node, const char *after)
{
	char what[WHAT_MAX];

	snprintf(what, sizeof(what), "%s %s:%u%s", verb, node->host, (unsigned) node->port, after);

	if (rc == RRC_ERR_ARG) {
		zend_throw_exception_ex(ratchet_ce_tls_exception, 0,
		                        "%s: the TLS files or the server identity are not valid", what);
		return;
	}

	ratchet_throw_status(rc, server_error, NULL, what);
}

/* The text of what a founding wait still missed. */
static void wait_missing(const rrc_found_wait_t *w, const rrc_found_node_t *nodes, size_t count,
                         char *out, size_t size)
{
	if (!w->leader_known) {
		snprintf(out, size, "no node reports a leader");
		return;
	}

	if (!w->leader_view) {
		snprintf(out, size, "the leader did not answer");
		return;
	}

	if (!w->founded) {
		snprintf(out, size, "the leader has not applied the member list");
		return;
	}

	for (size_t i = 0; i < count; i++) {
		if (!w->node[i].answered || !w->node[i].listed || !w->node[i].reported) {
			snprintf(out, size, "node %s:%u %s", nodes[i].host, (unsigned) nodes[i].port,
			         !w->node[i].answered ? "did not answer"
			                              : (!w->node[i].listed ? "is not listed by the leader"
			                                                    : "has sent the leader no health report"));
			return;
		}
	}

	snprintf(out, size, "the cluster was not ready");
}

ZEND_METHOD(RatchetRelay_Cluster_ClusterFounder, found)
{
	zend_long wait_ms = 60000;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(wait_ms)
	ZEND_PARSE_PARAMETERS_END();

	if (!timeout_check(wait_ms, 1)) {
		RETURN_THROWS();
	}

	zval rv[6], *this = ZEND_THIS;
	zval *znodes = get(this, ZEND_STRL("nodes"), &rv[0]);
	zval *ztls = get(this, ZEND_STRL("tls"), &rv[1]);
	zval *zid = get(this, ZEND_STRL("serverIdentity"), &rv[2]);
	zval *zvoters = get(this, ZEND_STRL("voters"), &rv[3]);
	zval *zsettings = get(this, ZEND_STRL("settings"), &rv[4]);
	zval *ztimeout = get(this, ZEND_STRL("timeoutMs"), &rv[5]);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	rrc_found_node_t nodes[RRC_FOUND_NODES_MAX];
	rrc_conn_t *conns[RRC_FOUND_NODES_MAX] = {NULL};
	rrc_cluster_settings_t settings;
	rrc_options_t base = {0};
	zend_string *cert, *key, *ca;
	size_t count = 0;
	zval *entry;

	if (!ratchet_tls_files(ztls, &cert, &key, &ca) || !cluster_settings_read(zsettings, &settings)) {
		RETURN_THROWS();
	}

	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(znodes), entry) {
		zend_string *host = NULL;
		zend_long port = 0;

		if (count == RRC_FOUND_NODES_MAX || !ratchet_node_address_read(entry, &host, &port)) {
			RETURN_THROWS();
		}

		nodes[count].port = (uint16_t) port;
		snprintf(nodes[count].host, sizeof(nodes[count].host), "%s", ZSTR_VAL(host));
		count++;
	} ZEND_HASH_FOREACH_END();

	base.cert_file = ZSTR_VAL(cert);
	base.key_file = ZSTR_VAL(key);
	base.ca_file = ZSTR_VAL(ca);
	base.server_id = Z_STRVAL_P(zid);
	base.timeout_ms = (uint32_t) Z_LVAL_P(ztimeout);
	base.max_redirects = 1;

	unsigned voters = (unsigned) Z_LVAL_P(zvoters);
	rrc_status_t rc;

	/* A connection to every node, before anything is asked of one. */
	for (size_t i = 0; i < count; i++) {
		rrc_options_t o = base;

		o.host = nodes[i].host;
		o.port = nodes[i].port;
		int server_error = RRC_SRV_NONE;

		rc = rrc_connect_ex(&o, &conns[i], &server_error);

		if (rc != RRC_OK) {
			conns[i] = NULL;
			close_all(conns, count);
			throw_node(rc, server_error, "connect to", &nodes[i], ": no node was changed");
			RETURN_THROWS();
		}
	}

	/* Every node holds the list, or none keeps it. */
	uint32_t digest = 0;

	for (size_t i = 0; i < count; i++) {
		rc = rrc_found_prepare(conns[i], voters, &settings, nodes, count, &digest);

		if (rc != RRC_OK) {
			int server_error = rc == RRC_ERR_SERVER ? rrc_last_server_error(conns[i]) : RRC_SRV_NONE;

			abort_all(conns, 0, count);
			close_all(conns, count);

			if (rc == RRC_ERR_ARG) {
				zend_value_error("the library refused the member list of the founding: no node "
				                 "was changed");
			} else {
				throw_node(rc, server_error, "ask", &nodes[i],
				           " to hold the member list: the founding was dropped, nothing is saved");
			}

			RETURN_THROWS();
		}
	}

	/* Every node saves the list. A failure after the first save cannot be undone from here. */
	bool committed[RRC_FOUND_NODES_MAX] = {false};
	size_t saved = 0, failed = 0;

	for (size_t i = 0; i < count; i++) {
		rc = rrc_found_commit(conns[i], digest);

		if (rc == RRC_OK) {
			committed[i] = true;
			saved++;
			continue;
		}

		failed++;

		if (saved == 0) {
			int server_error = rc == RRC_ERR_SERVER ? rrc_last_server_error(conns[i]) : RRC_SRV_NONE;

			abort_all(conns, i, count);
			close_all(conns, count);
			throw_node(rc, server_error, "tell", &nodes[i],
			           " to save the member list: the founding was dropped, nothing is saved");
			RETURN_THROWS();
		}
	}

	close_all(conns, count);

	if (failed > 0) {
		zval list;
		zend_class_entry *ce = ratchet_ce_founding_incomplete_exception;

		array_init(&list);

		for (size_t i = 0; i < count; i++) {
			if (committed[i]) {
				zval address;

				ratchet_node_address_new(&address, nodes[i].host, nodes[i].port);
				add_next_index_zval(&list, &address);
			}
		}

		zend_object *e = zend_throw_exception_ex(
		    ce, 0,
		    "%u of %u nodes saved the member list and keep it: stop them, wipe their data "
		    "folders and found the cluster again",
		    (unsigned) saved, (unsigned) count);

		zend_update_property(ce, e, ZEND_STRL("committedNodes"), &list);
		zval_ptr_dtor(&list);
		RETURN_THROWS();
	}

	rrc_found_wait_t wait = {0};

	rc = rrc_found_wait(&base, nodes, count, (uint32_t) wait_ms, &wait);

	if (rc == RRC_ERR_TIMEOUT) {
		char missing[WHAT_MAX];

		wait_missing(&wait, nodes, count, missing, sizeof(missing));
		zend_throw_exception_ex(ratchet_ce_change_pending_exception, 0,
		                        "every node saved the member list, but the cluster was not ready "
		                        "in " ZEND_LONG_FMT " ms: %s",
		                        wait_ms, missing);
		RETURN_THROWS();
	}

	if (rc != RRC_OK) {
		if (rc == RRC_ERR_ARG) {
			zend_value_error("the library refused the member list of the founding wait");
		} else {
			ratchet_throw_status(rc, RRC_SRV_NONE, NULL, "wait for the founded cluster");
		}

		RETURN_THROWS();
	}

	/* The members as the leader lists them: the node whose own row is the leader. */
	rrc_node_t *best = NULL;
	size_t best_count = 0;

	for (size_t i = 0; i < count; i++) {
		rrc_options_t o = base;
		rrc_conn_t *conn = NULL;
		rrc_node_t *rows = NULL;
		size_t n = 0;
		bool leads = false;

		o.host = nodes[i].host;
		o.port = nodes[i].port;

		if (rrc_connect(&o, &conn) != RRC_OK) {
			continue;
		}

		if (rrc_node_list(conn, &rows, &n) == RRC_OK) {
			for (size_t r = 0; r < n; r++) {
				leads = leads || (rows[r].self && rows[r].leader);
			}

			if (leads || best == NULL) {
				rrc_node_free(best);
				best = rows;
				best_count = n;
				rows = NULL;
			}
		}

		rrc_node_free(rows);
		rrc_close(conn);

		if (leads) {
			break;
		}
	}

	if (best == NULL) {
		zend_throw_exception_ex(ratchet_ce_connection_exception, 0,
		                        "the cluster is founded, but no node gave its node list");
		RETURN_THROWS();
	}

	node_list_new(return_value, best, best_count);
	rrc_node_free(best);
}

/* The accessors: one method per property */

RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, id, "id")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, address, "address")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, isVoting, "voting")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, isReadOnly, "readOnly")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, isAnsweringNode, "answeringNode")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, health, "health")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, healthReportAgeMs, "healthReportAgeMs")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeInfo, isGroupNotOpen, "groupNotOpen")

RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeHealth, state, "state")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeHealth, reasons, "reasons")
RATCHET_ACCESSOR(RatchetRelay_Cluster_NodeHealth, unknownReasonBits, "unknownReasonBits")

RATCHET_ACCESSOR(RatchetRelay_Cluster_ClusterHealth, worstState, "worstState")
RATCHET_ACCESSOR(RatchetRelay_Cluster_ClusterHealth, nodes, "nodes")

RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, name, "name")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, leader, "leader")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, members, "members")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, voters, "voters")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, learners, "learners")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, topicCount, "topicCount")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, txlogBytes, "txlogBytes")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, zoneFilter, "zoneFilter")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, tagFilters, "tagFilters")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, isClusterGroup, "clusterGroup")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, isDefaultGroup, "defaultGroup")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, isDegraded, "degraded")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, isHostedByAnsweringNode, "hostedByAnsweringNode")
RATCHET_ACCESSOR(RatchetRelay_Cluster_DataGroupInfo, isLeaderTransferRunning, "leaderTransferRunning")

RATCHET_ACCESSOR(RatchetRelay_Cluster_SettingResult, isRestartRequired, "restartRequired")

RATCHET_ACCESSOR(RatchetRelay_Cluster_ClusterSettings, maxFrameBytes, "maxFrameBytes")
RATCHET_ACCESSOR(RatchetRelay_Cluster_ClusterSettings, maxInflightAppends, "maxInflightAppends")
RATCHET_ACCESSOR(RatchetRelay_Cluster_ClusterSettings, minVoters, "minVoters")
RATCHET_ACCESSOR(RatchetRelay_Cluster_ClusterSettings, maxGroups, "maxGroups")
