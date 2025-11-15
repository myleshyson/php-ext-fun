<?php

namespace Sdphp\Benchmark;

use PhpBench\Attributes as Bench;

class MatrixMultiplicationBench
{
    private array $matrix10x10_a;
    private array $matrix10x10_b;
    private array $matrix50x50_a;
    private array $matrix50x50_b;
    private array $matrix100x100_a;
    private array $matrix100x100_b;
    private array $matrix200x200_a;
    private array $matrix200x200_b;
    private array $matrix50x200_a;
    private array $matrix200x50_b;

    public function __construct()
    {
        if (!extension_loaded('sdphp')) {
            throw new \RuntimeException('sdphp extension is not loaded');
        }

        // Pre-generate matrices to avoid measuring generation time
        $this->matrix10x10_a = MatrixHelper::generateMatrix(10, 10);
        $this->matrix10x10_b = MatrixHelper::generateMatrix(10, 10);

        $this->matrix50x50_a = MatrixHelper::generateMatrix(50, 50);
        $this->matrix50x50_b = MatrixHelper::generateMatrix(50, 50);

        $this->matrix100x100_a = MatrixHelper::generateMatrix(100, 100);
        $this->matrix100x100_b = MatrixHelper::generateMatrix(100, 100);

        $this->matrix200x200_a = MatrixHelper::generateMatrix(200, 200);
        $this->matrix200x200_b = MatrixHelper::generateMatrix(200, 200);

        $this->matrix50x200_a = MatrixHelper::generateMatrix(50, 200);
        $this->matrix200x50_b = MatrixHelper::generateMatrix(200, 50);
    }

    #[Bench\Subject]
    #[Bench\Groups(['small', 'php'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(10)]
    public function benchPHP10x10(): void
    {
        MatrixHelper::multiplyPHP($this->matrix10x10_a, $this->matrix10x10_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['small', 'c'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(10)]
    public function benchCExtension10x10(): void
    {
        MatrixHelper::multiplyCExtension($this->matrix10x10_a, $this->matrix10x10_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['medium', 'php'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(5)]
    public function benchPHP50x50(): void
    {
        MatrixHelper::multiplyPHP($this->matrix50x50_a, $this->matrix50x50_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['medium', 'c'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(5)]
    public function benchCExtension50x50(): void
    {
        MatrixHelper::multiplyCExtension($this->matrix50x50_a, $this->matrix50x50_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['large', 'php'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(3)]
    public function benchPHP100x100(): void
    {
        MatrixHelper::multiplyPHP($this->matrix100x100_a, $this->matrix100x100_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['large', 'c'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(3)]
    public function benchCExtension100x100(): void
    {
        MatrixHelper::multiplyCExtension($this->matrix100x100_a, $this->matrix100x100_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['xlarge', 'php'])]
    #[Bench\Iterations(3)]
    #[Bench\Revs(1)]
    public function benchPHP200x200(): void
    {
        MatrixHelper::multiplyPHP($this->matrix200x200_a, $this->matrix200x200_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['xlarge', 'c'])]
    #[Bench\Iterations(3)]
    #[Bench\Revs(1)]
    public function benchCExtension200x200(): void
    {
        MatrixHelper::multiplyCExtension($this->matrix200x200_a, $this->matrix200x200_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['rectangular', 'php'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(3)]
    public function benchPHP50x200x50(): void
    {
        MatrixHelper::multiplyPHP($this->matrix50x200_a, $this->matrix200x50_b);
    }

    #[Bench\Subject]
    #[Bench\Groups(['rectangular', 'c'])]
    #[Bench\Iterations(5)]
    #[Bench\Revs(3)]
    public function benchCExtension50x200x50(): void
    {
        MatrixHelper::multiplyCExtension($this->matrix50x200_a, $this->matrix200x50_b);
    }
}
