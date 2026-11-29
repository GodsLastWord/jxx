
file(GLOB_RECURSE JXXVM_SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(jxxvm ${JXXVM_SOURCE_FILES})

target_include_directories(jxxvm PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(jxxvm PRIVATE jxxu)
