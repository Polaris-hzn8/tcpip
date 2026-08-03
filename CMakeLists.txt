cmake_minimum_required(VERSION 3.16)

project(UniqueTCP C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT DEFINED NPCAP_ROOT)
  set(NPCAP_ROOT "${CMAKE_SOURCE_DIR}/npcap")
endif()

if(NOT DEFINED UniqueTCP_ROOT)
  set(UniqueTCP_ROOT "${CMAKE_SOURCE_DIR}/unique_tcp")
endif()

add_subdirectory(unique_tcp)

add_subdirectory(test/test_apps)
add_subdirectory(test/test_npcap_send)
add_subdirectory(test/test_npcap_receive)
