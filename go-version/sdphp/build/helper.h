#include <php.h>
#include <Zend/zend_types.h>
#include <Zend/zend_hash.h>

// Helper function to create a nested array for matrix
HashTable* create_matrix_array(long rows, long cols, long* data);

// Helper function to create a string array
HashTable* create_string_array(char** strings, long count);
