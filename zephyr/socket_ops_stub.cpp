/*
 * Copyright (c) 2026, LS0102 Booster
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * boost::throw_exception stubs for Zephyr
 *
 * Note: the poll()-based socket_ops::select() stub that used to live here has
 * been retired. Zephyr's POSIX layer provides a native select() (CONFIG_ZVFS_SELECT),
 * and the upstream implementation in socket_ops.ipp is now compiled as-is via
 * asio_separate_compilation.cpp.
 */

#include <zephyr/kernel.h>
#include <exception>
#include <boost/throw_exception.hpp>
#include <boost/assert/source_location.hpp>

// Stub implementation for boost::throw_exception
namespace boost {

// Minimal throw_exception implementation
void throw_exception(std::exception const& e) {
    // In Zephyr, we can't really throw exceptions properly, so just abort
    printk("Boost exception: %s\n", e.what());
    k_oops();
}

void throw_exception(std::exception const& e, const boost::source_location& loc) {
    printk("Boost exception at %s:%d: %s\n", loc.file_name(), loc.line(), e.what());
    k_oops();
}

} // namespace boost
