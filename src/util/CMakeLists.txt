add_executable(prime ListPrimes.cpp)

target_include_directories(prime PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )

add_executable(halfingSequence HalfingSequence.cpp)

target_include_directories(halfingSequence PRIVATE
                ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
${boost_multiprecision_SOURCE_DIR}/include
                )
