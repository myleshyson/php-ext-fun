<?php

namespace Sdphp\Benchmark;

class MatrixHelper
{
    public static function generateMatrix(int $rows, int $cols): array
    {
        $matrix = [];
        for ($i = 0; $i < $rows; $i++) {
            $matrix[$i] = [];
            for ($j = 0; $j < $cols; $j++) {
                $matrix[$i][$j] = (float) rand(1, 100);
            }
        }
        return $matrix;
    }

    public static function multiplyPHP(array $a, array $b): array
    {
        $m = count($a);
        $n = count($a[0]);
        $p = count($b[0]);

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

    public static function multiplyCExtension(array $a, array $b): array
    {
        return multiply_matrix($a, $b);
    }
}
