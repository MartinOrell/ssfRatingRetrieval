cmake_minimum_required(VERSION 3.28)

project(main)
set(CMAKE_CXX_STANDARD 20)

find_package(CURL REQUIRED)

set(SRC_FILES
    "src/main.cpp"
    "src/SSFAPIPlayer.cpp"
    "src/RatingList.cpp"
    "src/Date.cpp"
    "src/Player.cpp"
    "src/PlayerList.cpp"
    "src/MyCurl.cpp"
)

include_directories(${CURL_INCLUDE_DIR})

add_executable(main ${SRC_FILES})

target_link_libraries(main CURL::libcurl)