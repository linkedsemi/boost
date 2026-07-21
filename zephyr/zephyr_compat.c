/*
 * Copyright (c) 2026, LS0102 Booster
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * This source file provides POSIX stub implementations for Zephyr
 * required by Boost.Asio separate compilation
 */

#include <zephyr/kernel.h>
#include <errno.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

// Stub implementations for pipe() - not available in Zephyr
int pipe(int fd[2]) {
    (void)fd;
    errno = ENOSYS;
    return -1;
}

// Stub implementation for posix_memalign() - not available in Zephyr
// Note: eventfd and sleep are provided by Zephyr's POSIX layer
int posix_memalign(void** memptr, size_t alignment, size_t size) {
    // For simplicity, just use malloc() and ignore alignment requirements
    // This may cause issues with aligned allocations, but works for basic functionality
    (void)alignment;
    void* ptr = malloc(size);
    if (ptr == NULL) {
        *memptr = NULL;
        return ENOMEM;
    }
    *memptr = ptr;
    return 0;
}
