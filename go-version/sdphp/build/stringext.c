#include <php.h>
#include <Zend/zend_API.h>
#include <Zend/zend_hash.h>
#include <Zend/zend_types.h>
#include <stddef.h>

#include "stringext.h"
#include "stringext_arginfo.h"
#include "_cgo_export.h"

#define VALIDATE_GO_HANDLE(intern) \
    do { \
        if ((intern)->go_handle == 0) { \
            zend_throw_error(NULL, "Go object not found in registry"); \
            RETURN_THROWS(); \
        } \
    } while (0)

static zend_object_handlers object_handlers_stringext;

typedef struct {
    uintptr_t go_handle;
    zend_object std; /* This must be the last field in the structure: the property store starts at this offset */
} stringext_object;

static inline stringext_object *stringext_object_from_obj(zend_object *obj) {
    return (stringext_object*)((char*)(obj) - offsetof(stringext_object, std));
}

static zend_object *stringext_create_object(zend_class_entry *ce) {
    stringext_object *intern = ecalloc(1, sizeof(stringext_object) + zend_object_properties_size(ce));
    
    zend_object_std_init(&intern->std, ce);
    object_properties_init(&intern->std, ce);
    
    intern->std.handlers = &object_handlers_stringext;
    intern->go_handle = 0; /* will be set in __construct */

    return &intern->std;
}

static void stringext_free_object(zend_object *object) {
    stringext_object *intern = stringext_object_from_obj(object);

    if (intern->go_handle != 0) {
        removeGoObject(intern->go_handle);
    }
    
    zend_object_std_dtor(&intern->std);
}

void init_object_handlers() {
    memcpy(&object_handlers_stringext, &std_object_handlers, sizeof(zend_object_handlers));
    object_handlers_stringext.free_obj = stringext_free_object;
    object_handlers_stringext.clone_obj = NULL;
    object_handlers_stringext.offset = offsetof(stringext_object, std);
}

static zend_class_entry *DirectoryScanner_ce = NULL;

PHP_METHOD(DirectoryScanner, __construct) {
    ZEND_PARSE_PARAMETERS_NONE();

    stringext_object *intern = stringext_object_from_obj(Z_OBJ_P(ZEND_THIS));

    /* Constructor is called more than once, make it no-op */
    if (intern->go_handle != 0) {
        return;
    }

    intern->go_handle = create_DirectoryScanner_object();
}


PHP_METHOD(DirectoryScanner, setPath) {
    stringext_object *intern = stringext_object_from_obj(Z_OBJ_P(ZEND_THIS));
    
    VALIDATE_GO_HANDLE(intern);
    zend_string *path = NULL;
    
    ZEND_PARSE_PARAMETERS_START(1, 1)
        Z_PARAM_STR(path)
        ZEND_PARSE_PARAMETERS_END();
    
    int result = setPath_wrapper(intern->go_handle, path);
    RETURN_BOOL(result);
}

PHP_METHOD(DirectoryScanner, scan) {
    stringext_object *intern = stringext_object_from_obj(Z_OBJ_P(ZEND_THIS));
    
    VALIDATE_GO_HANDLE(intern);
    ZEND_PARSE_PARAMETERS_NONE();
    
    void* result = scan_wrapper(intern->go_handle);
    if (result != NULL) {
        HashTable *ht = (HashTable*)result;
        RETURN_ARR(ht);
    } else {
        RETURN_NULL();
    }
}

PHP_METHOD(DirectoryScanner, scanConcurrently) {
    stringext_object *intern = stringext_object_from_obj(Z_OBJ_P(ZEND_THIS));
    
    VALIDATE_GO_HANDLE(intern);
    ZEND_PARSE_PARAMETERS_NONE();
    
    void* result = scanConcurrently_wrapper(intern->go_handle);
    if (result != NULL) {
        HashTable *ht = (HashTable*)result;
        RETURN_ARR(ht);
    } else {
        RETURN_NULL();
    }
}

void register_all_classes() {
    init_object_handlers();
    DirectoryScanner_ce = register_class_DirectoryScanner();
    if (!DirectoryScanner_ce) {
        php_error_docref(NULL, E_ERROR, "Failed to register class DirectoryScanner");
        return;
    }
    DirectoryScanner_ce->create_object = stringext_create_object;
}

PHP_MINIT_FUNCTION(stringext) {
    register_all_classes();
    return SUCCESS;
}

zend_module_entry stringext_module_entry = {STANDARD_MODULE_HEADER,
                                         "stringext",
                                         ext_functions,             /* Functions */
                                         PHP_MINIT(stringext),  /* MINIT */
                                         NULL,                      /* MSHUTDOWN */
                                         NULL,                      /* RINIT */
                                         NULL,                      /* RSHUTDOWN */
                                         NULL,                      /* MINFO */
                                         "1.0.0",                   /* Version */
                                         STANDARD_MODULE_PROPERTIES};

PHP_FUNCTION(repeat_this)
{
    zend_string *str = NULL;
    zend_long count = 0;
    zend_bool reverse = 0;
    ZEND_PARSE_PARAMETERS_START(3, 3)
        Z_PARAM_STR(str)
        Z_PARAM_LONG(count)
        Z_PARAM_BOOL(reverse)
    ZEND_PARSE_PARAMETERS_END();
    zend_string *result = repeat_this(str, (long) count, (int) reverse);
    if (result) {
        RETURN_STR(result);
    }

	RETURN_EMPTY_STRING();
}

PHP_FUNCTION(matrix_multiply)
{
    zval *matrix1 = NULL;
    zval *matrix2 = NULL;
    ZEND_PARSE_PARAMETERS_START(2, 2)
        Z_PARAM_ARRAY(matrix1)
        Z_PARAM_ARRAY(matrix2)
    ZEND_PARSE_PARAMETERS_END();
    zend_array *result = matrix_multiply(matrix1, matrix2);
    if (result) {
        RETURN_ARR(result);
    }

	RETURN_EMPTY_ARRAY();
}

