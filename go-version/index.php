<?php

echo "Testing repeat_this:\n";
echo repeat_this("hey", 5, false).PHP_EOL;

echo "\nTesting matrix_multiply:\n";
$result = matrix_multiply([[1, 2], [3, 4]], [[5, 6], [7, 8]]);
var_dump($result);

// Expected: [[19, 22], [43, 50]]
// (1*5 + 2*7 = 19, 1*6 + 2*8 = 22)
// (3*5 + 4*7 = 43, 3*6 + 4*8 = 50)
echo ($result[0][0] === 19 && $result[0][1] === 22 && $result[1][0] === 43 && $result[1][1] === 50) ? "✓ CORRECT\n" : "✗ WRONG\n";
