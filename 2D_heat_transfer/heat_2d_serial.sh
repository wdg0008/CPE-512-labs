#!/bin/bash
# ASC ASAX
module load nvhpc
make ASAX=1
hostname > heat_2d_serial.txt 
./heat_2d_serial 12 100 >> heat_2d_serial.txt
# execute a 12 x 12 point 2d-heat transfer problem
# for 12 iterations
