# CPE 512 Lab Code

This repository contains code written for [CPE 512 - Intro to Parallel Programming](https://catalog.uah.edu/#/courses/6732c244744e35849f2c6ea9) at [The University of Alabama in Huntsville](https://uah.edu).

It was originally developed for the ASAX supercomputer operated by the [Alabama Supercomputer Authority](https://asc.edu/) which runs Linux with a [PBS job-queueing system](https://en.wikipedia.org/wiki/Portable_Batch_System) to schedule execution of jobs written as bash scripts. These scripts contain examples of how to execute the various programs. Environments are managed with [Lmod: A New Environment Module System — Lmod 9.5.1 documentation](https://lmod.readthedocs.io/en/latest/index.html).

There are four main technologies/frameworks used to parallelize constructs in this code:

1. [POSIX Threads (pthreads)](https://pubs.opengroup.org/onlinepubs/9799919799/)
2. [OpenMP](https://www.openmp.org/)
3. [Message Passing Interface (MPI)](https://www.mpi-forum.org/)
4. [OpenACC](https://www.openacc.org/) (only a little)

It is organized with subfolders for each unit in the class, with most of the code based on serial versions originally provided by the instructor.

>[!Note]
>This project primarily targets UNIX-style/POSIX-compliant environments. Visual Studio on Windows is partially supported, but not the primary focus.

---

## Projects

Each project gets its own separate folder that contains the following:

1. Source Code
2. Bash scripts to queue a job on ASAX
3. A `makefile`
4. A `winbuild.ps1` script
5. (sometimes) data or outputs from previous executions
6. (sometimes) scripts to plot performance metrics
7. (after building) the final executables you can run and test out

There are often many implementations of solutions for a project. Files marked with `_rev<N>` where N is a number are revisions of the same code, and later ones usually are the better form to use. The names of the executables actually tell `make` how to compile it, and some are combinations.

| File Suffix | Uses             |
| ----------- | ---------------- |
| `_PTH`      | pthreads         |
| `_OMP`      | OpenMP           |
| `_MPI`      | MPI C bindings   |
| `_MPI2`     | MPI C++ bindings |
| `_serial`   | regular C++ code |
| `_c`        | C program        |
| `_acc`      | OpenACC for GPUs |

There are some other folders and files which contain useful, non-project code.

| Folder/File             | Purpose                                                                                           |
| ----------------------- | ------------------------------------------------------------------------------------------------- |
| `bin`                   | Binaries provided by the instructor on ASAX (missing some due to license forbidding distribution) |
| `config`                | Build configuration with `make` (or `cl` with PowerShell)                                         |
| `pthread_barrier_macos` | Glue code to implement `pthread_barrier_t` on macOS                                               |
| `ctimer_utils.h`        | Replacement macros for portable execution timing                                                  |
| `randcompat.h`          | Portable implementation of `srand48` and `drand48`                                                |
| `makefile`              | Build everything (also runnable as an executable :)                                               |
| `winbuild.ps1`          | PowerShell script to build non-pthreads code in MSVC                                              |
| `README`                | This :)                                                                                           |

>[!Tip]
>If you use the `clangd` [linter](https://clangd.llvm.org), the `.clangd` file in the repository root will give you correct syntax highlighting and pre-compilation warnings and errors while connected to ASAX or any system it is installed on. I used this extensively in Visual Studio Code by installing the [official extension](https://marketplace.visualstudio.com/items?itemName=llvm-vs-code-extensions.vscode-clangd) with the [Remote Devices extension pack](https://marketplace.visualstudio.com/items?itemName=ms-vscode-remote.vscode-remote-extensionpack).

For the OpenMP implementations without explicit parameters to set the thread count, you can change the number of threads in use with the following before execution.

```bash
# optionally pre-set the number of threads to use
export OMP_NUM_THREADS=4
```

For code written with MPI, you change the number of processes when you invoke it:

```bash
mpiexec -np <processor_count> ./program_goes_here.out
```

>[!Warning]
>There is only one project using OpenACC, and it depends on the NVIDIA HPC compiler for Linux. It only builds on ASAX and only works for NVIDIA Ampere GPUs as currently written, though GCC and clang seem to have experimental support for OpenACC on AMD devices.

### 1D Heat Transfer

This is a stencil computation to simulate the transfer of heat between two known boundary positions at the end of an array. These boundary conditions are hardcoded in the simulation as constant expressions.

```bash
./heat_1d_PTH5.out <active_points> <iterations> <threads>
```

It is parallelized only with `pthreads`, as these were the first assignments we worked on. The first revision is horribly inefficient, but the final one works great.

### 2D Heat Transfer

This is a similar stencil computation to simulate the transfer of heat from a set of boundary conditions on the edge of a matrix by averaging each of the four points adjacent to any point in the temperature matrix. The number of threads to use can be modified separately by using the environment variable. The initial conditions are hardcoded constant expressions.

```bash
# side length of the square matrix used in simulation
./heat_2d_OMP.out <matrix_side_len> <iterations>
```

This project was re-implemented the most, using OpenMP, then several types of MPI communication, and finally in OpenACC (the only project to use it) for GPU acceleration.

| Source                         | Purpose                                                                            |
| ------------------------------ | ---------------------------------------------------------------------------------- |
| `heat_2d_acc_alloc.cpp`        | Experimenting with OpenACC on-gpu memory allocation, pretty slow compared to rev3. |
| `heat_2d_acc_rev1.cpp`         | Initial draft of OpenACC acceleration. DOES NOT COMPILE.                           |
| `heat_2d_acc_rev2.cpp`         | Second version of OpenACC code with explicit data shaping.                         |
| `heat_2d_acc_rev3.cpp`         | Final version using OpenACC, runs fast by swapping pointers                        |
| `heat_2d_acc.cpp`              | Original copy of rev3 that is run in hardcoded benchmarks                          |
| `heat_2d_loc_blk_MPI_rev1.cpp` | First revision of locally blocking MPI simulation                                  |
| `heat_2d_loc_blk_MPI_rev2.cpp` | Second revision of locally blocking MPI simulation                                 |
| `heat_2d_loc_blk_MPI.cpp`      | Starting file that cannot handle remainder processes                               |
| `heat_2d_loc_blk_MPI2.cpp`     | Same as above with C++ bindings                                                    |
| `heat_2d_MPI_OMP.cpp`          | Combo OpenMP and MPI hybrid implementation                                         |
| `heat_2d_non_blk_MPI.cpp`      | Nonblocking MPI stenciled heat simulation                                          |
| `heat_2d_OMP.cpp`              | OpenMP stenciled heat simulation                                                   |
| `heat_2d_serial.c`             | Reference implementation using C                                                   |
| `heat_2d_serial.cpp`           | Reference implementation using C++                                                 |
| `heat_2d_snd_rcv_MPI.cpp`      | Implemented with `MPI_Sendrecv()` messaging                                        |
| `heat_2d_sync_MPI.cpp`         | Uses synchronous `MPI_Ssend()` calls                                               |
| `heat_2d_usr_buf_MPI.cpp`      | Passes messages in user-provided buffers                                           |

There are also quite a lot of scripts in this folder used to benchmark the code in bash and to plot the results with [gnuplot](http://gnuplot.info/). Some of them depend on files or functionality provided on ASAX, but they should be easily adaptable to other systems.

### Add Numbers

These programs were provided in full by the instructor as examples of how to use MPI.

```bash
./add_num_MPI.out <number_of_numbers_to_add>
```

| Source                         | Purpose                                            |
| ------------------------------ | -------------------------------------------------- |
| `add_num_MPI.cpp`              | MPI distributed memory implementation              |
| `add_num_MPI2.cpp`             | C++ binding version of the above                   |
| `add_num_rev_level_PTH1.cpp`   | Recursive pthreads summation code                  |
| `add_num_rec_level_serial.cpp` | Recursive serial case with limited recursion depth |
| `add_num_recursive_serial.cpp` | Recursive serial case without limited depth        |
| `add_num_serial.cpp`           | Reference serial implementation                    |

### Convolution Project

This was my final graduate project for the course in which we were given free reign to implement a parallelized version of any particularly significant algorithm. I chose [Discrete Time Convolution - Engineering LibreTexts](https://eng.libretexts.org/Bookshelves/Electrical_Engineering/Signal_Processing_and_Modeling/Signals_and_Systems_\(Baraniuk_et_al.\)/04%3A_Time_Domain_Analysis_of_Discrete_Time_Systems/4.03%3A_Discrete_Time_Convolution) as the algorithm I wanted to parallelize, as it is critical for efficient signal processing.

Except for `conv_serial_c.c`, the runtime parameters for some files require an array length to utilize and some also take an additional character argument to suppress output (`S`) or write timing results to a CSV (`C`).

```bash
./conv_balanced_OMP.cpp <elements_in_array> [S|C]
```

These implementations vary widely because I started in C with no dynamic memory management or parallelization and ended in C++ with templates, `make_unique` and manual load-balancing in OpenMP `parallel` regions. The core logic of the `convolve` function is the same between them all.

>[!Warning]
>The C++ versions use `requires` clauses to constrain the templates to arithmetic types, so you must compile for the C++20 standard or later.

| Source                    | Purpose                                                                                           |
| ------------------------- | ------------------------------------------------------------------------------------------------- |
| `conv_analysis.m`         | Calculate and plot performance metrics in MATLAB                                                  |
| `conv_balanced_OMP.cpp`   | Explicitly load-balanced OpenMP implementation with nearly perfect efficiency scaling vs. threads |
| `conv_cdefs.h`            | Header declaring logic implemented in these programs                                              |
| `conv_compat.h`           | Macro definitions for source compatibility                                                        |
| `conv_dynamic_OMP_c.c`    | OpenMP implementation in C using dynamic memory allocation (i.e. `malloc`)                        |
| `conv_dynamic_serial_c.c` | Serial implementation in C using dynamic memory                                                   |
| `conv_OMP_c.c`            | C code in OpenMP using just the stack                                                             |
| `conv_OMP.cpp`            | C++ code in OpenMP with dynamic memory allocation and the `guided` loop scheduling policy         |
| `conv_proj.m`             | MATLAB to generate test sequences                                                                 |
| `conv_serial_c.c`         | C code to test out the convolution function without `malloc`                                      |
| `conv_serial.cpp`         | C++ code adapting above but with dynamic memory                                                   |
| `conv_span_serial.cpp`    | Like above but using `std::span` instead of pointers                                              |

There is also a script to benchmark this code across input lengths and thread counts. The CVS files contain these results for guided, dynamic, static, and round robin array distributions, as well as a few benchmarks saved from ASAX directly.

>[!Note]
>The OpenMP `collapse` directive cannot be used for this problem as the bounds are triangular and the work varies over the length of the output array, which makes this a triangular loop.

### Hello World

In keeping with tradition, these starting files were provided by the instructor at the beginning of the semester as an example of how to use each framework to parallelize code. There's not much to write home about here.

### Histogram

These programs generate a set of random numbers and sort them into histogram bins on each process which are then reduced back together on the root MPI process. The arguments are as follows, with a `1` suppressing the output.

```bash
mpiexec -np <num_processes> ./histogram_MPI.out <list_size> <bins> <uplim> <lowlim> [1]
```

| Source                   | Purpose                                                                                  |
| ------------------------ | ---------------------------------------------------------------------------------------- |
| `histogram_MPI_rev1.cpp` | First revision that can handle remainder elements                                        |
| `histogram_MPI_rev2.cpp` | Second revision using built-in MPI collective communication functions (e.g. `MPI_Bcast`) |
| `histogram_MPI.cpp`      | Provided implementation unable to handle remainders                                      |
| `histogram_MPI2.cpp`     | Same as above but with C++ bindings                                                      |
| `histogram_serial.cpp`   | Reference serial implementation                                                          |

### Travelling Salesman Problem

This is the classic algorithm to find the least expensive Hamiltonian cycle in a graph. The functions to generate the matrix of travel costs along edges are the same between each implementation, allowing direct comparison of efficiency. This code will print out the results to the terminal.

>[!Warning]
>The problem here is O(n!) complex and will take huge amounts of time to solve for large graphs. Do not simulate more than 15 cities!

```bash
./tsp_OMP.out <num_cities>
```

| Source           | Purpose                                                       |
| ---------------- | ------------------------------------------------------------- |
| `plotCities.m`   | MATLAB for performance analysis (linear regression) and plots |
| `tsp_OMP.cpp`    | OpenMP implementation of the problem                          |
| `tsp_PTH1.cpp`   | Slow pthreads implementation with global mutex                |
| `tsp_PTH2.cpp`   | Fast pthreads implementation with mutex on final results only |
| `tsp_serial.cpp` | Reference implementation provided in C++                      |

---
## Dependencies and Setup for UNIX-Style Systems

Since these are making use of advanced features of C++ compilers and libraries that extend them, it is important that you follow the subsequent steps carefully to ensure your environment is properly configured.

>[!Tip]
>If you are connecting to ASAX, it is already set up and ready to go. You don't have to do anything! Skip to the section on building with makefiles.
### Linux

You need to install several packages from your distribution's package manager (YUM, pacman, apt, etc.). To get this working on Ubuntu 26.04 LTS, I ran the following:

```bash
sudo apt update && sudo apt upgrade
sudo apt install build-essential gdb openmpi-bin openmpi-common libopenmpi-dev
```

>[!Note]
>This list of packages will vary widely form one distribution to another, but something generally similar should be pretty easy to find.

### Mac OS X

Install Xcode or the Xcode Command Line Tools version 16 or later, then run the following in [Homebrew](https://brew.sh) to install missing dependencies that Apple does not ship.

```zsh
brew install libomp
brew install openmpi
```

The optional `pthread_barrier_t` type from the POSIX standard is not provided on macOS, so on this platform the code in `./pthread_barrier_macos` is built into a static library that is linked into each executable which requires it.

### MSYS2 on Windows

While it is not a full UNIX environment, it is sufficient to build and run all the examples presented in this repository.
If you are unfamiliar with this great project, read about it on the [MSYS2 website](https://msys2.org).

To get started, install `MSYS2` from the Windows Package Manager (requires elevation).

```powershell
winget install MSYS2.MSYS2
```

Once that is done, open the `UCRT64` shell (**not PowerShell or Command Prompt**) from the start menu or in your Windows Terminal and update before pulling the necessary packages:

```bash
# Update and upgrade your system before continuing
pacman -Syu

# Install the necessary packages
pacman -S base-devel mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-msmpi
```

Follow the instructions below in the `UCRT64` shell to build like on other platforms.

### Building on UNIX-Style Systems

The build system for this repository is simply a set of makefiles, as each program is born of a self-contained source file.

On any of the above platforms, you can invoke `make` in the root folder or in any of the subfolders that contain project code. If you set everything up correctly, it should work seamlessly. By default, it uses `g++`.

It uses a `toolchains.mk` file to automatically resolve the OS, apply compatibility patches, and set up processor-specific definitions along with build flags. Most of the targets are built from the pattern rules it contains, making individual project makefiles very short and sweet (check them out if you're curious).

```bash
# build everything in the repository
make

# build everything in parallel on 4 threads, continuing on an error
make -j 4 -k

# remove build artifacts
make clean

# run make in just a subdirectory to build its code
cd hello_world
make

# or target it from the repository root
make hello_world

# go crazy with portable executable files (not recommended)
# they must begin with the literal shebang: #!/usr/bin/env make
chmod +x makefile
./makefile
```

### Building on ASAX

Apparently, the C++ bindings we are learning to use have been deprecated so long that they have been removed from most implementations in the wild today. I did all my work with the C bindings, but the starting files for these are preserved for reference. The old `mpich` implementation installed on ASAX still has it, though, and can be used instead by loading the module first if you wish to manually compile code that uses it.

```bash
# ASAX requires (un)loading modules to reduce namespace collisions
module load mpich
```

>[!Warning]
>Code using this will likely fail to build in the future, and I will not take up the maintenance burden relieved from major software vendors by this removal.

By default, each `makefile` will **not** compile examples that rely on these obsolete C++ bindings. To build them anyways, pass an additional argument to specify that it is being built on ASAX (and you know that you are intentionally using obsolete features).

```bash
make ASAX=1
```

### Try the Intel Compiler

If you have a Linux system with an Intel processor, try installing the [Intel Compiler](https://www.intel.com/content/www/us/en/docs/dpcpp-cpp-compiler/developer-guide-reference/2026-0/overview.html) and setting it up.

>[!Note]
>The last version they released supporting macOS was 2023.x, which is no longer available from the archive. This corresponds to Apple's transition from Intel microprocessors to ARM designs.

To build with this instead of GCC, you can just add an option to your invocation of `make` anywhere in the repository:

```bash
# on ASAX, you have to load the module for the compiler first
module load intel
make INTEL=1

# build everything on ASAX, including obsolete C++ bindings, with the Intel compiler
module load intel
make INTEL=1 ASAX=1
```

---

## Using Microsoft Visual Studio on Windows

>[!Warning]
>Using MSVC is not recommended because most of these programs assume a UNIX-like system and POSIX threads are completely absent and unsupported in Visual Studio. [MSVC support for OpenMP](https://learn.microsoft.com/en-us/cpp/build/reference/openmp-enable-openmp-2-0-support) is limited to the 2.0 standard from 2002. You can get a little further with `/openmp:llvm` for some (experimental!) support for more modern features, though none of the code in this repository needs it.

If you want to try it, install the latest version of Visual Studio with the "C++ Development Workload" and the "Clang tools for Visual Studio" optional component.

Install the [Microsoft MPI](https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi) implementation runtime and Software Development Kit (SDK) from the Windows Package Manager (requires elevation).

```powershell
winget install Microsoft.msmpi
winget install Microsoft.msmpisdk
```

### Building the Code

On Windows, simply run the PowerShell script from the root of the repository (adding the `clean` argument to remove build artifacts) or in any of the sub-folders to build just that folder.

>[!Note]
>This script **must** be invoked from a Developer Command Prompt with the appropriate Visual Studio environment variables set or else it will fail!

```powershell
# build everything that MSVC understands (not pthreads code)
.\winbuild.ps1

# clean build artifacts throughout the repository
.\winbuild.ps1 clean

# build only code in the hello_world folder
cd hello_world
.\winbuild.ps1
```

The individual commands to compile your code can be quite cumbersome to remember and use:

```powershell
# set up by moving to hello_world example code
cd hello_world

# serial code (not so bad)
cl /EHsc /std:c++20 .\hello_world.cpp /Zc:preprocessor

# can't compile pthreads code or combo OpenMP/pthreads code at all

# for OpenMP
cl /EHsc /std:c++20 .\hello_world_OMP.cpp /Zc:preprocessor /openmp

# for MPI, assuming you installed MSMPI and its SDK properly
# (change 64 --> 32 if using a 32-bit system)
cl.exe /EHsc /std:c++20 /I$env:MSMPI_INC /Fe:hello_world_MPI.exe hello_world_MPI.cpp /link /LIBPATH:$env:MSMPI_LIB64 msmpi.lib

# for C code, forcing C with /Tc
cl.exe /nologo /std:c17 /W3 /Fe:conv_serial_c.exe /Tc /Zc:preprocessor conv_serial_c.c
```

>[!Note]
>In Visual Studio, the OpenMP loop index variable must be a signed integral type, so you cannot use `size_t`. See https://learn.microsoft.com/en-us/cpp/error-messages/compiler-errors-2/compiler-error-c3016 for more information.
