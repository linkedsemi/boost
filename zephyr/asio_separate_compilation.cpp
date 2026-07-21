/*
 * Copyright (c) 2026, LS0102 Booster
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * This source file provides Boost.Asio separate compilation support for Zephyr
 */

// Zephyr kernel and POSIX compatibility headers
#include <zephyr/kernel.h>
#include <errno.h>
#include <fcntl.h>

// Zephyr-specific compatibility definitions for Boost.Asio
#include <zephyr/net/net_ip.h>

// Define ip_mreq structure for Zephyr compatibility
#ifdef __ZEPHYR__
#ifndef _IP_MREQ_DEFINED
struct ip_mreq {
    struct in_addr imr_multiaddr;  /* IP multicast address of group */
    struct in_addr imr_interface;  /* Local IP address of interface */
};
#define _IP_MREQ_DEFINED
#endif
#endif

// POSIX constants for Boost.Asio internal use
// These are provided here since Zephyr's POSIX API may not have all of them
#ifndef F_SETFD
#define F_SETFD 2
#endif
#ifndef FD_CLOEXEC
#define FD_CLOEXEC 1
#endif

// Stub pipe() implementation for Boost.Asio internal use
// Note: Only provide if not already available from Zephyr's POSIX API
extern "C" {
    __attribute__((weak)) int pipe(int fd[2]) {
        (void)fd;
        errno = ENOSYS;
        return -1;
    }
}

// Disable std::aligned_alloc which is not available in newlib
// This must come before any Boost headers
#define BOOST_ASIO_HAS_STD_ALIGNED_ALLOC 0

// Include Boost.Asio config first and undef the problematic macro
#include <boost/asio/detail/config.hpp>
#undef BOOST_ASIO_HAS_STD_ALIGNED_ALLOC

#define BOOST_ASIO_SEPARATE_COMPILATION

// Core scheduler and reactor implementation
#include <boost/asio/detail/impl/scheduler.ipp>
#include <boost/asio/detail/impl/thread_context.ipp>
#include <boost/asio/detail/impl/timer_queue_set.ipp>
#include <boost/asio/detail/impl/select_reactor.ipp>

// Service registry
#include <boost/asio/detail/impl/service_registry.ipp>

// Execution context
#include <boost/asio/impl/io_context.ipp>
#include <boost/asio/impl/execution_context.ipp>

// Strand support
#include <boost/asio/detail/impl/strand_service.ipp>
#include <boost/asio/detail/impl/strand_executor_service.ipp>

// Error handling
#include <boost/asio/detail/impl/throw_error.ipp>
#include <boost/asio/impl/error.ipp>

// Handler allocation hooks - required for futures support
#include <boost/asio/impl/handler_alloc_hook.ipp>

// Cancellation support - required for futures and timers
#include <boost/asio/impl/cancellation_signal.ipp>

// Any I/O executor - required for generic executor support
#include <boost/asio/impl/any_io_executor.ipp>

// Interrupters
#include <boost/asio/detail/impl/eventfd_select_interrupter.ipp>

// Execution context support
#include <boost/asio/detail/impl/posix_event.ipp>

// Socket operations - Zephyr's POSIX layer (CONFIG_NET_SOCKETS + CONFIG_POSIX_API)
// provides the full set of networking APIs this file needs; ioctl() comes from
// CONFIG_XOPEN_STREAMS (selected by OPENBMC_BOOST in zephyr/Kconfig).
#include <boost/asio/detail/impl/socket_ops.ipp>

// Interrupters - pipe_select_interrupter requires pipe() which may not be available
#include <boost/asio/detail/impl/socket_select_interrupter.ipp>
// #include <boost/asio/detail/impl/pipe_select_interrupter.ipp>
#include <boost/asio/detail/impl/null_event.ipp>

// Thread support
#include <boost/asio/detail/impl/posix_thread.ipp>
#include <boost/asio/detail/impl/posix_mutex.ipp>
#include <boost/asio/detail/impl/posix_tss_ptr.ipp>

// Exception handling support
#include <boost/asio/impl/multiple_exceptions.ipp>

// Execution support
#include <boost/asio/execution/impl/bad_executor.ipp>
