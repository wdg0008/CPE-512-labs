#!/bin/bash
echo -n "# asax hostname = " > heat_2d_acc_ampere_tm.txt
hostname >> heat_2d_acc_ampere_tm.txt
module load nvhpc
#save specific GPU info in a file
nvaccelinfo > heat_2d_gpu_info.txt
./heat_2d_acc 32    1000 G >> heat_2d_acc_ampere_tm.txt 
./heat_2d_acc 64    1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 128   1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 256   1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 512   1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 1024  1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 2048  1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 4096  1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 8192  1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 12288 1000 G >> heat_2d_acc_ampere_tm.txt
./heat_2d_acc 16384 1000 G >> heat_2d_acc_ampere_tm.txt
#
echo -n "# asax hostname = " > .heat_2d_acc_ampere_var_iterations_tm.txt
hostname >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '1  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384    1    G >> .heat_2d_acc_ampere_var_iterations_tm.txt 
echo -n '5  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384    5    G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '10  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384   10   G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '30  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384   30   G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '50  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384   50   G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '75  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384   75   G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '100  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384   100  G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '200  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384  200  G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '250  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384  250  G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '300  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384  300 G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '400  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384  400 G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '500  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384  500 G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '750  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384 750 G >> .heat_2d_acc_ampere_var_iterations_tm.txt
echo -n '1000  ' >> .heat_2d_acc_ampere_var_iterations_tm.txt
./heat_2d_acc 16384 1000 G >> .heat_2d_acc_ampere_var_iterations_tm.txt
#
# remove middle column in .heat_2d_acc_ampere_var_iterations_tm.txt file
cat .heat_2d_acc_ampere_var_iterations_tm.txt | sed -e 's/ 16384 / /g' > heat_2d_acc_ampere_var_iterations_tm.txt
rm .heat_2d_acc_ampere_var_iterations_tm.txt

