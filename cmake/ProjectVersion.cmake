function(setup_project_version PROJECT_NAME)

    find_package(Git QUIET)

    set(PROJECT_VERSION_FULL "${PROJECT_VERSION}" PARENT_SCOPE)

    if(GIT_FOUND AND EXISTS "${CMAKE_SOURCE_DIR}/.git")
        execute_process(
            COMMAND ${GIT_EXECUTABLE} describe --tags --dirty --always
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            OUTPUT_VARIABLE GIT_DESCRIBE
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )

        if(GIT_DESCRIBE)
            set(PROJECT_VERSION_FULL
                "${PROJECT_VERSION}-${GIT_DESCRIBE}"
                PARENT_SCOPE
            )
        endif()
    endif()

    set(PROJECT_VERSION_MAJOR ${PROJECT_VERSION_MAJOR} PARENT_SCOPE)
    set(PROJECT_VERSION_MINOR ${PROJECT_VERSION_MINOR} PARENT_SCOPE)
    set(PROJECT_VERSION_PATCH ${PROJECT_VERSION_PATCH} PARENT_SCOPE)

endfunction()