cmake_minimum_required(VERSION 3.12)

project(ACE_Examples
    VERSION 1.0.0
    DESCRIPTION "ACE (ADAPTIVE Communication Environment) Examples"
    LANGUAGES CXX
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(ACE_ROOT $ENV{ACE_ROOT})
set(TAO_ROOT $ENV{TAO_ROOT})

# Find ACE library
find_path(ACE_INCLUDE_DIR ace/ACE.h
    HINTS /usr/include /usr/local/include ${ACE_ROOT}
    PATH_SUFFIXES ace
)

find_library(ACE_LIBRARY
    NAMES ACE ace
    HINTS /usr/lib /usr/local/lib ${ACE_ROOT}/lib
)

if(ACE_INCLUDE_DIR AND ACE_LIBRARY)
    add_library(ACE::ACE UNKNOWN IMPORTED)
    set_target_properties(ACE::ACE PROPERTIES
        IMPORTED_LOCATION "${ACE_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${ACE_INCLUDE_DIR}"
    )
    message(STATUS "Found ACE: ${ACE_LIBRARY}")
    message(STATUS "ACE include directory: ${ACE_INCLUDE_DIR}")
else()
    set(ACE_FOUND FALSE)
    message(FATAL_ERROR "ACE library not found. Please install ACE or set ACE_ROOT environment variable.")
endif()

# Find TAO library
find_library(TAO_LIBRARY
    NAMES TAO tao
    HINTS /usr/lib /usr/local/lib ${ACE_ROOT}/lib ${TAO_ROOT}/lib
)

find_library(TAO_PORTABLESERVER_LIBRARY
    NAMES TAO_PortableServer tao_PortableServer
    HINTS /usr/lib /usr/local/lib ${ACE_ROOT}/lib ${TAO_ROOT}/lib
)

if(TAO_LIBRARY)
    add_library(ACE::TAO UNKNOWN IMPORTED)
    set_target_properties(ACE::TAO PROPERTIES
        IMPORTED_LOCATION "${TAO_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${ACE_INCLUDE_DIR}"
    )
    message(STATUS "Found TAO: ${TAO_LIBRARY}")
endif()

if(TAO_PORTABLESERVER_LIBRARY)
    add_library(ACE::TAO_PortableServer UNKNOWN IMPORTED)
    set_target_properties(ACE::TAO_PortableServer PROPERTIES
        IMPORTED_LOCATION "${TAO_PORTABLESERVER_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${ACE_INCLUDE_DIR}"
    )
    message(STATUS "Found TAO PortableServer: ${TAO_PORTABLESERVER_LIBRARY}")
endif()

# Add subdirectories for each example
add_subdirectory(hello_reactor)
add_subdirectory(basic_tcp_server_client)
add_subdirectory(basic_multicast)
add_subdirectory(basic_corba_call)

# Optional: Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")