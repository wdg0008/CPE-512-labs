#!/bin/bash
# gnuplot is part of anaconda's environment
module load anaconda/3-2026.07
gnuplot ./heat_2d_acc_tm_asax.gnu 
#
/home/shared/wells_class/.bin/gnu_sp heat_2d_serial_tm.txt heat_2d_acc_ampere_tm.txt > heat_2d_ampere_sp.txt
/home/shared/wells_class/.bin/gnu_sp heat_2d_serial_var_iterations_tm.txt heat_2d_acc_ampere_var_iterations_tm.txt > heat_2d_ampere_var_iterations_sp.txt
gnuplot ./heat_2d_acc_sp_asax.gnu

