find_package(Boost 1.74 REQUIRED)
file(GLOB_RECURSE FULLCHIP_SOURCES CONFIGURE_DEPENDS core/*.cc core/*.cpp)
file(GLOB_RECURSE FULLCHIP_HEADERS CONFIGURE_DEPENDS core/*.hh core/*.hpp core/*.h)
set(FULLCHIP_INCLUDE_DIRS "${CMAKE_CURRENT_SOURCE_DIR}/support")
foreach(header IN LISTS FULLCHIP_HEADERS)
  get_filename_component(directory "${header}" DIRECTORY)
  list(APPEND FULLCHIP_INCLUDE_DIRS "${directory}")
endforeach()
list(REMOVE_DUPLICATES FULLCHIP_INCLUDE_DIRS)
add_library(fullchip_core STATIC ${FULLCHIP_SOURCES}
  generated/itf_lex.cpp generated/itf_parser.cpp)
target_include_directories(fullchip_core PUBLIC ${FULLCHIP_INCLUDE_DIRS}
  "${CMAKE_CURRENT_SOURCE_DIR}/third_party"
  "${PROJECT_SOURCE_DIR}/parasitic_extraction/include"
  "${PROJECT_SOURCE_DIR}/library_generation/third_party"
  "${CMAKE_CURRENT_SOURCE_DIR}/generated")
target_link_libraries(fullchip_core PUBLIC OpenMP::OpenMP_CXX Threads::Threads Boost::headers)
target_compile_definitions(fullchip_core PUBLIC BOOST_ALLOW_DEPRECATED_HEADERS BOOST_BIND_GLOBAL_PLACEHOLDERS)
add_executable(ircx_extract main.cpp LayoutReader.cpp)
target_link_libraries(ircx_extract PRIVATE fullchip_core)
set_target_properties(ircx_extract PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
add_test(NAME standalone_extraction COMMAND "${Python3_EXECUTABLE}" -B
  "${PROJECT_SOURCE_DIR}/tests/fullchip_check.py" $<TARGET_FILE:ircx_extract>)
