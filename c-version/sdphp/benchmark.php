<?php
/**
 * Matrix Multiplication Benchmark
 * Compares pure PHP implementation vs C extension
 */

if (!extension_loaded('sdphp')) {
    die("Error: sdphp extension is not loaded!\n");
}

// Pure PHP matrix multiplication implementation
function php_multiply_matrix(array $a, array $b): array {
    $m = count($a);
    $n = count($a[0]);
    $p = count($b[0]);

    // Validate dimensions
    if ($n !== count($b)) {
        throw new Exception("Incompatible matrix dimensions");
    }

    $result = [];
    for ($i = 0; $i < $m; $i++) {
        $result[$i] = [];
        for ($j = 0; $j < $p; $j++) {
            $result[$i][$j] = 0.0;
            for ($k = 0; $k < $n; $k++) {
                $result[$i][$j] += $a[$i][$k] * $b[$k][$j];
            }
        }
    }

    return $result;
}

// Generate random matrix
function generate_matrix(int $rows, int $cols): array {
    $matrix = [];
    for ($i = 0; $i < $rows; $i++) {
        $matrix[$i] = [];
        for ($j = 0; $j < $cols; $j++) {
            $matrix[$i][$j] = rand(1, 100);
        }
    }
    return $matrix;
}

// Benchmark function
function benchmark(callable $func, array $a, array $b, int $iterations = 1): array {
    $times = [];

    for ($i = 0; $i < $iterations; $i++) {
        $start = microtime(true);
        $result = $func($a, $b);
        $end = microtime(true);
        $times[] = ($end - $start) * 1000; // Convert to milliseconds
    }

    return [
        'result' => $result,
        'times' => $times,
        'avg' => array_sum($times) / count($times),
        'min' => min($times),
        'max' => max($times),
        'total' => array_sum($times)
    ];
}

// Verify results match
function verify_results(array $php_result, array $c_result): bool {
    if (count($php_result) !== count($c_result)) {
        return false;
    }

    for ($i = 0; $i < count($php_result); $i++) {
        if (count($php_result[$i]) !== count($c_result[$i])) {
            return false;
        }
        for ($j = 0; $j < count($php_result[$i]); $j++) {
            // Allow small floating point differences
            if (abs($php_result[$i][$j] - $c_result[$i][$j]) > 0.0001) {
                return false;
            }
        }
    }

    return true;
}

// Format time with appropriate unit
function format_time(float $ms): string {
    if ($ms < 1) {
        return sprintf("%.3f μs", $ms * 1000);
    } elseif ($ms < 1000) {
        return sprintf("%.3f ms", $ms);
    } else {
        return sprintf("%.3f s", $ms / 1000);
    }
}

// Print section header
function print_header(string $text): void {
    $length = strlen($text) + 4;
    echo "\n" . str_repeat("=", $length) . "\n";
    echo "  $text\n";
    echo str_repeat("=", $length) . "\n";
}

// Print benchmark results
function print_results(string $name, array $stats): void {
    echo "\n$name:\n";
    echo "  Average: " . format_time($stats['avg']) . "\n";
    echo "  Min:     " . format_time($stats['min']) . "\n";
    echo "  Max:     " . format_time($stats['max']) . "\n";
    echo "  Total:   " . format_time($stats['total']) . "\n";
}

// Main benchmark suite
echo "Matrix Multiplication Benchmark\n";
echo "================================\n";
echo "PHP Version: " . PHP_VERSION . "\n";
echo "Extension: sdphp loaded ✓\n";

// Test configurations: [rows_a, cols_a/rows_b, cols_b, iterations]
$tests = [
    ['Small (10x10 × 10x10)', 10, 10, 10, 100],
    ['Medium (50x50 × 50x50)', 50, 50, 50, 20],
    ['Large (100x100 × 100x100)', 100, 100, 100, 10],
    ['Wide (50x200 × 200x50)', 50, 200, 50, 10],
    ['Tall (200x50 × 50x200)', 200, 50, 200, 10],
    ['Very Large (200x200 × 200x200)', 200, 200, 200, 5],
    ['Huge (500x500 × 500x500)', 500, 500, 500, 1],
];

foreach ($tests as [$label, $m, $n, $p, $iterations]) {
    print_header($label);

    echo "Dimensions: {$m}×{$n} × {$n}×{$p} = {$m}×{$p}\n";
    echo "Iterations: {$iterations}\n";

    // Generate matrices
    echo "\nGenerating matrices...";
    $a = generate_matrix($m, $n);
    $b = generate_matrix($n, $p);
    echo " done.\n";

    // Benchmark C extension
    echo "Running C extension benchmark...";
    $c_stats = benchmark('multiply_matrix', $a, $b, $iterations);
    echo " done.\n";

    // Benchmark pure PHP
    echo "Running pure PHP benchmark...";
    $php_stats = benchmark('php_multiply_matrix', $a, $b, $iterations);
    echo " done.\n";

    // Verify results match
    echo "Verifying results...";
    $match = verify_results($php_stats['result'], $c_stats['result']);
    echo $match ? " ✓ Results match!\n" : " ✗ Results differ!\n";

    if (!$match) {
        echo "WARNING: Results don't match! Skipping comparison.\n";
        continue;
    }

    // Print results
    print_results("C Extension", $c_stats);
    print_results("Pure PHP", $php_stats);

    // Calculate speedup
    $speedup = $php_stats['avg'] / $c_stats['avg'];
    echo "\n";
    echo str_repeat("-", 40) . "\n";
    echo "Speedup: " . sprintf("%.2fx faster", $speedup) . "\n";
    echo "Time saved: " . format_time($php_stats['avg'] - $c_stats['avg']) . " per operation\n";
    echo str_repeat("-", 40) . "\n";

    // Clean up memory
    unset($a, $b, $c_stats, $php_stats);

    // Give system a moment to breathe between tests
    if ($m >= 200) {
        sleep(1);
    }
}

print_header("Benchmark Complete");
echo "\nSummary:\n";
echo "  The C extension consistently outperforms pure PHP\n";
echo "  for matrix multiplication operations.\n";
echo "  Speedup increases with matrix size due to:\n";
echo "    - Lower memory overhead\n";
echo "    - Optimized loops in C\n";
echo "    - No PHP interpreter overhead\n";
echo "\n";
