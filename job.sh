#!/usr/bin/env bash
#SBATCH --job-name 2026_matrix_sum
#SBATCH -o matrix_sum.out
#SBATCH -p camp
#SBATCH -t 00:04:00
#SBATCH -c 1
#SBATCH -N 1
#SBATCH -n 4 # TODO: you only need to change this value

source /share/hpc-camp/load_spack.sh
spack load openmpi@5.0.10

nprocs="${SLURM_NTASKS}" # no space here
mpirun -np "${nprocs}" --oversubscribe ./matrix_sum
