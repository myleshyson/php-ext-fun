package example

/*
#include <Zend/zend_types.h>
#include <Zend/zend_hash.h>
#include <stdlib.h>
#include "stringext.h"
#include "helper.h"

HashTable* create_matrix_array(long rows, long cols, long* data);
HashTable* create_string_array(char** strings, long count);
*/
import "C"

import (
	"os"
	"path/filepath"
	"strings"
	"sync"
	"unsafe"

	"github.com/dunglas/frankenphp"
)

// export_php:function repeat_this(string $str, int $count, bool $reverse): string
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

// export_php:function matrix_multiply(array $matrix1, array $matrix2): array
func matrix_multiply(arr1 *C.zval, arr2 *C.zval) unsafe.Pointer {
	mat1 := frankenphp.GoPackedArray(unsafe.Pointer(arr1))
	mat2 := frankenphp.GoPackedArray(unsafe.Pointer(arr2))

	// want to make sure both matrices are passed in.
	if len(mat1) == 0 || len(mat2) == 0 {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	// Check that first element of mat1 is a slice
	firstRow1, ok := mat1[0].([]any)
	if !ok {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	// Check that first element of mat2 is a slice
	firstRow2, ok := mat2[0].([]any)
	if !ok {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	rows1 := len(mat1)
	cols1 := len(firstRow1)
	rows2 := len(mat2)
	cols2 := len(firstRow2)

	// if the rows of matrix 1 is not the same length of the cols of matrix 2, it's an invalid operation
	if len(mat2) != cols1 {
		return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
	}

	// Pre-convert ALL values to float64 once
	mat1Float := make([][]float64, rows1)
	for rowIdx := range rows1 {
		row, ok := mat1[rowIdx].([]any)
		if !ok {
			return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
		}
		mat1Float[rowIdx] = make([]float64, cols1)
		for colIdx := range cols1 {
			switch val := row[colIdx].(type) {
			case int64:
				mat1Float[rowIdx][colIdx] = float64(val)
			case float64:
				mat1Float[rowIdx][colIdx] = val
			default:
				return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
			}
		}
	}

	// Transpose mat2 during conversion for better cache locality (cols2 x cols1 instead of cols1 x cols2)
	// this helps because len(rows2) MUST EQUAL len(cols1).
	mat2Transposed := make([][]float64, cols2)
	for colIdx := range cols2 {
		mat2Transposed[colIdx] = make([]float64, rows2)
	}

	for rowIdx := range rows2 {
		row, ok := mat2[rowIdx].([]any)
		if !ok {
			return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
		}
		for colIdx := range cols2 {
			switch val := row[colIdx].(type) {
			case int64:
				mat2Transposed[colIdx][rowIdx] = float64(val)
			case float64:
				mat2Transposed[colIdx][rowIdx] = val
			default:
				return unsafe.Pointer(C.create_matrix_array(0, 0, nil))
			}
		}
	}

	// Perform matrix multiplication with transposed mat2 for better cache locality
	// Matrix1 (rows1 * cols1) * Matrix2 (cols1 * cols2) = Result (rows1 * cols2)
	result := make([][]float64, rows1)
	for rowIdx := range rows1 {
		result[rowIdx] = make([]float64, cols2)
		for colIdx := range cols2 {
			sum := 0.0
			// Use transposed matrix for better cache locality - both accesses are now sequential
			// cols1 == rows2
			for innerIdx := range cols1 {
				sum += mat1Float[rowIdx][innerIdx] * mat2Transposed[colIdx][innerIdx]
			}
			result[rowIdx][colIdx] = sum
		}
	}

	// Flatten for C to make things easier.
	data := make([]C.long, rows1*cols2)
	for rowIdx := range rows1 {
		for colIdx := range cols2 {
			data[rowIdx*cols2+colIdx] = C.long(result[rowIdx][colIdx])
		}
	}

	return unsafe.Pointer(C.create_matrix_array(C.long(rows1), C.long(cols2), &data[0]))
}

// export_php:class DirectoryScanner
type DirectoryScanner struct {
	Path string
}

// export_php:method DirectoryScanner::setPath(string $path): bool
func (ds *DirectoryScanner) SetPath(path *C.zend_string) bool {
	goPath := frankenphp.GoString(unsafe.Pointer(path))
	info, err := os.Stat(goPath)

	if err != nil {
		return false
	}

	if !info.IsDir() {
		return false
	}

	ds.Path = goPath

	return true
}

// export_php:method DirectoryScanner::scan(): array
func (ds *DirectoryScanner) Scan() unsafe.Pointer {
	if len(ds.Path) == 0 {
		return unsafe.Pointer(C.create_string_array(nil, 0))
	}

	results := make([]string, 0)

	var walkDir func(string)
	walkDir = func(dir string) {
		entries, err := os.ReadDir(dir)

		if err != nil {
			return
		}

		for _, entry := range entries {
			fullPath := filepath.Join(dir, entry.Name())
			if entry.IsDir() {
				walkDir(filepath.Join(dir, entry.Name()))
			} else {
				absPath, err := filepath.Abs(fullPath)

				if err == nil {
					results = append(results, absPath)
				}
			}
		}
	}

	walkDir(ds.Path)

	return goStringSliceToCArray(results)
}

// export_php:method DirectoryScanner::scanConcurrently(): array
func (ds *DirectoryScanner) ScanConcurrently() unsafe.Pointer {
	if len(ds.Path) == 0 {
		return unsafe.Pointer(C.create_string_array(nil, 0))
	}

	var wg sync.WaitGroup
	var mu sync.Mutex

	results := make([]string, 0)

	var walkDir func(string)
	walkDir = func(dir string) {
		entries, err := os.ReadDir(dir)

		if err != nil {
			return
		}

		for _, entry := range entries {
			fullPath := filepath.Join(dir, entry.Name())

			if entry.IsDir() {
				wg.Add(1)
				go func(dir string) {
					defer wg.Done()
					walkDir(dir)
				}(fullPath)
			} else {
				absPath, err := filepath.Abs(fullPath)
				if err == nil {
					mu.Lock()
					results = append(results, absPath)
					mu.Unlock()
				}
			}
		}
	}

	walkDir(ds.Path)

	wg.Wait()

	return goStringSliceToCArray(results)
}

// helper func to conver a slice of strings to an char** array.
func goStringSliceToCArray(strings []string) unsafe.Pointer {
	// Create the PHP array using C helper
	if len(strings) == 0 {
		return unsafe.Pointer(C.create_string_array(nil, 0))
	}

	// Convert Go strings to C strings
	cStrings := make([]*C.char, len(strings))
	for i, str := range strings {
		cStrings[i] = C.CString(str)
	}

	result := unsafe.Pointer(C.create_string_array(&cStrings[0], C.long(len(strings))))

	// Free the C strings after the PHP array has been created
	for i := range cStrings {
		C.free(unsafe.Pointer(cStrings[i]))
	}

	return result
}
