#
# (C) Copyright Parasoft Corporation 1998 - 2024.  All rights reserved.
# The use of this source code is governed by the general Parasoft License Agreement.
# Redistribution strictly prohibited.
#

cmake_minimum_required(VERSION 3.5)

project(cpptest LANGUAGES C)

set(CPPTEST_THREADS
    "auto"
    CACHE STRING
          "Enable runtime library support for multithreaded applications")
set_property(
  CACHE CPPTEST_THREADS
  PROPERTY STRINGS
           auto
           CPPTEST_NO_THREADS
           CPPTEST_UNIX_THREADS
           CPPTEST_WINDOWS_THREADS
           CPPTEST_VXWORKS_THREADS
           CPPTEST_CUSTOM_THREADS)

if(${CPPTEST_THREADS} STREQUAL auto)
  find_package(Threads)

  if(${CMAKE_USE_PTHREADS_INIT})
    set(THREADS_FLAG CPPTEST_UNIX_THREADS)
  elseif(${CMAKE_USE_WIN32_THREADS_INIT})
    set(THREADS_FLAG CPPTEST_WINDOWS_THREADS)
  endif()
elseif(${CPPTEST_THREADS} STREQUAL CPPTEST_NO_THREADS)
  set(THREADS_FLAG ${CPPTEST_THREADS})
elseif(${CPPTEST_THREADS} STREQUAL CPPTEST_UNIX_THREADS)
  set(THREADS_FLAG ${CPPTEST_THREADS})
elseif(${CPPTEST_THREADS} STREQUAL CPPTEST_WINDOWS_THREADS)
  set(THREADS_FLAG ${CPPTEST_THREADS})
elseif(${CPPTEST_THREADS} STREQUAL CPPTEST_VXWORKS_THREADS)
  set(THREADS_FLAG ${CPPTEST_THREADS})
else()
  message(FATAL_ERROR "Illegal Threads value: ${CPPTEST_THREADS}")
endif()

set(CPPTEST_INTERNAL_BUFFER
    "0"
    CACHE STRING "Enable internal communication channel buffering")
set(CPPTEST_INTERNAL_BUFFER_SIZE
    "512U"
    CACHE STRING "Set size of communication buffer")

set(CPPTEST_MULTI_PROCESSES_LOG
    "0"
    CACHE STRING "Put test executable PID in log file")
set(CPPTEST_FLUSH_DATA_IMMEDIATELY
    "0"
    CACHE STRING "Flush data after each write to communication channel")

set(CPPTEST_COMMUNICATION
    "CPPTEST_FILE_COMMUNICATION"
    CACHE
      STRING
      "Enable runtime library supports data collection through various communication channels"
)
set_property(
  CACHE CPPTEST_COMMUNICATION
  PROPERTY STRINGS
           CPPTEST_NULL_COMMUNICATION
           CPPTEST_FILE_COMMUNICATION
           CPPTEST_SPLIT_FILE_COMMUNICATION
           CPPTEST_UNIX_SOCKET_COMMUNICATION
           CPPTEST_UNIX_SOCKET_UDP_COMMUNICATION
           CPPTEST_WIN_SOCKET_COMMUNICATION
           CPPTEST_RS232_UNIX_COMMUNICATION
           CPPTEST_RS232_WIN_COMMUNICATION
           CPPTEST_RS232_STM32F103ZE_COMMUNICATION
           CPPTEST_NXT_COMMUNICATION
           CPPTEST_HEW_SIMIO_COMMUNICATION
           CPPTEST_LAUTERBACH_FDX_COMMUNICATION
           CPPTEST_ITM_COMMUNICATION
           CPPTEST_CUSTOM_COMMUNICATION)

set(CPPTEST_LOG_FILE_NAME
    "cpptest_results.clog"
    CACHE STRING "Name of the results file")
set(CPPTEST_LOG_FILE_APPEND
    "1"
    CACHE
      STRING
      "Creates new results file or appends to existing. Default value is 1 -> append, alternative 0 -> create"
)
set(CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE
    "2000000000"
    CACHE
      STRING
      "When CPPTEST_SPLIT_FILE_COMMUNICATION is used, specifies the maximum size of one file in the series; default 2000000000 bytes (2 GB)."
)

