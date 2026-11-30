#!/bin/bash
#
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SCATCH -- exclusive
#SBATCH --time=02:00:00
#SBATCH --job-name=monte-carlo
#SBATCH --comment="Run mpi from config"
#SBATCH --output=out.txt
#SBATCH --error=error.txt

echo "N,p,result,time" > results.txt

for p in $(seq 1 8); do
    ./a.out 1000000000 $p >> results.txt
done

./a.out 1000000000 12 >> results.txt
./a.out 1000000000 16 >> results.txt