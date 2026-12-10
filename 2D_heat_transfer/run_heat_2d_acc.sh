#!/bin/bash
  # test for existence of serial version of 2D Heat Transfer file
  if test -f heat_2d_serial.cpp
  then
    echo "Loading NVIDIA HPC compiler" 
    module load nvhpc 
    echo "Compiling heat_2d_serial.cpp using the HPC compiler"
    nvc++ -o heat_2d_serial heat_2d_serial.cpp -fast
  else
    if test -f heat_2d_serial.c
    then
      echo "Loading NVIDIA HPC compiler" 
      module load nvhpc 
      echo "Compiling heat_2d_serial.c using the HPC compiler"
      nvc -o heat_2d_serial heat_2d_serial.c -fast
    else
      cp /home/shared/wells_class/2D_heat_transfer/heat_2d_serial.cpp .
      echo "Loading NVIDIA HPC compiler" 
      module load nvhpc 
      echo "Compiling heat_2d_serial.cpp using the HPC compiler"
      nvc++ -o heat_2d_serial heat_2d_serial.cpp -fast
    fi

  fi
  # test for existence of openacc version of 2D Heat Transfer file
  if test -f heat_2d_acc.cpp
  then
    echo "Compiling heat_2d_acc.cpp using the HPC compiler"
     nvc++ heat_2d_acc.cpp -o heat_2d_acc -fast -acc -Minfo=accel -gpu=cc80,cc90 
  else
    if test -f heat_2d_acc.c
       then
          echo "Compiling heat_2d_acc.c using the HPC compiler"
          nvc heat_2d_acc.c -o heat_2d_acc -fast -acc -Minfo=accel -gpu=cc80,cc90 
    else
       echo "Error: File heat_2d_acc.cpp or heat_2d_acc.c not found!"
       echo "One of these files must be present in current directory before executing this script"
       exit
    fi

  fi
# copy general scripts to the current directory
echo "Copying plot scripting files to current directory"
cp /home/shared/wells_class/2D_heat_transfer/.acc_scripts/* . 
chmod 755 *.sh

# Serial Reference Run
# Queue Name: class
# Number of cores: 1
# Time Limit: 00:20:00 HH:MM:SS
# Memory limit: 18gb
# Nome of job: heat2dserial
echo -e "Scheduling Serial Job on Single Intel Processing Core\n"
echo -e "class\n1\n01:00:00\n8gb\nheat2dserial\n\n" | run_script heat_2d_serial_asax.sh > /dev/null

# NVIDIA Ampere (A100) class GPU Run
# Queue Name: class
# Number of CPU cores: 1 
# Time Limit: 00:20:00 HH:MM:SS
# Memory limit: 18gb
# Number of GPUs: 1
# Nome of job: heat2damperegpu
echo -e "Scheduling OpenACC Job on Ampere class of NVIDIA GPU\n"
echo -e "classgpu\n1\n01:00:00\n8gb\n1\nheat2dampere\n" | run_gpu_class heat_2d_acc_ampere_asax.sh > /dev/null
#
qstat

