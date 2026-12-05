#ifndef PHP_RATCHET_H
#define PHP_RATCHET_H

/* The PHP client for Ratchet Server, built on librr_client. */

extern zend_module_entry ratchet_module_entry;
#define phpext_ratchet_ptr &ratchet_module_entry

#define PHP_RATCHET_VERSION "0.1.0"

#if defined(ZTS) && defined(COMPILE_DL_RATCHET)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif /* PHP_RATCHET_H */
