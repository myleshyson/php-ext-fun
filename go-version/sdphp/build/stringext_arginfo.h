/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 48fbae52cf3c4e6c0e5cc2003c86d79256e47d7a */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_repeat_this, 0, 3, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, str, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, reverse, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_matrix_multiply, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, matrix1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, matrix2, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(repeat_this);
ZEND_FUNCTION(matrix_multiply);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(repeat_this, arginfo_repeat_this)
	ZEND_FE(matrix_multiply, arginfo_matrix_multiply)
	ZEND_FE_END
};
