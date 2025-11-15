package example

/*
#include <Zend/zend_types.h>
#include <Zend/zend_hash.h>
#include <stdlib.h>
#include "stringext.h"
#include "helper.h"

HashTable* create_matrix_array(long rows, long cols, long* data);
*/
import "C"
import "strings"
import "unsafe"
import "github.com/dunglas/frankenphp"

func init() {
	frankenphp.RegisterExtension(unsafe.Pointer(&C.stringext_module_entry))
}


var val1, val2 float64


//export repeat_this
func repeat_this(s *C.zend_string, count int64, reverse bool) unsafe.Pointer {
	str := frankenphp.GoString(unsafe.Pointer(s))

	result := strings.Repeat(str, int(count))
	if reverse {
		runes := []rune(result)
		for i, j := 0, len(runes)-1; i < j; i, j = i+1, j-1 {
			runes[i], runes[j] = runes[j], runes[i]
		}
		result = string(runes)
	}

	return frankenphp.PHPString(result, false)
}

//export matrix_multiply
func matrix_multiply(arr1 *C.zval, arr2 *C.zval) unsafe.Pointer {
	mat1 := frankenphp.GoPackedArray(unsafe.Pointer(arr1))
	mat2 := frankenphp.GoPackedArray(unsafe.Pointer(arr2))

	if len(mat1) == 0 || len(mat2) == 0 {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	// Check that first element of mat1 is a slice
	row1, ok := mat1[0].([]interface{})
	if !ok {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	// Check that first element of mat2 is a slice
	row2, ok := mat2[0].([]interface{})
	if !ok {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	m := len(mat1)
	n := len(row1)
	if len(mat2) != n {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}
	p := len(row2)

	// Perform matrix multiplication
	result := make([][]float64, m)
	for i := 0; i < m; i++ {
		result[i] = make([]float64, p)
		row1, ok := mat1[i].([]interface{})
		if !ok {
			return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
		}
		for j := 0; j < p; j++ {
			sum := float64(0)
			for k := 0; k < n; k++ {
				row2, ok := mat2[k].([]interface{})
				if !ok {
					return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
				}

				var val1, val2 float64
				switch v := row1[k].(type) {
				case int64:
					val1 = float64(v)
				case float64:
					val1 = v
				default:
					return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
				}

				switch v := row2[j].(type) {
				case int64:
					val2 = float64(v)
				case float64:
					val2 = v
				default:
					return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
				}

				sum += val1 * val2
			}
			result[i][j] = sum
		}
	}

	// Flatten for C
	data := make([]C.long, m*p)
	for i := 0; i < m; i++ {
		for j := 0; j < p; j++ {
			data[i*p+j] = C.long(result[i][j])
		}
	}

	return unsafe.Pointer(C.create_matrix_array(C.long(m), C.long(p), &data[0]))
}

