/* SPDX-License-Identifier: BSD-2-Clause */
/* Copyright (c) 2026 Dušan Simić. Clean-room implementation, see reference/PROVENANCE.md */
/* Minimal unit-test macros (no external framework). One executable per suite. */
#ifndef TEST_H
#define TEST_H

#include <stdio.h>

static int test_failures = 0;
static int test_checks = 0;

#define CHECK(cond)                                                                                \
    do {                                                                                           \
        test_checks++;                                                                             \
        if (!(cond)) {                                                                             \
            test_failures++;                                                                       \
            printf("%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond);                        \
        }                                                                                          \
    } while (0)

#define CHECK_EQ(a, b)                                                                             \
    do {                                                                                           \
        long long test_a_ = (long long)(a), test_b_ = (long long)(b);                              \
        test_checks++;                                                                             \
        if (test_a_ != test_b_) {                                                                  \
            test_failures++;                                                                       \
            printf("%s:%d: CHECK_EQ failed: %s == %s (0x%llX vs 0x%llX, %lld vs %lld)\n",          \
                   __FILE__, __LINE__, #a, #b, (unsigned long long)test_a_,                        \
                   (unsigned long long)test_b_, test_a_, test_b_);                                 \
        }                                                                                          \
    } while (0)

/** Print a summary and return the process exit code. */
#define TEST_RESULT(suite)                                                                         \
    (printf("%s: %d checks, %d failures\n", (suite), test_checks, test_failures),                  \
     test_failures == 0 ? 0 : 1)

#endif
