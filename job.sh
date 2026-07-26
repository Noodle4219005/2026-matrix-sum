#!/usr/bin/env -i bash
#SBATCH -j 2026_matrix_sum
#SBATCH -o matrix_sum.out
#SBATCH -p cscamp
#SBATCh -c 1
#SBATCH -N 1
#SBATCH -n 1 # TODO: you only need to change this value

source /share/hpc-camp/load_spack.sh
spack load openmpi@5.0.10

nprocs="${SLURM_NTASKS}" # no space here
mpirun -np "${nprocs}" ./matrix_sum
