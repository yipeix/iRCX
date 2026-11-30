add_library(field_backend STATIC solver_interface/external_backend.cpp)
target_include_directories(field_backend PUBLIC solver_interface)
target_compile_options(field_backend PRIVATE -Wall -Wextra -Wpedantic)

file(GLOB PARSER_SOURCES CONFIGURE_DEPENDS
  src/parser/itf/*.cpp src/parser/itf_builder/*.cpp src/parser/itf_data/*.cpp)
add_library(process_parser STATIC ${PARSER_SOURCES}
  src/data/ProcessStack.cpp generated/itf_lex.cpp generated/itf_parser.cpp)
target_include_directories(process_parser PUBLIC
  src src/parser/itf src/parser/itf_builder src/parser/itf_data
  solver_interface third_party generated)

add_executable(process_dump src/process_dump.cpp)
target_link_libraries(process_dump PRIVATE process_parser)
add_executable(base_characterize src/generate_multi_cache_rank3.cpp)
add_executable(paired_characterize src/finite_solver.cpp)
add_executable(fallback_characterize fallback/generate_process_patterns.cpp)
add_executable(same_section_2d src/same_section_2d.cpp)
foreach(name base_characterize paired_characterize fallback_characterize same_section_2d)
  target_link_libraries(${name} PRIVATE process_parser field_backend OpenMP::OpenMP_CXX)
endforeach()
