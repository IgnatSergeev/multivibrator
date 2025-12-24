#pragma once

#include "multivibrator.grpc.pb.h"

#include <condition_variable>
#include <memory>
#include <optional>
#include <string>

#include <grpcpp/grpcpp.h>

namespace mv::element {

class Service final : public MultiVibrator::Service {
public:
    explicit Service();

    grpc::Status initiate(grpc::ServerContext* context,
                          const Msg* request,
                          google::protobuf::Empty* reply) override;

    std::string wait();

private:
    std::optional<std::string> msg;

    std::mutex mutex;
    std::condition_variable cond;
};

class Client {
public:
    Client(std::shared_ptr<grpc::Channel> channel);

    void initiate(const std::string& msg);

private:
    std::unique_ptr<MultiVibrator::Stub> stub;
};

}    // namespace mv::element
