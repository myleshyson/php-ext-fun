/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 567ea2539ae54f3dccbd9f5c90b318166da52f72 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_repeat_this, 0, 3, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, str, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, count, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, reverse, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_matrix_multiply, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, matrix1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, matrix2, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_DirectoryScanner___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_DirectoryScanner_setPath, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_DirectoryScanner_scan, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_DirectoryScanner_scanConcurrently arginfo_class_DirectoryScanner_scan

ZEND_FUNCTION(repeat_this);
ZEND_FUNCTION(matrix_multiply);
ZEND_METHOD(DirectoryScanner, __construct);
ZEND_METHOD(DirectoryScanner, setPath);
ZEND_METHOD(DirectoryScanner, scan);
ZEND_METHOD(DirectoryScanner, scanConcurrently);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(repeat_this, arginfo_repeat_this)
	ZEND_FE(matrix_multiply, arginfo_matrix_multiply)
	ZEND_FE_END
};

static const zend_function_entry class_DirectoryScanner_methods[] = {
	ZEND_ME(DirectoryScanner, __construct, arginfo_class_DirectoryScanner___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(DirectoryScanner, setPath, arginfo_class_DirectoryScanner_setPath, ZEND_ACC_PUBLIC)
	ZEND_ME(DirectoryScanner, scan, arginfo_class_DirectoryScanner_scan, ZEND_ACC_PUBLIC)
	ZEND_ME(DirectoryScanner, scanConcurrently, arginfo_class_DirectoryScanner_scanConcurrently, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_DirectoryScanner(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "DirectoryScanner", class_DirectoryScanner_methods);
	class_entry = zend_register_internal_class(&ce);

	return class_entry;
}
