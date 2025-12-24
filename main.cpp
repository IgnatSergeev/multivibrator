#include "multivibrator.hpp"

#include <thread>

enum State {
    READY,
    SLEEP,
};

void runElement(State startState,
                std::string elementMsg,
                std::string elemAddr,
                std::string nextElemAddr) {
    mv::element::Service service;
    grpc::ServerBuilder builder;
    builder.AddListeningPort(elemAddr, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);
    std::unique_ptr<grpc::Server> server = builder.BuildAndStart();
    std::cout << "thread[" << std::this_thread::get_id() << "]: server listening on " << elemAddr
              << std::endl;

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    mv::element::Client client(
            grpc::CreateChannel(nextElemAddr, grpc::InsecureChannelCredentials()));

    State currentState = startState;
    while (true) {
        switch (currentState) {
            case State::READY: {
                std::cout << "thread[" << std::this_thread::get_id() << "]: sending '" << elementMsg
                          << "'" << std::endl;

                client.initiate(elementMsg);
                currentState = State::SLEEP;
                break;
            }
            case State::SLEEP: {
                std::string reply = service.wait();
                currentState = State::READY;
                std::cout << "thread[" << std::this_thread::get_id() << "]: received '" << reply
                          << "'" << std::endl;
                break;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    server->Shutdown();
}

int main() {
    const std::string addressA = "127.0.0.1:50051";
    const std::string addressB = "127.0.0.1:50052";

    const std::string msgA = "ping";
    const std::string msgB = "pong";

    const State stateA = State::READY;
    const State stateB = State::SLEEP;

    std::cout << "Starting ping-pong multivibrator with 2 threads..." << std::endl;

    std::thread threadA(runElement, stateA, msgA, addressA, addressB);
    std::thread threadB(runElement, stateB, msgB, addressB, addressA);

    threadA.join();
    threadB.join();

    return 0;
}
