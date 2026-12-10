// 2-D temperature Example  -- OpenACC stub
// Same code as in heat_2d_serial.cpp
// you are to add your openacc directives to accelerate the computation
/*
To compile on the Alabama Supercomputer's ASA-X System
   Nvidia HPC Compiler
      module load nvhpc
      nvc++ heat_2d_acc.cpp -o heat_2d_acc -acc -Minfo=accel -gpu=cc80,cc90

To execute on the Alabama Supercomputer's ASA-X system
   GNU Compiler
      run_gpu_class heat_2d_acc_test.sh
      where heat_2d_acc_test.sh is a script file that contains
         #!/bin/bash
         module load nvhpc
         ./heat_2d_acc 12 100 >heat_2d_acc_test.txt
         # execute a 12 x 12 point 2d-heat transfer problem
         # for 12 iterations
*/

#include <stdlib.h>
#include <iostream>
#include <iomanip>
#include <memory>
#include <openacc.h>

#include "../ctimer_utils.h"

using namespace std;

// Global Constants
constexpr int ROOM_TEMP = 20;       // temperature everywhere except the fireplace
constexpr int FIREPLACE_TEMP = 100; // temperature at upper/right boundary

constexpr double start_fac = 0.3;
constexpr double stop_fac = 0.7;

int n;                // number of non boundary condition rows in problem
int num_iterations;   // number of successive iterations before terminating

int total_rows;       // total number of rows including
                      // including boundary condition rows

int total_cols;       // total number of columns including
                      // boundary condition columns

double *temp;         // pointer to shared temperature
                      // array row-ordered storage

double *temp_buf;     // next iteration pointer to shared temperature
                      // array row-ordered storage

// Old style macro to give the illusion of 2D memory for arbitrary array
#define MAP2D(arr,x,y) arr[(x)*total_cols+y]

// routine to initialize the temperature vector and the temperature at the
// boundary
void init_temp(double* matrix) {
    const int fp_start = start_fac * static_cast<double>(n);
    const int fp_end = stop_fac * static_cast<double>(n);

    // Set leftmost boundary condition on process 0
    for (int row=0;row < total_rows; row++) {
        for (int col=0;col<total_cols;col++) {
            if (row == 0) {
                MAP2D(matrix, row, col) = 
                    (col<=fp_start || col > fp_end) ? ROOM_TEMP : FIREPLACE_TEMP;
            }
            else {
                MAP2D(matrix,row,col) = ROOM_TEMP;
            }
        }
    }
}

// initialize only the edges
// use funny deviceptr pragmas for on-GPU memory
void init_bounds(double* matrix) {
    const int fp_start = start_fac * static_cast<double>(n);
    const int fp_end = stop_fac * static_cast<double>(n);

    const int len = total_cols*total_rows;

    #pragma acc data present(matrix[0:len])
    {
        #pragma acc parallel loop
        for (int col = 0; col < total_cols; col++) {
            MAP2D(matrix, 0, col) = 
                (col<=fp_start || col > fp_end) ? ROOM_TEMP : FIREPLACE_TEMP;
            MAP2D(matrix, total_rows-1, col) = ROOM_TEMP;
        }
        
        #pragma acc parallel loop
        for (int row = 0; row < total_rows; row++) {
            MAP2D(matrix, row, 0) = ROOM_TEMP;
            MAP2D(matrix, row, total_cols-1) = ROOM_TEMP;
        }
    }
}

void compute_temp() {
    const int len = total_rows*total_cols;
    
    #pragma acc data copy(temp[0:len]) create(temp_buf[0:len])
    {
        init_bounds(temp_buf);

        for (int i=0;i<num_iterations;i++) {

            #pragma acc parallel loop collapse(2) present(temp[0:len], temp_buf[0:len])
            for (int j = 1; j <= n;j++) {
                for (int k = 1; k <= total_cols-2; k++) {
                    MAP2D(temp_buf,j,k)= 0.25 * (
                        MAP2D(temp, j-1, k) + MAP2D(temp, j+1, k) +
                        MAP2D(temp, j, k-1) + MAP2D(temp, j, k+1)
                    );
                }
            }
            // host-side swap
            double* old = temp;
            temp = temp_buf;
            temp_buf = old;
        }
    }
}

