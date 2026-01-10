add_executable(prime ListPrimes.cpp PrimeUtil.cpp)

target_include_directories(prime PRIVATE
                ${CMAKE_SOURCE_DIR}/include
                )
