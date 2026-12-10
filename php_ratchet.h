#ifndef PHP_RATCHET_H
#define PHP_RATCHET_H

/* The PHP client for Ratchet Server, built on librr_client. */

#include "php.h"

#include <ratchet/client/rr_client.h>

extern zend_module_entry ratchet_module_entry;
#define phpext_ratchet_ptr &ratchet_module_entry

#define PHP_RATCHET_VERSION "0.1.0"

/* One idle connection of the process, kept for the next client with the same key. */
typedef struct ratchet_idle {
	rrc_conn_t *conn;
	pid_t pid; /* the process that opened it: a forked child must not use or close it */
	struct ratchet_idle *next;
} ratchet_idle_t;

ZEND_BEGIN_MODULE_GLOBALS(ratchet)
	bool persistent;          /* ratchet.persistent */
	zend_long max_persistent; /* ratchet.max_persistent, -1 for no limit */
	HashTable pool;           /* pool key => the first ratchet_idle_t of a list */
	zend_long pool_count;     /* the idle connections in the pool */
ZEND_END_MODULE_GLOBALS(ratchet)

ZEND_EXTERN_MODULE_GLOBALS(ratchet)
#define RATCHET_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(ratchet, v)

#if defined(ZTS) && defined(COMPILE_DL_RATCHET)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

extern zend_class_entry *ratchet_ce_client;
extern zend_class_entry *ratchet_ce_tls_config;
extern zend_class_entry *ratchet_ce_node_address;
extern zend_class_entry *ratchet_ce_server_limits;
extern zend_class_entry *ratchet_ce_message;
extern zend_class_entry *ratchet_ce_message_id;
extern zend_class_entry *ratchet_ce_publish_result;
extern zend_class_entry *ratchet_ce_exception;
extern zend_class_entry *ratchet_ce_connection_exception;
extern zend_class_entry *ratchet_ce_tls_exception;
extern zend_class_entry *ratchet_ce_server_exception;
extern zend_class_entry *ratchet_ce_rejected_exception;
extern zend_class_entry *ratchet_ce_error_code;
extern zend_class_entry *ratchet_ce_stale_version_exception;
extern zend_class_entry *ratchet_ce_created_but_not_read_exception;
extern zend_class_entry *ratchet_ce_admin;
extern zend_class_entry *ratchet_ce_topics;
extern zend_class_entry *ratchet_ce_topic_options;
extern zend_class_entry *ratchet_ce_encryption;
extern zend_class_entry *ratchet_ce_retention;
extern zend_class_entry *ratchet_ce_topic_info;
extern zend_class_entry *ratchet_ce_topic_change;
extern zend_class_entry *ratchet_ce_extension_change;
extern zend_class_entry *ratchet_ce_topic_setting;
extern zend_class_entry *ratchet_ce_alter_impact;
extern zend_class_entry *ratchet_ce_drop_impact;
extern zend_class_entry *ratchet_ce_extension_impact;
extern zend_class_entry *ratchet_ce_sampled_message;
extern zend_class_entry *ratchet_ce_acls;
extern zend_class_entry *ratchet_ce_acl_table;
extern zend_class_entry *ratchet_ce_acl_rule;
extern zend_class_entry *ratchet_ce_acl_action;
extern zend_class_entry *ratchet_ce_acl_change;
extern zend_class_entry *ratchet_ce_extensions;
extern zend_class_entry *ratchet_ce_extension_reply;

/* Set the object handlers of the classes with a struct of their own. Called once, in MINIT. */
void ratchet_client_minit(void);
void ratchet_message_id_minit(void);

/* Close every idle connection of a pool list. The destructor of the pool. */
void ratchet_pool_list_free(zval *zv);

/* The longest host of a node: RRC_NODE_HOST_MAX. */
#define RATCHET_HOST_MAX RRC_NODE_HOST_MAX

/*
 * Check a host and a port as NodeAddress does. On success *host is a new string without brackets.
 * On failure a ValueError for argument arg_num is thrown and false is returned.
 */
bool ratchet_host_check(const char *host, size_t len, zend_long port, uint32_t arg_num,
                        zend_string **out);

/* Parse "host:port" or "[ipv6]:port". On failure a ValueError for arg_num is thrown. */
bool ratchet_host_port_parse(const char *text, size_t len, uint32_t arg_num, zend_string **host,
                             zend_long *port);

/* The 16 bytes of a MessageId object. */
const uint8_t *ratchet_message_id_bytes(zend_object *obj);

/* Make a MessageId object from 16 bytes. */
void ratchet_message_id_new(zval *rv, const uint8_t *bytes);

/* True when a Client object is open. False with an Error when it is closed. */
bool ratchet_client_check_open(zend_object *client);

/*
 * The connection of a Client object for one request that must not be sent twice. A connection that
 * was silent for a while is first asked a question that changes nothing, and replaced when no
 * answer comes. NULL with an exception when the client is closed or cannot connect.
 */
rrc_conn_t *ratchet_client_acquire(zend_object *client);

/*
 * The end of a request on the connection of ratchet_client_acquire. True for RRC_OK. Else it
 * throws for the status (what says what failed) and returns false. With stale, the server errors
 * TOPIC_VERSION and ACL_VERSION throw a StaleVersionException.
 */
bool ratchet_client_finish(zend_object *client, rrc_status_t rc, const char *what, bool stale);

/*
 * The constructor of a result value: one argument per property, in the order the class declares
 * them. The types of the properties check the arguments.
 */
void ratchet_value_construct(INTERNAL_FUNCTION_PARAMETERS);

/* Make a ServerLimits object from what the server sent. */
void ratchet_server_limits_new(zval *rv, const rrc_server_info_t *info);

/*
 * Throw the exception of a failed library call. what says what failed ("publish to orders").
 * server_error and rejection are read only for RRC_ERR_SERVER and RRC_ERR_REJECTED; rejection may
 * be NULL. RRC_ERR_ARG is not handled here: the caller throws a ValueError for its argument.
 */
void ratchet_throw_status(rrc_status_t rc, int server_error, const rrc_rejection_t *rejection,
                          const char *what);

#endif /* PHP_RATCHET_H */
