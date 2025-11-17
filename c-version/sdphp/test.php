<?php
// test_manual.php

if (!extension_loaded('sdphp')) {
    die("sdphp extension is not loaded!\n");
}

function repeat_this_php(string $str, int $count, bool $reverse = false): string {
    $result = str_repeat($str, $count);

    if ($reverse) {
        return implode('', array_reverse(mb_str_split($result)));
    }

    return $result;
}

echo repeat_this("Hello SDPHP!".PHP_EOL, 5, false).PHP_EOL;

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
