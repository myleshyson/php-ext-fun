/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: e49969b5480704a350f86d1c43d700a412bdd9be */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_multiply_matrix, 0, 2, MAY_BE_ARRAY|MAY_BE_FALSE)
	ZEND_ARG_TYPE_INFO(0, m, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, n, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_repeat_this, 0, 3, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, str, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, reverse, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_test2, 0, 0, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, str, IS_STRING, 0, "\"\"")
ZEND_END_ARG_INFO()

ZEND_FUNCTION(multiply_matrix);
ZEND_FUNCTION(repeat_this);
ZEND_FUNCTION(test2);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(multiply_matrix, arginfo_multiply_matrix)
	ZEND_FE(repeat_this, arginfo_repeat_this)
	ZEND_FE(test2, arginfo_test2)
	ZEND_FE_END
};
