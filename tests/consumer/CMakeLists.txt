cmake_minimum_required(VERSION 3.20)
project(RichTermConsumer LANGUAGES CXX)

find_package(RichTerm CONFIG REQUIRED)
add_executable(richterm_consumer main.cpp)
target_link_libraries(richterm_consumer PRIVATE RichTerm::RichTerm)
enable_testing()
add_test(NAME richterm_consumer_run COMMAND richterm_consumer)
