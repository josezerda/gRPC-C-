cmake_minimum_required(VERSION 3.16)
project(grpc_hello_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Protobuf REQUIRED)
find_package(gRPC REQUIRED)

# Where we put generated *.pb.cc files
set(GEN_DIR ${CMAKE_SOURCE_DIR}/generated)
include_directories(${GEN_DIR})

# Generated sources from protoc
set(GENERATED_SRCS
    ${GEN_DIR}/helloworld.pb.cc
    ${GEN_DIR}/helloworld.grpc.pb.cc
)
set(GENERATED_HDRS
    ${GEN_DIR}/helloworld.pb.h
    ${GEN_DIR}/helloworld.grpc.pb.h
)

add_library(helloworld_proto ${GENERATED_SRCS} ${GENERATED_HDRS})
target_link_libraries(helloworld_proto
    PUBLIC
      gRPC::grpc++         # gRPC C++
      protobuf::libprotobuf
)

add_executable(grpc_server src/server.cc)
target_link_libraries(grpc_server PRIVATE helloworld_proto)

add_executable(grpc_client src/client.cc)
target_link_libraries(grpc_client PRIVATE helloworld_proto)
