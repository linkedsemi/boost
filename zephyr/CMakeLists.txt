if(CONFIG_OPENBMC_BOOST)
    zephyr_library_named(boost)
    # Note: Boost.Coroutine and Boost.Context require FPU double precision support (rv32imafdc)
    # The current target only has single precision FPU (rv32imafc)
    # For timer-only applications, these are not needed - disabled for now
    # TODO: Adapt or implement single-precision versions for future use
    # zephyr_library_sources(${ZEPHYR_CURRENT_MODULE_DIR}/libs/coroutine/src/detail/coroutine_context.cpp
    #                         ${ZEPHYR_CURRENT_MODULE_DIR}/libs/coroutine/src/posix/stack_traits.cpp
    #                         ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/make_riscv32_sysv_elf_gas.S
    #                         ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/jump_riscv32_sysv_elf_gas.S
    #                         )

    # Add source files for Boost.Asio separate compilation
    zephyr_library_sources(${CMAKE_CURRENT_SOURCE_DIR}/asio_separate_compilation.cpp)
    zephyr_library_sources(${CMAKE_CURRENT_SOURCE_DIR}/zephyr_compat.c)
    zephyr_library_sources(${CMAKE_CURRENT_SOURCE_DIR}/socket_ops_stub.cpp)

    zephyr_compile_definitions(
                                # BOOST_ASIO_DISABLE_THREADS - DISABLED to enable thread support
                                BOOST_ALL_NO_LIB
                                BOOST_SYSTEM_NO_DEPRECATED
                                BOOST_ERROR_CODE_HEADER_ONLY
                                BOOST_COROUTINES_NO_DEPRECATION_WARNING
                                BOOST_HAS_UNISTD_H
                                BOOST_ASIO_HAS_UNISTD_H
                                BOOST_ASIO_SEPARATE_COMPILATION
                                BOOST_BEAST_SEPARATE_COMPILATION
                                BOOST_HAS_GETTIMEOFDAY
                                BOOST_ASIO_DISABLE_STD_ALIGNED_ALLOC
                                BOOST_ASIO_HAS_EVENTFD)
    # Ensure __ZEPHYR__ is defined for Boost.Asio chrono_time_traits fix
    zephyr_compile_definitions(__ZEPHYR__)

    # Add openubmc compatibility headers for POSIX networking API stubs
    get_filename_component(OPENUBMC_BASE ${ZEPHYR_BASE} DIRECTORY)
    if(EXISTS ${OPENUBMC_BASE}/openubmc/include)
        zephyr_include_directories(BEFORE ${OPENUBMC_BASE}/openubmc/include)
    endif()

    zephyr_include_directories(${ZEPHYR_CURRENT_MODULE_DIR})

    message("ZEPHYR_CURRENT_LIBRARY: ${ZEPHYR_CURRENT_LIBRARY}")
endif()