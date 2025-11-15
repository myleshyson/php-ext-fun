# PHPBench Benchmarks for sdphp Extension

This directory contains PHPBench benchmarks comparing pure PHP matrix multiplication vs the C extension implementation.

## Installation

```bash
cd bench
composer install
```

## Running Benchmarks

### Run all benchmarks
```bash
vendor/bin/phpbench run --report=default
```

### Run with progress output
```bash
vendor/bin/phpbench run --report=default --progress=dots
```

### Run specific groups
```bash
# Only small matrices
vendor/bin/phpbench run --group=small --report=default

# Only C extension benchmarks
vendor/bin/phpbench run --group=c --report=default

# Only pure PHP benchmarks
vendor/bin/phpbench run --group=php --report=default

# Large matrices only
vendor/bin/phpbench run --group=large --report=default
```

### Generate detailed reports
```bash
# Table format
vendor/bin/phpbench run --report=aggregate

# With comparison
vendor/bin/phpbench run --report=default --output=markdown

# Save to file
vendor/bin/phpbench run --report=default --output=markdown > results.md
```

## Benchmark Groups

- `small` - 10×10 matrices
- `medium` - 50×50 matrices
- `large` - 100×100 matrices
- `xlarge` - 200×200 matrices
- `rectangular` - Non-square matrices (50×200×50)
- `php` - Pure PHP implementation
- `c` - C extension implementation

## Understanding Results

PHPBench shows:
- **mean** - Average execution time
- **mode** - Most frequent execution time
- **stdev** - Standard deviation (lower is more consistent)
- **rstdev** - Relative standard deviation (percentage)
- **mem_peak** - Peak memory usage

Lower times are better. The C extension should show significantly lower times, especially for larger matrices.

## Example Output

```
+---------------------------+---------------+------+-----+----------+----------+----------+
| subject                   | groups        | revs | its | mem_peak | mode     | rstdev   |
+---------------------------+---------------+------+-----+----------+----------+----------+
| benchPHP10x10             | small, php    | 10   | 5   | 123kb    | 0.234ms  | ±2.45%   |
| benchCExtension10x10      | small, c      | 10   | 5   | 121kb    | 0.045ms  | ±1.23%   |
| benchPHP100x100           | large, php    | 3    | 5   | 145kb    | 45.2ms   | ±3.12%   |
| benchCExtension100x100    | large, c      | 3    | 5   | 142kb    | 2.1ms    | ±0.89%   |
+---------------------------+---------------+------+-----+----------+----------+----------+
```

In this example, the C extension is ~5x faster for small matrices and ~21x faster for large matrices.