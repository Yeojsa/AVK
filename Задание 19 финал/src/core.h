#ifndef CORE_H
#define CORE_H

#include <stddef.h>

void sgemm(size_t n, const float * restrict a, const float * restrict b, float * restrict c);

#endif
