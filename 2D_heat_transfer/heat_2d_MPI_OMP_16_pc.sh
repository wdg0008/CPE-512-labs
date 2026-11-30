#!/bin/bash
# UAH Picocluster
#
# 16 MPI Process Case
# This script executes the n x n point 2d-heat transfer problem 
# sweeping n from 32 to 16,384 for a total of 10 runs.
# For each run, a total of 100 iterations is executed. The G 
# option causes the output data to be suppressed and the 
# execution time for each run to be outputed in a format
# that it can be used by the gnuplot application. Data is 
# plotted in textual format in x y format, where x
# is the value of n and y is the execution time in seconds. The
# output of each run is concatenated and placed in the file
# "heat_2d_MPI_OMP_16_?_tm.txt" by the redirect operators 
# in this script, where ? is the number of active threads that
# are spawned on each MPI process.

export OMP_NUM_THREADS=1
mpiexec ./heat_2d_MPI_OMP    32 100 G >  heat_2d_MPI_OMP_16_1_tm.txt 
mpiexec ./heat_2d_MPI_OMP    64 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP   128 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP   256 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP   512 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP  1024 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP  2048 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP  4096 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP  8192 100 G >> heat_2d_MPI_OMP_16_1_tm.txt
mpiexec ./heat_2d_MPI_OMP 16384 100 G >> heat_2d_MPI_OMP_16_1_tm.txt

export OMP_NUM_THREADS=2
mpiexec ./heat_2d_MPI_OMP    32 100 G >  heat_2d_MPI_OMP_16_2_tm.txt 
mpiexec ./heat_2d_MPI_OMP    64 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP   128 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP   256 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP   512 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP  1024 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP  2048 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP  4096 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP  8192 100 G >> heat_2d_MPI_OMP_16_2_tm.txt
mpiexec ./heat_2d_MPI_OMP 16384 100 G >> heat_2d_MPI_OMP_16_2_tm.txt

export OMP_NUM_THREADS=3
mpiexec ./heat_2d_MPI_OMP    32 100 G >  heat_2d_MPI_OMP_16_3_tm.txt 
mpiexec ./heat_2d_MPI_OMP    64 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP   128 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP   256 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP   512 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP  1024 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP  2048 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP  4096 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP  8192 100 G >> heat_2d_MPI_OMP_16_3_tm.txt
mpiexec ./heat_2d_MPI_OMP 16384 100 G >> heat_2d_MPI_OMP_16_3_tm.txt

export OMP_NUM_THREADS=4
mpiexec ./heat_2d_MPI_OMP    32 100 G >  heat_2d_MPI_OMP_16_4_tm.txt 
mpiexec ./heat_2d_MPI_OMP    64 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP   128 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP   256 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP   512 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP  1024 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP  2048 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP  4096 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP  8192 100 G >> heat_2d_MPI_OMP_16_4_tm.txt
mpiexec ./heat_2d_MPI_OMP 16384 100 G >> heat_2d_MPI_OMP_16_4_tm.txt

