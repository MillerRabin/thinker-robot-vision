cmake_minimum_required(VERSION 3.16)
project(thinker_robot_vizion)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)

# ---- dotenv ----
FetchContent_Declare(
    dotenv
    GIT_REPOSITORY https://github.com/laserpants/dotenv-cpp.git
    GIT_TAG master
)

# ---- nlohmann json ----
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

set(JSON_BuildTests OFF CACHE INTERNAL "")
set(JSON_Install OFF CACHE INTERNAL "")

FetchContent_MakeAvailable(dotenv nlohmann_json)

find_package(OpenCV REQUIRED)
find_package(CURL REQUIRED)

# ---- curl wrapper ----
add_library(httpClient ${CMAKE_CURRENT_SOURCE_DIR}/src/httpClient/httpClient.cpp)
target_link_libraries(httpClient PUBLIC nlohmann_json CURL::libcurl)
target_include_directories(httpClient PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src/httpClient)

# ---- camera ----
add_library(reolinkCamera src/reolinkCamera/reolinkCamera.cpp)
target_link_libraries(reolinkCamera PUBLIC ${OpenCV_LIBS} httpClient)

# ---- executable ----
add_executable(thinker_robot_vizion src/main.cpp)

target_link_libraries(
    thinker_robot_vizion
    PRIVATE    
    reolinkCamera
    dotenv
)