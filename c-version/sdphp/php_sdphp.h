/* sdphp extension for PHP */

#ifndef PHP_SDPHP_H
# define PHP_SDPHP_H

extern zend_module_entry sdphp_module_entry;
# define phpext_sdphp_ptr &sdphp_module_entry

# define PHP_SDPHP_VERSION "0.1.0"

# if defined(ZTS) && defined(COMPILE_DL_SDPHP)
ZEND_TSRMLS_CACHE_EXTERN()
# endif

#endif	/* PHP_SDPHP_H */
