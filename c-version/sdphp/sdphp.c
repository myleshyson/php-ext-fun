/* sdphp extension for PHP */

#ifdef HAVE_CONFIG_H
# include <config.h>
#endif

#include "php.h"
#include "ext/standard/info.h"
#include "php_sdphp.h"
#include "sdphp_arginfo.h"
#include <cblas.h>

/* For compatibility with older PHP versions */
#ifndef ZEND_PARSE_PARAMETERS_NONE
#define ZEND_PARSE_PARAMETERS_NONE() \
	ZEND_PARSE_PARAMETERS_START(0, 0) \
	ZEND_PARSE_PARAMETERS_END()
#endif

/* Helper function to get the length of a UTF-8 character in bytes */
static size_t utf8_char_len(const char *s) {
    unsigned char c = (unsigned char)*s;

    if (c < 0x80) return 1;      // 0xxxxxxx - ASCII
    if (c < 0xC0) return 1;      // Invalid, treat as 1 byte
    if (c < 0xE0) return 2;      // 110xxxxx - 2 bytes
    if (c < 0xF0) return 3;      // 1110xxxx - 3 bytes
    if (c < 0xF8) return 4;      // 11110xxx - 4 bytes
    return 1;                     // Invalid, treat as 1 byte
}

/* Reverse a UTF-8 string character by character */
static void utf8_reverse(char *str, size_t len) {
    if (len <= 1) return;

    // First, reverse the entire byte array
    char *start = str;
    char *end = str + len - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }

    // Now reverse each individual UTF-8 character to restore proper encoding
    size_t i = 0;
    while (i < len) {
        size_t char_len = utf8_char_len(str + i);

        if (char_len > 1) {
            // Reverse the bytes within this multi-byte character
            char *char_start = str + i;
            char *char_end = str + i + char_len - 1;
            while (char_start < char_end) {
                char temp = *char_start;
                *char_start = *char_end;
                *char_end = temp;
                char_start++;
                char_end--;
            }
        }

        i += char_len;
    }
}

/* {{{ string repeat_this(string $str, int $count, bool $reverse) */
PHP_FUNCTION(repeat_this)
{
	zend_string *str;
	zend_long count;
	zend_bool reverse;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(str)
		Z_PARAM_LONG(count)
		Z_PARAM_BOOL(reverse)
	ZEND_PARSE_PARAMETERS_END();

	if (count <= 0) {
		RETURN_EMPTY_STRING();
	}

	size_t str_len = ZSTR_LEN(str);
	size_t result_len = str_len * count;

	// Allocate memory for the repeated string
	zend_string *result = zend_string_alloc(result_len, 0);
	char *result_ptr = ZSTR_VAL(result);

	// Repeat the string 'count' times
	for (zend_long i = 0; i < count; i++) {
		memcpy(result_ptr + (i * str_len), ZSTR_VAL(str), str_len);
	}

	result_ptr[result_len] = '\0';

	// If reverse is true, reverse the entire string respecting UTF-8 boundaries
	if (reverse) {
		utf8_reverse(result_ptr, result_len);
	}

	RETURN_STR(result);
}
/* }}} */

/* {{{ string test2( [ string $var ] ) */
PHP_FUNCTION(test2)
{
	char *var = "World";
	size_t var_len = sizeof("World") - 1;
	zend_string *retval;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STRING(var, var_len)
	ZEND_PARSE_PARAMETERS_END();

	retval = strpprintf(0, "Hello %s", var);

	RETURN_STR(retval);
}
/* }}}*/

int get_matrix_dimensions(zval *z, int* dim) {
    if (!z || Z_TYPE_P(z) != IS_ARRAY) {
        return 0;
    }

    HashTable *hash = Z_ARRVAL_P(z);
    int m = zend_hash_num_elements(hash);
	zval *first_row = zend_hash_index_find(hash, 0);

	if (!first_row || Z_TYPE_P(first_row) != IS_ARRAY) {
	    return 0;
	}

	HashTable *first_row_hash = Z_ARRVAL_P(first_row);
	int n =  zend_hash_num_elements(first_row_hash);

	dim[0] = m;
	dim[1] = n;

	return 1;
}

double ** allocate_matrix(int rows, int cols) {
    double **matrix = (double**)malloc(rows * sizeof(double*));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (double*)malloc(cols*sizeof(double));
    }
    return matrix;
}

void free_matrix(double **matrix, int rows) {
   for (int i = 0; i < rows; i++) {
       free(matrix[i]);
   }
   free(matrix);
}

double** php_array_to_matrix(zval *php_array, int rows, int cols) {
    double **matrix = allocate_matrix(rows, cols);

    HashTable *ht = Z_ARRVAL_P(php_array);

    int i = 0;
    zend_ulong num_key;
    zval *row_zv;

    ZEND_HASH_FOREACH_NUM_KEY_VAL(ht, num_key, row_zv) {
        HashTable *row_hash = Z_ARRVAL_P(row_zv);

        int j = 0;
        zend_ulong col_key;
        zval *col_zv;

        ZEND_HASH_FOREACH_NUM_KEY_VAL(row_hash, col_key, col_zv) {
            if (j < cols) {
                // Use zval_get_double to handle both int and float
                matrix[i][j] = zval_get_double(col_zv);
                j++;
            }
        }
        ZEND_HASH_FOREACH_END();

        while (j < cols) {
            matrix[i][j] = 0.0;
            j++;
        }

        i++;

        if (i >= rows) break;

    } ZEND_HASH_FOREACH_END();

    return matrix;
}

