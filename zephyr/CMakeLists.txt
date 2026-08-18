if(CONFIG_OPENBMC_BOOST)
    zephyr_library_named(boost)
    zephyr_library_sources(${ZEPHYR_CURRENT_MODULE_DIR}/libs/coroutine/src/detail/coroutine_context.cpp
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/coroutine/src/posix/stack_traits.cpp
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/make_riscv32_sysv_elf_gas.S
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/jump_riscv32_sysv_elf_gas.S
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/url/src/src.cpp
                            # ${ZEPHYR_CURRENT_MODULE_DIR}/libs/system/src/error_code.cpp
                            )

    zephyr_compile_definitions(BOOST_ASIO_DISABLE_THREADS
                                BOOST_ALL_NO_LIB
                                BOOST_SYSTEM_NO_DEPRECATED
                                BOOST_ERROR_CODE_HEADER_ONLY
                                BOOST_COROUTINES_NO_DEPRECATION_WARNING
                                BOOST_HAS_UNISTD_H
                                BOOST_ASIO_HAS_UNISTD_H
                                # BOOST_ASIO_SEPARATE_COMPILATION
				                BOOST_ASIO_HAS_PTHREADS
                                # BOOST_BEAST_SEPARATE_COMPILATION
                                BOOST_HAS_GETTIMEOFDAY
                                BOOST_BEAST_NO_POSIX_FADVISE
                                BOOST_BEAST_USE_POSIX_FILE)

    zephyr_library_include_directories(${ZEPHYR_CURRENT_MODULE_DIR})

    zephyr_export_include_directories(${ZEPHYR_CURRENT_MODULE_DIR})

    zephyr_library_link_libraries(zephyr-osal)

    zephyr_library_compile_options(-Wno-implicit-fallthrough)

endif()
