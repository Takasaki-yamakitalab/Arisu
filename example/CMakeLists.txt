project(ArisuInterpreter)
add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE Arisu)
target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)

add_custom_command(
    TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/sample"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/sample"
)
