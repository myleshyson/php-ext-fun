--TEST--
multiply_matrix() - Basic matrix multiplication
--EXTENSIONS--
sdphp
--FILE--
<?php
// Test 2x3 * 3x2 = 2x2
$a = [
    [1, 2, 3],
    [4, 5, 6]
];

$b = [
    [7, 8],
    [9, 10],
    [11, 12]
];

$result = multiply_matrix($a, $b);
var_dump($result);

// Test incompatible dimensions
$c = [[1, 2]];
$d = [[1], [2], [3]];
$result2 = multiply_matrix($c, $d);
var_dump($result2);
?>
--EXPECTF--
array(2) {
  [0]=>
  array(2) {
    [0]=>
    float(58)
    [1]=>
    float(64)
  }
  [1]=>
  array(2) {
    [0]=>
    float(139)
    [1]=>
    float(154)
  }
}

Warning: multiply_matrix(): Incompatible dimensions: A is 1x2, B is 3x1. A's columns must equal B's rows! in %s on line %d
bool(false)
