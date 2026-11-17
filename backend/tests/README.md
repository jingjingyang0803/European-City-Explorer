# Unit Tests

Unit tests for the backend core library (`backend_lib`) are written using **Catch2 v3** and orchestrated via CMake/CTest.

## Prerequisites

* CMake 3.20+
* C++17 compliant compiler (`g++` or `clang++`)
* `libcurl` development headers (`libcurl4-openssl-dev`)

## Building and Running Tests

Run all commands from the **backend root directory** (`backend/`):

### 1. Configure & Build
```bash
cmake -B build -S .
cmake --build build -j$(nproc)
```
### 2. Run Tests (Option A: Direct Execution)
```bash
./build/bin/unit_tests
```
### 2. Run Tests (Option B: Via CTest)
```bash
ctest --test-dir build --output-on-failure
```