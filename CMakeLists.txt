cmake_minimum_required(VERSION 3.16)
project(multivibrator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
#find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)

add_library(mv-protobuf multivibrator.proto)
target_link_libraries(mv-protobuf PUBLIC gRPC::grpc++)

protobuf_generate(TARGET mv-protobuf)
protobuf_generate(
    TARGET mv-protobuf
    LANGUAGE grpc
    PLUGIN protoc-gen-grpc=$<TARGET_FILE:gRPC::grpc_cpp_plugin>
    GENERATE_EXTENSIONS .grpc.pb.h .grpc.pb.cc
)

add_executable(${PROJECT_NAME} main.cpp multivibrator.cpp)
target_link_libraries(${PROJECT_NAME} mv-protobuf)
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR})
