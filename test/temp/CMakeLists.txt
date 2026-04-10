add_executable(prime ListPrimes.cpp)
target_link_libraries(prime PRIVATE oah::tables oah::test)

add_executable(halfingSequence HalfingSequence.cpp)
target_link_libraries(halfingSequence PRIVATE oah::tables oah::test)

add_executable(printHashFunction PrintHashFunction.cpp)
target_link_libraries(printHashFunction PRIVATE oah::tables oah::test)

