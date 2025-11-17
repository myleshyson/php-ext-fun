<?php

function create_test_directory(string $basePath, int $depth, int $filesPerDir, int $dirsPerLevel): void {
    if (!is_dir($basePath)) {
        mkdir($basePath, 0777, true);
    }

    // Create files in current directory
    for ($i = 0; $i < $filesPerDir; $i++) {
        file_put_contents($basePath . "/file_$i.txt", "Test content $i");
    }

    // Create subdirectories recursively
    if ($depth > 0) {
        for ($i = 0; $i < $dirsPerLevel; $i++) {
            $subDir = $basePath . "/subdir_$i";
            create_test_directory($subDir, $depth - 1, $filesPerDir, $dirsPerLevel);
        }
    }
}

function delete_test_directory(string $path): void {
    if (!is_dir($path)) {
        return;
    }

    $iterator = new RecursiveIteratorIterator(
        new RecursiveDirectoryIterator($path, RecursiveDirectoryIterator::SKIP_DOTS),
        RecursiveIteratorIterator::CHILD_FIRST
    );

    foreach ($iterator as $item) {
        if ($item->isDir()) {
            rmdir($item->getRealPath());
        } else {
            unlink($item->getRealPath());
        }
    }

    rmdir($path);
}

function walk_directory_php(string $path): array {
    $files = [];

    $iterator = new RecursiveIteratorIterator(
        new RecursiveDirectoryIterator($path, RecursiveDirectoryIterator::SKIP_DOTS),
        RecursiveIteratorIterator::SELF_FIRST
    );

    foreach ($iterator as $item) {
        if ($item->isFile()) {
            $files[] = $item->getRealPath();
        }
    }

    return $files;
}


echo "----Creating Test Directory----".PHP_EOL;
$numDir = 6;
$numFilesPerDir = 4;
$numSubdir = 6;
$totalDirs = ($numSubdir ** ($numDir + 1) - 1) / ($numSubdir - 1);
$totalFiles = $numFilesPerDir * $totalDirs;
$path = "/tmp/test";
create_test_directory($path, $numDir, $numFilesPerDir, $numSubdir);
echo "Created directory with $numDir folders, each with $numFilesPerDir files, $numSubdir levels deep.".PHP_EOL;
echo "Total directories: $totalDirs".PHP_EOL;
echo "Total files: $totalFiles".PHP_EOL.PHP_EOL;

echo "----Testing PHP directory scan----".PHP_EOL;
$start = microtime(true);
walk_directory_php($path);
$end = microtime(true);
echo "Scan took " . ($end - $start) . " seconds".PHP_EOL.PHP_EOL;

$scanner = new DirectoryScanner;
$scanner->setPath($path);

echo "----Testing golang scan----".PHP_EOL;
$start = microtime(true);
$scanner->scan();
$end = microtime(true);
echo "Scan took " . ($end - $start) . " seconds".PHP_EOL.PHP_EOL;

echo "----Testing golang scan concurrent----".PHP_EOL;
$start = microtime(true);
$scanner->scanConcurrently();
$end = microtime(true);
echo "Scan took " . ($end - $start) . " seconds".PHP_EOL.PHP_EOL;

echo "----Cleaning Directories----".PHP_EOL;
register_shutdown_function(fn() => delete_test_directory($path));
