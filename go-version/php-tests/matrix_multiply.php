<?php

// Makes a number of assumptions about the inputs for this function.
// taken from https://wiki.php.net/rfc/2d_matrix_operations
function mat_mult_matrixonly_userland($a, $b)
{
	$c = array();

	$arows = count($a);
	$acols = count($b);
	$bcols = count($b[0]);

	for ($i = 0; $i < $arows; $i++)
	{
		$tmpa = $a[$i][0];
		$b2 = &$b[0];

		$c[$i] = array();
		$c2 = &$c[$i];

		for ($j = 0; $j < $bcols; $j++)
		{
			$c2[$j] = $tmpa * $b2[$j];
		}

		for ($k = 1; $k < $acols; $k++)
		{
			$tmpa = $a[$i][$k];
			$b2 = &$b[$k];

			for ($j = 0; $j < $bcols; $j++)
			{
				$c2[$j] += $tmpa * $b2[$j];
			}
		}
	}

	return $c;
}

function create_test_matrices(int $rows1, int $cols1, int $cols2): array {
    $matrix1 = [];
    for ($i = 0; $i < $rows1; $i++) {
        $matrix1[$i] = [];
        for ($j = 0; $j < $cols1; $j++) {
            $matrix1[$i][$j] = rand(1, 10);
        }
    }

    $matrix2 = [];
    for ($i = 0; $i < $cols1; $i++) {
        $matrix2[$i] = [];
        for ($j = 0; $j < $cols2; $j++) {
            $matrix2[$i][$j] = rand(1, 10);
        }
    }

    return [$matrix1, $matrix2];
}

// UNLEASH THE MEMORY
ini_set('memory_limit', '-1');

echo "-----Creating Test Arrays-----".PHP_EOL;
list($matrix1, $matrix2) = create_test_matrices(1000, 1000, 1000);
echo "matrices created with the following dimensions: ".PHP_EOL;
echo "Matrix 1: ".count($matrix1)." x ".count($matrix1[0]).PHP_EOL;
echo "Matrix 2: ".count($matrix2)." x ".count($matrix2[0]).PHP_EOL.PHP_EOL;

echo "-----Testing golang matrix multiplication-----".PHP_EOL;
$start = microtime(true);
$goResult = matrix_multiply($matrix1, $matrix2);
$end = microtime(true);
echo "golang matrix multiplication took " . ($end - $start) . " seconds".PHP_EOL.PHP_EOL;

echo "-----Testing userland matrix multiplication-----".PHP_EOL;
$start = microtime(true);
$phpResult = mat_mult_matrixonly_userland($matrix1, $matrix2);
$end = microtime(true);
echo "Userland matrix multiplication took " . ($end - $start) . " seconds".PHP_EOL.PHP_EOL;


echo "-----Sanity test: Asserting same-----".PHP_EOL;
if (count($goResult) !== count($phpResult) || count($goResult[0]) !== count($phpResult[0])) {
    echo "Dimensions do not match!";
} else {
    for ($i = 0; $i < count($goResult); $i++) {
        for ($j = 0; $j < count($goResult[0]); $j++) {
            if ($goResult[$i][$j] !== $phpResult[$i][$j]) {
                echo "Values do not match!";
                return;
            }
        }
    }
    echo "Values match!".PHP_EOL;
}
