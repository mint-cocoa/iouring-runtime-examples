cmake_minimum_required(VERSION 3.22)

project(iouring_runtime_examples LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

find_package(iouring CONFIG REQUIRED)

option(BUILD_CORE_EXAMPLES "Build core runtime examples" ON)
option(BUILD_HTTP_EXAMPLES "Build HTTP examples" ON)
option(BUILD_STREAM_EXAMPLES "Build TCP stream proxy examples" ON)
option(BUILD_GAME_EXAMPLES "Build game packet examples" ON)
option(BUILD_ACTIVITY_EXAMPLES "Build activity/media examples" ON)
option(BUILD_EXAMPLE_TESTS "Build tests for example-owned code" OFF)

function(require_iouring_target target_name option_name)
    if(NOT TARGET ${target_name})
        message(FATAL_ERROR
            "${option_name}=ON requires ${target_name}. "
            "Install iouring-runtime with the matching module enabled.")
    endif()
endfunction()

if(BUILD_CORE_EXAMPLES)
    require_iouring_target(iouring::runtime BUILD_CORE_EXAMPLES)
    add_subdirectory(core/core_echo)
    add_subdirectory(core/core_idle_echo)
endif()

if(BUILD_HTTP_EXAMPLES)
    require_iouring_target(iouring::http BUILD_HTTP_EXAMPLES)
    add_subdirectory(http/file_store_server)
    add_subdirectory(http/dropapp)
    add_subdirectory(http/hello_http)
    add_subdirectory(http/speedtest_server)
    add_subdirectory(http/status_server)
    add_subdirectory(http/webhook_inbox)
endif()

if(BUILD_STREAM_EXAMPLES)
    require_iouring_target(iouring::stream BUILD_STREAM_EXAMPLES)
    add_subdirectory(stream/tcp_reverse_proxy)
endif()

if(BUILD_GAME_EXAMPLES)
    require_iouring_target(iouring::game BUILD_GAME_EXAMPLES)
    find_package(Protobuf REQUIRED)
    find_package(spdlog REQUIRED)
    add_subdirectory(game/dungeon_packet_echo)
    add_subdirectory(game/dungeon_full_server)
endif()

if(BUILD_ACTIVITY_EXAMPLES)
    require_iouring_target(iouring::media BUILD_ACTIVITY_EXAMPLES)
    find_package(OpenSSL REQUIRED)
    add_subdirectory(activity/server)
endif()

if(BUILD_EXAMPLE_TESTS)
    if(NOT BUILD_GAME_EXAMPLES)
        message(FATAL_ERROR
            "BUILD_EXAMPLE_TESTS=ON currently requires BUILD_GAME_EXAMPLES=ON")
    endif()
    enable_testing()
    find_package(GTest REQUIRED)
    add_executable(test_outbound_mailbox
        tests/game/test_outbound_mailbox.cpp
        game/dungeon_full_server/src/net/outbound_mailbox.cpp)
    target_include_directories(test_outbound_mailbox PRIVATE
        game/dungeon_full_server/src)
    target_link_libraries(test_outbound_mailbox PRIVATE
        iouring::game
        GTest::gtest_main)
    add_test(NAME test_outbound_mailbox COMMAND test_outbound_mailbox)
endif()
