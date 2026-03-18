add_executable(linearHashingAvgProbeComplexity LinearHashingAvgProbeComplexity.cpp)
add_executable(doubleHashingAvgProbeComplexity DoubleHashingAvgProbeComplexity.cpp)
add_executable(quadraticHashingAvgProbeComplexity QuadraticHashingAvgProbeComplexity.cpp)
add_executable(uniformHashingAvgProbeComplexity UniformHashingAvgProbeComplexity.cpp)
add_executable(robinHoodAvgProbeComplexity RobinHoodAvgProbeComplexity.cpp)
add_executable(elasticHashingAvgProbeComplexity ElasticHashingAvgProbeComplexity.cpp)

target_compile_definitions(linearHashingAvgProbeComplexity PRIVATE BOOST_MP_STANDALONE)
target_compile_definitions(doubleHashingAvgProbeComplexity PRIVATE BOOST_MP_STANDALONE)
target_compile_definitions(quadraticHashingAvgProbeComplexity PRIVATE BOOST_MP_STANDALONE)
target_compile_definitions(uniformHashingAvgProbeComplexity PRIVATE BOOST_MP_STANDALONE)
target_compile_definitions(robinHoodAvgProbeComplexity PRIVATE BOOST_MP_STANDALONE)
target_compile_definitions(elasticHashingAvgProbeComplexity PRIVATE BOOST_MP_STANDALONE)

target_include_directories(linearHashingAvgProbeComplexity  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_include_directories(doubleHashingAvgProbeComplexity  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_include_directories(quadraticHashingAvgProbeComplexity  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_include_directories(uniformHashingAvgProbeComplexity  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_include_directories(robinHoodAvgProbeComplexity  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include
)

target_include_directories(elasticHashingAvgProbeComplexity  PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${boost_config_SOURCE_DIR}/include
    ${boost_multiprecision_SOURCE_DIR}/include  
)

target_link_libraries(linearHashingAvgProbeComplexity 
    PRIVATE
        absl::hash
)

target_link_libraries(doubleHashingAvgProbeComplexity 
    PRIVATE
        absl::hash
)


target_link_libraries(quadraticHashingAvgProbeComplexity 
    PRIVATE
        absl::hash
)

target_link_libraries(uniformHashingAvgProbeComplexity 
    PRIVATE
        absl::hash
)

target_link_libraries(robinHoodAvgProbeComplexity 
    PRIVATE
        absl::hash
)

target_link_libraries(elasticHashingAvgProbeComplexity 
    PRIVATE
        absl::hash
)

add_custom_target(run_avg_probe_complexity
    COMMAND echo "Type\;Seed\;Capacity\;LoadFactor\;AverageProbeComplexity"
    COMMAND robinHoodAvgProbeComplexity         -n 1009      -l 0.6
    COMMAND robinHoodAvgProbeComplexity         -n 1009      -l 0.7
    COMMAND robinHoodAvgProbeComplexity         -n 1009      -l 0.8
    COMMAND robinHoodAvgProbeComplexity         -n 1009      -l 0.9
    COMMAND robinHoodAvgProbeComplexity         -n 1000003   -l 0.6
    COMMAND robinHoodAvgProbeComplexity         -n 1000003   -l 0.7
    COMMAND robinHoodAvgProbeComplexity         -n 1000003   -l 0.8
    COMMAND robinHoodAvgProbeComplexity         -n 1000003   -l 0.9
    COMMAND linearHashingAvgProbeComplexity     -n 1009      -l 0.6
    COMMAND linearHashingAvgProbeComplexity     -n 1009      -l 0.7
    COMMAND linearHashingAvgProbeComplexity     -n 1009      -l 0.8
    COMMAND linearHashingAvgProbeComplexity     -n 1009      -l 0.9
    COMMAND linearHashingAvgProbeComplexity     -n 1000003   -l 0.6
    COMMAND linearHashingAvgProbeComplexity     -n 1000003   -l 0.7
    COMMAND linearHashingAvgProbeComplexity     -n 1000003   -l 0.8
    COMMAND linearHashingAvgProbeComplexity     -n 1000003   -l 0.9
    COMMAND doubleHashingAvgProbeComplexity     -n 1009      -l 0.6
    COMMAND doubleHashingAvgProbeComplexity     -n 1009      -l 0.7
    COMMAND doubleHashingAvgProbeComplexity     -n 1009      -l 0.8
    COMMAND doubleHashingAvgProbeComplexity     -n 1009      -l 0.9
    COMMAND doubleHashingAvgProbeComplexity     -n 1000003   -l 0.6
    COMMAND doubleHashingAvgProbeComplexity     -n 1000003   -l 0.7
    COMMAND doubleHashingAvgProbeComplexity     -n 1000003   -l 0.8
    COMMAND doubleHashingAvgProbeComplexity     -n 1000003   -l 0.9
    COMMAND quadraticHashingAvgProbeComplexity  -n 1009      -l 0.6
    COMMAND quadraticHashingAvgProbeComplexity  -n 1009      -l 0.7
    COMMAND quadraticHashingAvgProbeComplexity  -n 1009      -l 0.8
    COMMAND quadraticHashingAvgProbeComplexity  -n 1009      -l 0.9
    COMMAND quadraticHashingAvgProbeComplexity  -n 1000003   -l 0.6
    COMMAND quadraticHashingAvgProbeComplexity  -n 1000003   -l 0.7
    COMMAND quadraticHashingAvgProbeComplexity  -n 1000003   -l 0.8
    COMMAND quadraticHashingAvgProbeComplexity  -n 1000003   -l 0.9
    COMMAND uniformHashingAvgProbeComplexity    -n 1009      -l 0.6 
    COMMAND uniformHashingAvgProbeComplexity    -n 1009      -l 0.7
    COMMAND uniformHashingAvgProbeComplexity    -n 1009      -l 0.8
    COMMAND uniformHashingAvgProbeComplexity    -n 1009      -l 0.9
    COMMAND uniformHashingAvgProbeComplexity    -n 1000003   -l 0.6
    COMMAND uniformHashingAvgProbeComplexity    -n 1000003   -l 0.7
    COMMAND uniformHashingAvgProbeComplexity    -n 1000003   -l 0.8
    COMMAND uniformHashingAvgProbeComplexity    -n 1000003   -l 0.9
    COMMAND elasticHashingAvgProbeComplexity    -n 1009      -l 0.6
    COMMAND elasticHashingAvgProbeComplexity    -n 1009      -l 0.7
    COMMAND elasticHashingAvgProbeComplexity    -n 1009      -l 0.8
    COMMAND elasticHashingAvgProbeComplexity    -n 1000003   -l 0.6
    COMMAND elasticHashingAvgProbeComplexity    -n 1000003   -l 0.7
    COMMAND elasticHashingAvgProbeComplexity    -n 1000003   -l 0.8
    DEPENDS
        robinHoodAvgProbeComplexity
        linearHashingAvgProbeComplexity
        doubleHashingAvgProbeComplexity
        quadraticHashingAvgProbeComplexity
        uniformHashingAvgProbeComplexity
        elasticHashingAvgProbeComplexity
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
