if(CONFIG_OPENBMC_BOOST)
    file(GLOB URL_DETAIL_SRCS
        "${ZEPHYR_CURRENT_MODULE_DIR}/libs/url/src/detail/*.cpp"
    )
    file(GLOB URL_SRCS
        "${ZEPHYR_CURRENT_MODULE_DIR}/libs/url/src/*.cpp"
    )
    file(GLOB URL_RFC_SRCS
        "${ZEPHYR_CURRENT_MODULE_DIR}/libs/url/src/rfc/*.cpp"
    )
    file(GLOB URL_RFC_DETAIL_SRCS
        "${ZEPHYR_CURRENT_MODULE_DIR}/libs/url/src/rfc/detail/*.cpp"
    )
    file(GLOB URL_GRAMMAR_SRCS
        "${ZEPHYR_CURRENT_MODULE_DIR}/libs/url/src/grammar/*.cpp"
    )
    file(GLOB ASIO_SSL_IMPL
        "${ZEPHYR_CURRENT_MODULE_DIR}/boost/asio/ssl/impl/*.ipp"
    )
    file(GLOB ASIO_SSL
        "${ZEPHYR_CURRENT_MODULE_DIR}/boost/asio/ssl/*.hpp"
    )

    zephyr_library()
    zephyr_library_sources(${ZEPHYR_CURRENT_MODULE_DIR}/libs/coroutine/src/detail/coroutine_context.cpp
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/coroutine/src/posix/stack_traits.cpp
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/make_riscv32_sysv_elf_gas.S
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/jump_riscv32_sysv_elf_gas.S
                            ${ZEPHYR_CURRENT_MODULE_DIR}/libs/context/src/asm/jump_riscv32_sysv_elf_gas.S
                            ${ASIO_SSL_IMPL}
                            ${ASIO_SSL}
                            ${URL_RFC_SRCS}
                            ${URL_RFC_DETAIL_SRCS}
                            ${URL_GRAMMAR_SRCS}
                            )
    zephyr_compile_definitions(BOOST_ASIO_DISABLE_THREADS
                                BOOST_ALL_NO_LIB
                                BOOST_SYSTEM_NO_DEPRECATED
                                BOOST_ERROR_CODE_HEADER_ONLY
                                BOOST_COROUTINES_NO_DEPRECATION_WARNING 
                                BOOST_HAS_UNISTD_H
                                BOOST_ASIO_HAS_UNISTD_H
                                BOOST_HAS_GETTIMEOFDAY)
    zephyr_include_directories(${ZEPHYR_CURRENT_MODULE_DIR})
endif()