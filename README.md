# Open Addressing Hashing

A modern C++20 header-only library for open addressing hash tables and hashing utilities.

## Overview

This repository implements open addressing hash tables and supporting hashing strategies for experimentation and integration in C++ applications.

Supported table implementations:
- `OpenAddressingTable`
- `RobinHoodTable`
- `CuckooTable`
- `HopscotchTable`
- `ElasticTable`

Supported strategies:
- Probing: `LinearProbing`, `QuadraticProbing`, `DoubleProbing`
- Hash families: `XXH3HashFunction`, `TabulationHashFunction`
- Resize strategies: `NoResize`, `DoubleAtHalfAt`, `DoubleAtHalfAtPrime`
- Rehash policy: `LinearScanRehashStrategy`

## Requirements

- C++20-compatible compiler
- CMake 3.21 or newer
- Git
- Build tools for your platform (e.g. `make`, `ninja`)
- Network access for standalone dependency fetching

## Build

From the project root:

```bash
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

Run tests:

```bash
cd build
ctest --output-on-failure
```

## Usage

Add the library to your CMake project and link against the `oah::tables` target.

```cmake
add_subdirectory(open-addressing-hashing)

target_link_libraries(myapp PRIVATE oah::tables)
```

## Example

```cpp
#include "oah/oah.hpp"

using namespace oah;

using HashFamily = TabulationHashFamily<int>;

using Probe = LinearProbing;
using ResizeStrategy = DoubleAtHalfAt<120,20,80>;
static constexpr bool AssumeUniqueKeys      = true;
static constexpr bool Analyzable            = false;
static constexpr bool StoreHashFunctions    = false;


using HashTable = OpenAddressingTable<int, void, Probe, ResizeStrategy, AssumeUniqueKeys, Analyzable, StoreHashFunctions>;

int main(int argc, char** argv)
{
    size_t capacity = 1024;
    HashFamily family{};

    HashTable table = HashTable(capacity, family);

    for(size_t key = 0 ; key < 100; key++)
    {
        table.insert(key);
    }

    if(table.contains(42))
    {
        //Do stuff...
    }

    return 0;
}
```

## Project layout

- `include/oah` - public library headers
- `test` - unit and fuzzy tests plus example utilities
- `build` - generated build output
- `CMakeLists.txt` - top-level build configuration

## Tests

The repository includes unit and fuzzy tests for table operations such as insert, contains, find, remove, copy/move, and swap.

Run all tests from the build directory:

```bash
ctest --output-on-failure
```

Run selected tests by regex:

```bash
ctest -R contains
```

## Dependency management

When built as a standalone project, CMake fetches the following dependencies automatically:
- `boost-config`
- `boost-multiprecision`
- `xxHash`

When integrated as a subproject, the `oah::tables` target can reuse dependencies provided by the parent project.

## Project Notice & Licensing

This document provides important information regarding the licensing and
third-party dependencies of this library.

### Primary License

The original source code and design patterns found in this repository are
licensed under the MIT License.
Copyright © 2026 Paul Simon
See the LICENSE file in the root directory for the full license text.

### Third-Party Dependencies

This project is designed for the research and prototyping of open addressing
hash table strategies. To support this, it utilizes the following high-performance
third-party libraries:
Boost C++ Libraries
License: Boost Software License 1.0
Usage: Provides foundational utilities and testing frameworks.
xxHash
License: BSD 2-Clause License
Usage: Used for extremely fast non-cryptographic hashing.

### Automated Dependency Management

This project uses CMake's FetchContent module to manage dependencies.
Please note:
- The third-party source code is not hosted in this repository.
- Dependencies are downloaded directly from their official upstream repositories during the CMake configuration step.
- The respective licenses for these libraries are downloaded alongside their source code and can be found within the `_deps` folder of your build directory.
