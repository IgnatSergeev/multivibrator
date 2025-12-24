#include "multivibrator.hpp"

#include "multivibrator.grpc.pb.h"

#include <stdexcept>

#include <grpcpp/grpcpp.h>

namespace mv::element {

Service::Service(std::string msg) : msg(std::move(msg)) {}

grpc::Status Service::exchange(grpc::ServerContext* context, const Msg* request, Msg* reply) {
    reply->set_data(this->msg);
    return grpc::Status::OK;
}

Client::Client(std::shared_ptr<grpc::Channel> channel) : stub(MultiVibrator::NewStub(channel)) {}

std::string Client::exchange(const std::string& msg) {
    Msg request;
    request.set_data(msg);

    Msg reply;
    grpc::ClientContext context;
    context.set_deadline(std::chrono::system_clock::now() + std::chrono::seconds(5));

    grpc::Status status = stub->exchange(&context, request, &reply);

    if (status.ok()) {
        return reply.data();
    }

    throw std::runtime_error("RPC error");
}

}    // namespace mv::element
