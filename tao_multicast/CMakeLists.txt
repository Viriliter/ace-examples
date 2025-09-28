# CORBA Naming Example Project
project(tao_multicast_example)

add_subdirectory(idl)
add_subdirectory(client)
add_subdirectory(server)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/run_with_naming_service.sh
               ${CMAKE_CURRENT_BINARY_DIR}/run_with_naming_service.sh
               COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/run_without_naming_service.sh
               ${CMAKE_CURRENT_BINARY_DIR}/run_without_naming_service.sh
               COPYONLY)
