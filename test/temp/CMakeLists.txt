add_executable(listPrime ListPrimes.cpp)
target_link_libraries(listPrime PRIVATE oah::tables oah::test)

add_executable(nextPrime NextPrime.cpp)
target_link_libraries(nextPrime PRIVATE oah::tables oah::test)

add_executable(halfingSequence HalfingSequence.cpp)
target_link_libraries(halfingSequence PRIVATE oah::tables oah::test)

add_executable(printHashFunction PrintHashFunction.cpp)
target_link_libraries(printHashFunction PRIVATE oah::tables oah::test)

add_executable(shallowMemoryFootprint ShallowMemoryFootprint.cpp)
target_link_libraries(shallowMemoryFootprint PRIVATE oah::tables oah::test)