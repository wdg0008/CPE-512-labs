#!/usr/bin/env make

include ../config/toolchains.mk

# Needed to force make to load modules in the same shell on ASAX
.ONESHELL:

.PHONY: all clean

SOURCES := gnu_cost.c gnu_eff.c gnu_sp.c max_times.c min_times.c
TARGETS := $(SOURCES:.c=.out)

all: $(TARGETS)

$(TARGETS): %.out: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $< -o $@

clean:
	rm -rf $(JUNK)
