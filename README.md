# multivibrator

Симулирует работу мультивибратора с использованием gRPC

## Установка зависимостей

### nix

`nix-shell`

### apt

`sudo apt install -y clang cmake ninja-build libgrpc++-dev protobuf-compiler-grpc`

## Сборка

`CXX=clang++ cmake -B build -G Ninja && cmake --build build`
(кланг важен)

## Запуск

`./build/multivibrator`
