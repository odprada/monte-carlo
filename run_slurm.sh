#!/bin/bash
#
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --cpus-per-task=4
#SBATCH --exclusive
#SBATCH --time=00:20:00
#SBATCH --job-name=monte-carlo
#SBATCH --comment="run pthreads"
#SBATCH --output=out.txt
#SBATCH --error=error.txt

echo "N,p,result,error,time" > results.txt

for p in $(seq 1 8); do
    ./a.out 1000000000 $p >> results.txt
done

./a.out 1000000000 12 >> results.txt
./a.out 1000000000 16 >> results.txt