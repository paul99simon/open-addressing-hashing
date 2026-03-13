add_executable(prime ListPrimes.cpp)

target_include_directories(prime PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )
