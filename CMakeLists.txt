cmake_minimum_required(VERSION 3.10)
project(rkllm_llm)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set (TARGET_LIB_ARCH aarch64)

set(SOURCE_FILES ${CMAKE_CURRENT_SOURCE_DIR}/src)
add_executable(rkllm_llm ${SOURCE_FILES}/main.cpp
                         ${SOURCE_FILES}/RKLLMEngine.cpp
                         ${SOURCE_FILES}/InferTaskManager.cpp)

set(RKLLM_API_PATH "${CMAKE_CURRENT_SOURCE_DIR}/3dp/rkllm_api")
include_directories(${RKLLM_API_PATH}/include
                    ${CMAKE_CURRENT_SOURCE_DIR}/src)

set(RKLLM_RT_LIB ${RKLLM_API_PATH}/lib/librkllmrt.so)
target_link_libraries(rkllm_llm ${RKLLM_RT_LIB})

