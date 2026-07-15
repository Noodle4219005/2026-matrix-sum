#!/usr/bin/env -i bash
#SBATCH -j 2025_matrix_sum
#SBATCH -o matrix_sum.out
#SBATCH -p cscamp
#SBATCH -N 1
#SBATCH -n 1 # TODO: you only need to change this value

nprocs="${SLURM_NTASKS}" # no space here
mpirun -np "${nprocs}" ./matrix_sum