// routine to display temperature values at each point including the
// boundary points
void print_temp(void) {
    cout << "Temperature Matrix Including Boundary Points" << endl;
    for (int row=0;row<total_rows;row++) {
        for (int col=0;col<total_cols;col++) {
            cout << left << setw(8) << MAP2D(temp,row,col) << " ";
        }
        cout << endl << flush;
    }
}

// Routine that performs a simple 64-bit integer checksum
// of the binary contents of the final Temp array
// This is used to perform a quick comparison of the
// results to insure that modifications to the original
// program did not affect the accuracy of the computation
unsigned long long int checksum(void) {
    void *ptr;
    unsigned long long int sum = 0;
    for (int row=0;row<total_rows;row++) {
        for (int col=0;col<total_cols;col++) {
            ptr=(void *) &MAP2D(temp,row,col);
            sum += *(unsigned long long int *) ptr;
        }
    }
    return sum;
}

void print_usage_instructions(char *command) {
    cout << "Usage: " << command <<
        " [Dim n = num row/cols square matrices] [Number Iterations] " <<
        "<x>" << endl <<
        "   where optional argument x = " << endl <<
        "       H suppress output -- print n,runtime and" << endl <<
        "                            checksum in human readable format" << endl <<
        "       S suppress output -- print checkSum" << endl <<
        "       C suppress output -- print n,runtime" << endl <<
        "                            in CSV format" << endl <<
        "       G suppress output -- print n,runtime" << endl <<
        "                            in gnuplot format" << endl;

        exit(1);
}

int main (int argc, char *argv[]){

    if (argc!=3 && argc!=4) {
        print_usage_instructions(argv[0]);
    }

    // get total number of points not counting boundary points
    // from first command line argument
    // Warning No Error Checking
    n = atoi(argv[1]);

    // get total number of iterations to run simulation
    // Warning No Error Checking
    num_iterations = atoi(argv[2]);

    // set total columns plus boundary points
    total_rows = n+2; // total rows plus boundary points

    // set total columns plus boundary points
    total_cols = n+2; // total columns plus boundary points

    const int length = total_rows*total_cols;

    // dynamically allocate shared memory to
    // temp and temp_buf arrays
    unique_ptr<double[]> tm = make_unique<double[]>(length);
    temp = tm.get();

    unique_ptr<double[]> tb = make_unique<double[]>(length);
    temp_buf = tb.get();

    // initialize temperature matrix
    init_temp(temp);

    // begin timer
    TIMER_CLEAR;
    TIMER_START;

    // compute new temps
    compute_temp();

    // stop timer
    TIMER_STOP;

    // print out the results if there is no suppress output argument
    if (argc==3) {
        print_temp(); // print out the results
        // print time in normal human readable format
        cout << "Execution Time = " << TIMER_ELAPSED << " Seconds"
             << endl;
        cout << "64 bit Checksum = " << checksum() << endl;
    }
    // if there exists a 4th argument, then suppress the output
    else {
        // print time in gnuplot format
        if (*argv[3]=='G') {
            cout << n << " " << TIMER_ELAPSED << endl;
        }
        // print time in CSV format
        else if (*argv[3]=='C') {
            cout << n << "," << TIMER_ELAPSED << endl;
        }
        // print 64 bit checkSum
        else if (*argv[3]=='S') {
            cout << "64 bit Checksum = " << checksum() << endl;
        }
        else if (*argv[3]=='H') {
           // print time and Checksum in normal human readable format
           cout << "Number of active data points =" << n << endl;
           cout << "Execution Time = " << TIMER_ELAPSED << " Seconds"
                << endl;
            cout << "64 bit Checksum = " << checksum() << endl;
        }
    }
}
