#include "helper.h"

// Helper function to create a nested array for matrix
HashTable* create_matrix_array(long rows, long cols, long* data) {
    HashTable *result;
    zval row_zval;

    // Allocate the outer array
    ALLOC_HASHTABLE(result);
    zend_hash_init(result, rows, NULL, ZVAL_PTR_DTOR, 0);

    for (long i = 0; i < rows; i++) {
        HashTable *row_ht;
        zval val_zval;

        // Allocate inner array (row)
        ALLOC_HASHTABLE(row_ht);
        zend_hash_init(row_ht, cols, NULL, ZVAL_PTR_DTOR, 0);

        // Fill the row with values
        for (long j = 0; j < cols; j++) {
            ZVAL_LONG(&val_zval, data[i * cols + j]);
            zend_hash_next_index_insert(row_ht, &val_zval);
        }

        // Add row to result
        ZVAL_ARR(&row_zval, row_ht);
        zend_hash_next_index_insert(result, &row_zval);
    }

    return result;
}

// Helper function to create a string array
HashTable* create_string_array(char** strings, long count) {
    HashTable *result;
    zval str_zval;

    // Allocate the array
    ALLOC_HASHTABLE(result);
    zend_hash_init(result, count, NULL, ZVAL_PTR_DTOR, 0);

    for (long i = 0; i < count; i++) {
        ZVAL_STRING(&str_zval, strings[i]);
        zend_hash_next_index_insert(result, &str_zval);
    }

    return result;
}
