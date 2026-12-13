/*!
 * \file ctimer_utils.h
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Provides simple execution timing macros for C and C++ programs
 * \remarks Drop-in replacement for the UNIX-dependent ones my professor used
 * \version 0.1
 * \date 2026-11-22
 * 
 * \copyright Copyright (c) 2026
 * 
 */

#ifndef CTIMER_UTILS_H
#define CTIMER_UTILS_H

#include <time.h>

struct timespec tv1 = {0, 0};
struct timespec tv2 = {0, 0};

#define TIMER_CLEAR \
    do { tv1 = {}; tv2 = {}; } while (0)

#define TIMER_START \
    timespec_get(&tv1, TIME_UTC)

#define TIMER_ELAPSED \
    (difftime(tv2.tv_sec, tv1.tv_sec) + \
     ((double)tv2.tv_nsec - (double)tv1.tv_nsec) / 1e9)

#define TIMER_STOP \
    timespec_get(&tv2, TIME_UTC)

#endif
