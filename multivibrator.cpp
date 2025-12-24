#include "multivibrator.hpp"

#include "multivibrator.grpc.pb.h"

#include <stdexcept>

#include <grpcpp/grpcpp.h>

namespace mv::element {

Service::Service() {}

grpc::Status Service::initiate(grpc::ServerContext* context,
                               const Msg* request,
                               google::protobuf::Empty* reply) {
    std::unique_lock lock(this->mutex);
    this->msg = request->data();
    lock.unlock();
    this->cond.notify_all();

    return grpc::Status::OK;
}

std::string Service::wait() {
    std::unique_lock lock(this->mutex);
    this->cond.wait(lock, [this]() { return !this->msg->empty(); });
    return this->msg.value();
}

Client::Client(std::shared_ptr<grpc::Channel> channel) : stub(MultiVibrator::NewStub(channel)) {}

void Client::initiate(const std::string& msg) {
    Msg request;
    request.set_data(msg);

    google::protobuf::Empty reply;
    grpc::ClientContext context;
    context.set_deadline(std::chrono::system_clock::now() + std::chrono::seconds(5));

    grpc::Status status = stub->initiate(&context, request, &reply);

    if (!status.ok()) {
        throw std::runtime_error("RPC error");
    }
}
}    // namespace mv::element
