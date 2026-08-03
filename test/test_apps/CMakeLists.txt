file(GLOB ECHO_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/echo/*.c")
file(GLOB PING_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/ping/*.c")
file(GLOB TEST_APPS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")

add_executable(test_apps
  ${ECHO_SOURCES}
  ${PING_SOURCES}
  ${TEST_APPS_SOURCES}
)

# 设置输出目录
set_target_properties(test_npcap_receive PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/output
)

target_include_directories(test_apps PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}"
  "$<BUILD_INTERFACE:${UniqueTCP_ROOT}/include>"
)

target_link_libraries(test_apps PRIVATE unique_tcp)

if(WIN32)
  target_link_libraries(test_apps PRIVATE Ws2_32)
endif()
