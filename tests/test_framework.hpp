#pragma once

#include <iostream>

inline int failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            std::cerr << __FILE__ << ":" << __LINE__ << ": failed: " #cond \
                      << "\n";                                             \
            ++failures;                                                    \
        }                                                                  \
    } while (false)

void test_edge_cases();
void test_random();
void test_rotations();
void test_large();
void test_metrics();
