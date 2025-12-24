#pragma once

#include "multivibrator.grpc.pb.h"

#include <memory>
#include <string>

#include <grpcpp/grpcpp.h>

namespace mv::element {

class Service final : public MultiVibrator::Service {
public:
    explicit Service(std::string msg);

    grpc::Status exchange(grpc::ServerContext* context, const Msg* request, Msg* reply) override;

private:
    std::string msg;
};

class Client {
public:
    Client(std::shared_ptr<grpc::Channel> channel);

    std::string exchange(const std::string& msg);

private:
    std::unique_ptr<MultiVibrator::Stub> stub;
};

}    // namespace mv::element
