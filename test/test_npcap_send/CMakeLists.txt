file(GLOB NPCAP_TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.c")

add_executable(test_npcap_send ${NPCAP_TEST_SOURCES})

target_include_directories(test_npcap_send PUBLIC
  "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
  "$<BUILD_INTERFACE:${UniqueTCP_ROOT}/include>"
  "$<BUILD_INTERFACE:${NPCAP_ROOT}/include>"
)

target_link_libraries(test_npcap_send PRIVATE unique_tcp)

if(WIN32)
  target_link_libraries(test_npcap_send PRIVATE Ws2_32)
endif()
