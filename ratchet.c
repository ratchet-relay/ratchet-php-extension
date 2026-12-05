#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "php_ratchet.h"

#include <ratchet/client/rr_client.h>

#define RATCHET_STR_(x) #x
#define RATCHET_STR(x) RATCHET_STR_(x)

static PHP_MINFO_FUNCTION(ratchet)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "Ratchet client", "enabled");
	php_info_print_table_row(2, "Extension version", PHP_RATCHET_VERSION);
	php_info_print_table_row(2, "librr_client headers",
	    RATCHET_STR(RRC_VERSION_MAJOR) "." RATCHET_STR(RRC_VERSION_MINOR));
	php_info_print_table_end();
}

static PHP_RINIT_FUNCTION(ratchet)
{
#if defined(ZTS) && defined(COMPILE_DL_RATCHET)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

zend_module_entry ratchet_module_entry = {
	STANDARD_MODULE_HEADER,
	"ratchet",
	NULL, /* functions */
	NULL, /* MINIT */
	NULL, /* MSHUTDOWN */
	PHP_RINIT(ratchet),
	NULL, /* RSHUTDOWN */
	PHP_MINFO(ratchet),
	PHP_RATCHET_VERSION,
	STANDARD_MODULE_PROPERTIES,
};

#ifdef COMPILE_DL_RATCHET
#ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
#endif
ZEND_GET_MODULE(ratchet)
#endif
