<?php
// test_manual.php

if (!extension_loaded('sdphp')) {
    die("sdphp extension is not loaded!\n");
}

echo "Testing multiply_matrix function:\n\n";

$a = [
    [1, 2],
    [3, 4]
];

$b = [
    [5, 6],
    [7, 8]
];

$result = multiply_matrix($a, $b);
print_r($result);

// Expected result:
// [19, 22]
// [43, 50]
?>
