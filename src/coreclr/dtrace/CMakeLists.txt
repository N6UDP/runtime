# CMakeLists.txt — DTrace/USDT probe build integration for CoreCLR
#
# Detects sys/sdt.h (Linux USDT) and optionally the dtrace command
# for generating provider headers from dotnet.d. Sets ENABLE_DTRACE
# when USDT support is available. Falls back to no-ops otherwise.
#
# Two probe paths:
#   1. sys/sdt.h found → use DTRACE_PROBEn() macros directly (most Linux distros)
#   2. dtrace command found → also generate dotnet_provider.h from dotnet.d
#      (macOS/Solaris, or Linux with full dtrace installed)

include(CheckIncludeFile)
check_include_file("sys/sdt.h" HAVE_SYS_SDT_H)

find_program(DTRACE_COMMAND dtrace)

if(HAVE_SYS_SDT_H OR DTRACE_COMMAND)
    add_definitions(-DENABLE_DTRACE)

    if(HAVE_SYS_SDT_H)
        add_definitions(-DHAVE_SYS_SDT_H)
    endif()

    if(DTRACE_COMMAND)
        add_definitions(-DHAVE_DTRACE_COMMAND)

        set(DOTNET_PROVIDER_H "${CMAKE_CURRENT_BINARY_DIR}/dotnet_provider.h")
        add_custom_command(
            OUTPUT ${DOTNET_PROVIDER_H}
            COMMAND ${DTRACE_COMMAND} -h
                    -s ${CMAKE_CURRENT_SOURCE_DIR}/dotnet.d
                    -o ${DOTNET_PROVIDER_H}
            DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/dotnet.d
            COMMENT "Generating USDT provider header from dotnet.d"
        )
        add_custom_target(dotnet_provider_header DEPENDS ${DOTNET_PROVIDER_H})
        include_directories(${CMAKE_CURRENT_BINARY_DIR})
    endif()

    message(STATUS "USDT probes enabled (sys/sdt.h: ${HAVE_SYS_SDT_H}, dtrace: ${DTRACE_COMMAND})")
else()
    message(STATUS "USDT probes disabled — no sys/sdt.h or dtrace command found")
endif()
