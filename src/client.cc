#include <iostream>
#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>
#include "helloworld.grpc.pb.h"

using grpc::Channel;
using grpc::ClientContext;
using grpc::Status;

using helloworld::Greeter;
using helloworld::HelloReply;
using helloworld::HelloRequest;

int main(int argc, char** argv) {
  std::string target = "localhost:50051";
  if (argc > 1) target = argv[1]; // optionally pass host:port

  auto channel = grpc::CreateChannel(target, grpc::InsecureChannelCredentials());
  std::unique_ptr<Greeter::Stub> stub = Greeter::NewStub(channel);

  HelloRequest req;
  req.set_name("Raspberry Pi 5");

  HelloReply reply;
  ClientContext ctx;
  Status status = stub->SayHello(&ctx, req, &reply);

  if (!status.ok()) {
    std::cerr << "RPC failed: (" << status.error_code() << ") "
              << status.error_message() << "\n";
    return 1;
  }

  std::cout << "Server replied: " << reply.message() << "\n";
  return 0;
}