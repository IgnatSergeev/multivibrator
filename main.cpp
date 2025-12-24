#include "multivibrator.hpp"

#include <thread>

enum State {
    READY,
    SLEEP,
};

void runElement(State startState, std::string elementMsg, int elementPort, int nextElementPort) {
    std::string address = "127.0.0.1:" + std::to_string(elementPort);
    mv::element::Service service;
    grpc::ServerBuilder builder;
    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);
    std::unique_ptr<grpc::Server> server = builder.BuildAndStart();
    std::cout << "thread[" << std::this_thread::get_id() << "]: server listening on " << address
              << std::endl;

    // Ждём, чтобы все сервера успели стартовать
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    std::string nextElementAddress = "127.0.0.1:" + std::to_string(nextElementPort);
    mv::element::Client client(
            grpc::CreateChannel(nextElementAddress, grpc::InsecureChannelCredentials()));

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
    const int PORT1 = 50051;
    const int PORT2 = 50052;

    std::cout << "Starting ping-pong multivibrator with 2 threads..." << std::endl;

    std::thread t1(runElement, State::READY, "ping", PORT1, PORT2);
    std::thread t2(runElement, State::SLEEP, "pong", PORT2, PORT1);

    t1.join();
    t2.join();

    return 0;
}
