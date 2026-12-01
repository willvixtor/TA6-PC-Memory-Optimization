cmake_minimum_required(VERSION 3.20)
project(GTA6_PC_Memory_Optimization_v3 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(memory_policy src/MemoryPolicy.cpp src/StreamingPolicy.cpp)
target_include_directories(memory_policy PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(policy_tests tests/PolicyTests.cpp)
target_link_libraries(policy_tests PRIVATE memory_policy)

enable_testing()
add_test(NAME policy_tests COMMAND policy_tests)

if(WIN32)
  add_library(dx12_integration src/DxgiBudgetMonitor.cpp src/D3D12Integration.cpp)
  target_include_directories(dx12_integration PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
  target_link_libraries(dx12_integration PRIVATE dxgi dxguid d3d12)
endif()
