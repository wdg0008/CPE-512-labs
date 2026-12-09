#!/bin/bash
# ASC ASAX
make ASAX=1
module load nvhpc #load Nvidia HPC compiler environment
#save gpu info to the beginning of the heat_2d_acc_test.txt file
nvaccelinfo > heat_2d_acc_test.txt
echo "*****************************************" >> heat_2d_acc_test.txt
# ./heat_2d_acc.out 12 100 >> heat_2d_acc_test.txt
./heat_2d_acc.out 16384 1000 H >> heat_2d_acc_test.txt
