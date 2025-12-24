# multivibrator

Симулирует работу мультивибратора с использованием gRPC

## Установка зависимостей

### nix

`nix-shell`

### apt

`sudo apt install -y clang cmake ninja-build libgrpc++-dev protobuf-compiler-grpc`

## Сборка

`cmake -B build && cmake --build build`

## Запуск

`./build/multivibrator`
