#!/usr/bin/env make

include ../config/toolchains.mk

# Needed to force make to load modules in the same shell on ASAX
.ONESHELL:

# NVIDIA HPC compiler has a different fast math option
NVCPPFLAGS := $(CPPFLAGS) -fast -acc -Minfo=accel -gpu=cc80,cc90

# optimize for speed on code using regular compiler
CPPFLAGS += -O3 -ffast-math
# add -march=native if you are brave and want optimizations

.PHONY: all clean

EXES := heat_2d_loc_blk_MPI_rev1.out \
		heat_2d_loc_blk_MPI_rev2.out \
		heat_2d_loc_blk_MPI.out      \
		heat_2d_MPI_OMP.out          \
		heat_2d_non_blk_MPI.out      \
		heat_2d_OMP.out              \
		heat_2d_serial_c.out         \
		heat_2d_serial.out           \
		heat_2d_snd_rcv_MPI.out      \
		heat_2d_sync_MPI.out         \
		heat_2d_usr_buf_MPI.out

ifeq ($(ASAX),1)
EXES += heat_2d_loc_blk_MPI2.out \
		heat_2d_acc_alloc.out    \
		heat_2d_acc_rev2.out     \
		heat_2d_acc_rev3.out     \
		heat_2d_acc.out
# DO NOT ADD heat_2d_acc_rev1.cpp, as it is supposed to fail compilation
endif

all: $(EXES)

# cannot make this a pattern rule because of default C++ guess
# %.out: %.cpp
# cannot rename this because provided scripts depend on this exact name
heat_2d_serial_c.out: heat_2d_serial.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

# Special target using OpenACC that depends on NVIDIA HPC compiler
heat_2d_acc.out: heat_2d_acc.cpp
ifeq ($(ASAX),1)
	module load nvhpc
endif
	nvc++ $(NVCPPFLAGS) $(CXXFLAGS) $^ -o $@

heat_2d_acc_alloc.out: heat_2d_acc_alloc.cpp
ifeq ($(ASAX),1)
	module load nvhpc
endif
	nvc++ $(NVCPPFLAGS) $(CXXFLAGS) $^ -o $@

heat_2d_acc_rev2.out: heat_2d_acc_rev2.cpp
ifeq ($(ASAX),1)
	module load nvhpc
endif
	nvc++ $(NVCPPFLAGS) $(CXXFLAGS) $^ -o $@

heat_2d_acc_rev3.out: heat_2d_acc_rev3.cpp
ifeq ($(ASAX),1)
	module load nvhpc
endif
	nvc++ $(NVCPPFLAGS) $(CXXFLAGS) $^ -o $@

# static rule to generate MPI revision targets
REV_SOURCES := $(wildcard *MPI_rev[1-9].cpp)
REV_TARGETS := $(REV_SOURCES:.cpp=.out)

$(REV_TARGETS): %.out: %.cpp
ifeq ($(ASAX),1)
	module load openmpi
endif
	$(MPICXX) $(CPPFLAGS) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(JUNK)