set(CPPTEST_LOG_SOCKET_HOST
    "localhost"
    CACHE STRING "Specifies host IP address string")
set(CPPTEST_LOG_SOCKET_PORT
    "2345"
    CACHE STRING "Specifies the port number")
set(CPPTEST_GETHOSTBYNAME_ENABLED
    "1"
    CACHE
      STRING
      "If set to 1, the host can be specified by domain name (requires gethostbyname function to be present"
)

set(CPPTEST_RS232_DEVICE_NAME
    "COM1"
    CACHE STRING "System device name")
set(CPPTEST_RS232_BYTE_SIZE
    "8"
    CACHE STRING "Byte size")
if(WIN32)
  set(CPPTEST_RS232_BAUD_RATE
      "19200"
      CACHE STRING "Transmission baud rate")
  set(CPPTEST_RS232_PARITY
      "NOPARITY"
      CACHE STRING "Parity control")
  set(CPPTEST_RS232_STOP_BIT
      "ONESTOPBIT"
      CACHE STRING "Stop bit usage")
else()
  set(CPPTEST_RS232_BAUD_RATE
      "B19200"
      CACHE STRING "Transmission baud rate")
  set(CPPTEST_RS232_PARITY
      "0"
      CACHE STRING "Parity control")
  set(CPPTEST_RS232_STOP_BIT
      "0"
      CACHE STRING "Stop bit usage")
endif()
set(CPPTEST_RS232_TIMEOUT
    "3600000"
    CACHE STRING "Transmission timeout value")

set(CPPTEST_AUTO_INITIALIZATION
    "1"
    CACHE STRING "")

set(CPPTEST_FLAGS ${THREADS_FLAG})

message("++ Threads: ${THREADS_FLAG}")
message("++ Communication: ${CPPTEST_COMMUNICATION}")

