/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 03a091e1c5029667c08a4e2e8f0f0a30bf0c9dc8 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_multiply_matrix, 0, 2, MAY_BE_ARRAY|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO(0, m, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_test2, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, str, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

ZEND_FUNCTION(multiply_matrix);
ZEND_FUNCTION(test2);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(multiply_matrix, arginfo_multiply_matrix)
	ZEND_FE(test2, arginfo_test2)
	ZEND_FE_END
};