void multiply_matrices(double **A, double **B, double **result, int m, int n, int p) {
    // Flatten A (m x n) to contiguous row-major format
    double *A_flat = (double*)malloc(m * n * sizeof(double));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            A_flat[i * n + j] = A[i][j];
        }
    }

    // Flatten B (n x p) to contiguous row-major format
    double *B_flat = (double*)malloc(n * p * sizeof(double));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < p; j++) {
            B_flat[i * p + j] = B[i][j];
        }
    }

    // Flatten result (m x p) to contiguous row-major format
    double *C_flat = (double*)malloc(m * p * sizeof(double));

    // cblas_dgemm: double precision general matrix multiply
    cblas_dgemm(
        CblasRowMajor,  // Matrices are stored in row-major order
        CblasNoTrans,   // Don't transpose matrix A
        CblasNoTrans,   // Don't transpose matrix B
        m,              // Number of rows in A and C
        p,              // Number of columns in B and C
        n,              // Number of columns in A and rows in B
        1.0,            // alpha: scaling factor for A*B
        A_flat,         // Matrix A (flattened)
        n,              // Leading dimension of A (columns in row-major)
        B_flat,         // Matrix B (flattened)
        p,              // Leading dimension of B (columns in row-major)
        0.0,            // beta: scaling factor for C (0 = don't add to C)
        C_flat,         // Result matrix C (flattened)
        p               // Leading dimension of C (columns in row-major)
    );

    // Unflatten result back to 2D array
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            result[i][j] = C_flat[i * p + j];
        }
    }

    // Cleanup temporary arrays
    free(A_flat);
    free(B_flat);
    free(C_flat);
}


/* {{{ array multiply_matrix( [array $m, array $n ]) */
PHP_FUNCTION(multiply_matrix)
{
    zval *a_array, *b_array;
    ZEND_PARSE_PARAMETERS_START(2, 2);
        Z_PARAM_ARRAY(a_array)
        Z_PARAM_ARRAY(b_array)
	ZEND_PARSE_PARAMETERS_END();

	int a_dim[2];
	if (!get_matrix_dimensions(a_array, a_dim)) {
        php_error_docref(NULL, E_WARNING, "Invalid input");
        RETURN_FALSE;
	}

	int b_dim[2];
	if (!get_matrix_dimensions(b_array, b_dim)) {
        php_error_docref(NULL, E_WARNING, "Invalid input");
        RETURN_FALSE;
	}

	int m = a_dim[0]; // A's rows
	int n = a_dim[1]; // A's cols
	int p = b_dim[1]; // B's cols

	if (n != b_dim[0]) {
	php_error_docref(NULL, E_WARNING,
	        "Incompatible dimensions: A is %dx%d, B is %dx%d. A's columns must equal B's rows!",
	        m, n, b_dim[0], p);
	    RETURN_FALSE;
	}

	double **A = php_array_to_matrix(a_array, m, n);
	double **B = php_array_to_matrix(b_array, n, p);
	double **C = allocate_matrix(m, p);

	multiply_matrices(A, B, C, m, n, p);

	// Convert result back to PHP array
	array_init(return_value);
	for (int i = 0; i < m; i++) {
	    zval row;
	    array_init(&row);
	    for (int j = 0; j < p; j++) {
	        add_next_index_double(&row, C[i][j]);
	    }
	    add_next_index_zval(return_value, &row);
	}

	// Cleanup
	free_matrix(A, m);
	free_matrix(B, n);
	free_matrix(C, m);
}
/* }}} */

/* {{{ PHP_RINIT_FUNCTION */
PHP_RINIT_FUNCTION(sdphp)
{
#if defined(ZTS) && defined(COMPILE_DL_SDPHP)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif

	return SUCCESS;
}
/* }}} */

/* {{{ PHP_MINFO_FUNCTION */
PHP_MINFO_FUNCTION(sdphp)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "sdphp support", "enabled");
	php_info_print_table_row(2, "BLAS backend", "CBLAS");
	php_info_print_table_end();
}
/* }}} */

/* {{{ sdphp_module_entry */
zend_module_entry sdphp_module_entry = {
	STANDARD_MODULE_HEADER,
	"sdphp",					/* Extension name */
	ext_functions,					/* zend_function_entry */
	NULL,							/* PHP_MINIT - Module initialization */
	NULL,							/* PHP_MSHUTDOWN - Module shutdown */
	PHP_RINIT(sdphp),			/* PHP_RINIT - Request initialization */
	NULL,							/* PHP_RSHUTDOWN - Request shutdown */
	PHP_MINFO(sdphp),			/* PHP_MINFO - Module info */
	PHP_SDPHP_VERSION,		/* Version */
	STANDARD_MODULE_PROPERTIES
};
/* }}} */

#ifdef COMPILE_DL_SDPHP
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(sdphp)
#endif