if(${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_FILE_COMMUNICATION"
   OR ${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_SPLIT_FILE_COMMUNICATION")

  set(CPPTEST_FLAGS
      ${CPPTEST_FLAGS} ${CPPTEST_COMMUNICATION}
      CPPTEST_LOG_FILE_NAME="${CPPTEST_LOG_FILE_NAME}"
      CPPTEST_LOG_FILE_APPEND=${CPPTEST_LOG_FILE_APPEND})
  message("++ Communication file: ${CPPTEST_LOG_FILE_NAME}")
  message("++ Communication file append: ${CPPTEST_LOG_FILE_APPEND}")
  if(${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_SPLIT_FILE_COMMUNICATION")
    set(CPPTEST_FLAGS ${CPPTEST_FLAGS}
                      ${CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE})
    message("++ Communication max file size: "
            "${CPPTEST_MAX_ALLOWED_NUMBER_OF_BYTES_PER_FILE}")
  endif()

elseif(
  ${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_UNIX_SOCKET_COMMUNICATION"
  OR ${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_UNIX_SOCKET_UDP_COMMUNICATION"
  OR ${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_WIN_SOCKET_COMMUNICATION")

  set(CPPTEST_FLAGS
      ${CPPTEST_FLAGS}
      ${CPPTEST_COMMUNICATION}
      CPPTEST_LOG_SOCKET_PORT=${CPPTEST_LOG_SOCKET_PORT}
      CPPTEST_LOG_SOCKET_HOST="${CPPTEST_LOG_SOCKET_HOST}"
      CPPTEST_GETHOSTBYNAME_ENABLED=${CPPTEST_GETHOSTBYNAME_ENABLED})
  message("++ Communication socket host: ${CPPTEST_LOG_SOCKET_HOST}")
  message("++ Communication socket port: ${CPPTEST_LOG_SOCKET_PORT}")
  message(
    "++ Communication gethostbyname enabled: ${CPPTEST_GETHOSTBYNAME_ENABLED}")

elseif(${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_RS232_UNIX_COMMUNICATION"
       OR ${CPPTEST_COMMUNICATION} STREQUAL "CPPTEST_RS232_WIN_COMMUNICATION")

  set(CPPTEST_FLAGS
      ${CPPTEST_FLAGS}
      ${CPPTEST_COMMUNICATION}
      CPPTEST_RS232_DEVICE_NAME="${CPPTEST_RS232_DEVICE_NAME}"
      CPPTEST_RS232_BAUD_RATE=${CPPTEST_RS232_BAUD_RATE}
      CPPTEST_RS232_BYTE_SIZE=${CPPTEST_RS232_BYTE_SIZE}
      CPPTEST_RS232_PARITY=${CPPTEST_RS232_PARITY}
      CPPTEST_RS232_STOP_BIT=${CPPTEST_RS232_STOP_BIT}
      CPPTEST_RS232_TIMEOUT=${CPPTEST_RS232_TIMEOUT})
  message("++ Communication RS232 device name: ${CPPTEST_RS232_DEVICE_NAME}")
  message("++ Communication RS232 baud rate: ${CPPTEST_RS232_BAUD_RATE}")
  message("++ Communication RS232 byte size: ${CPPTEST_RS232_BYTE_SIZE}")
  message("++ Communication RS232 parity: ${CPPTEST_RS232_PARITY}")
  message("++ Communication RS232 stop bit: ${CPPTEST_RS232_STOP_BIT}")
  message("++ Communication RS232 timout: ${CPPTEST_RS232_TIMEOUT}")

else()
  set(CPPTEST_FLAGS ${CPPTEST_FLAGS} ${CPPTEST_COMMUNICATION})
endif()

message("++ Communication flush immediately: ${CPPTEST_FLUSH_DATA_IMMEDIATELY}")
message("++ Communication use buffering: ${CPPTEST_INTERNAL_BUFFER}")
message("++ Communication buffer size: ${CPPTEST_INTERNAL_BUFFER_SIZE}")
message("++ Multi-process log: ${CPPTEST_MULTI_PROCESSES_LOG}")

function(add_cpptestruntime name type)

  add_library(${name} ${type} src/cpptest.c)

  target_include_directories(${name} PRIVATE include)

  target_compile_options(
    ${name}
    PRIVATE $<$<CXX_COMPILER_ID:GNU>:-Wno-error=implicit-function-declaration>)

  target_compile_definitions(
    ${name}
    PRIVATE ${CPPTEST_FLAGS}
            CPPTEST_INTERNAL_BUFFER=${CPPTEST_INTERNAL_BUFFER}
            CPPTEST_INTERNAL_BUFFER_SIZE=${CPPTEST_INTERNAL_BUFFER_SIZE}
            CPPTEST_MULTI_PROCESSES_LOG=${CPPTEST_MULTI_PROCESSES_LOG}
            CPPTEST_FLUSH_DATA_IMMEDIATELY=${CPPTEST_FLUSH_DATA_IMMEDIATELY})

endfunction()

add_cpptestruntime(cpptest_lib OBJECT)
target_compile_options(
  cpptest_lib PRIVATE $<$<C_COMPILER_ID:MSVC>:$<IF:$<CONFIG:Debug>,/MDd,/MD>>)
add_cpptestruntime(cpptest_shared SHARED)
add_cpptestruntime(cpptest_static STATIC)
set_target_properties(cpptest_shared PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

if(${CMAKE_VERSION} VERSION_GREATER "3.9.0")
  install(TARGETS cpptest_lib OBJECTS DESTINATION lib)
endif()

if(WIN32)
  install(
    TARGETS cpptest_shared
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin)
else()
  install(
    TARGETS cpptest_shared
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION lib)
endif()
install(TARGETS cpptest_static ARCHIVE DESTINATION lib)

if(${CMAKE_VERSION} VERSION_GREATER "3.10.0")
  export(TARGETS cpptest_lib cpptest_shared cpptest_static
         FILE ${CMAKE_BINARY_DIR}/ImportCpptestRuntime.cmake)
else()
  export(TARGETS cpptest_shared cpptest_static
         FILE ${CMAKE_BINARY_DIR}/ImportCpptestRuntime.cmake)
endif()