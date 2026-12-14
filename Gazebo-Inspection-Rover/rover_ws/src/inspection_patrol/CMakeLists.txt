cmake_minimum_required(VERSION 3.16)
project(inspection_patrol LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(MSVC)
  add_compile_options(/bigobj /EHsc)
  add_compile_definitions(_USE_MATH_DEFINES NOMINMAX)
endif()

# Gazebo Jetty (gz-sim 10): package names carry no major version.
find_package(gz-sim REQUIRED)
find_package(gz-plugin REQUIRED COMPONENTS register)
find_package(gz-transport REQUIRED)
find_package(gz-msgs REQUIRED)

message(STATUS "gz-sim version: ${gz-sim_VERSION}")

add_library(InspectionPatrol SHARED src/InspectionPatrol.cc)
target_link_libraries(InspectionPatrol PRIVATE
  gz-sim::gz-sim
  gz-plugin::register
  gz-transport::gz-transport
  gz-msgs::gz-msgs)

install(TARGETS InspectionPatrol
  RUNTIME DESTINATION lib
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib)
