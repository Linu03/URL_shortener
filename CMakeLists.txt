cmake_minimum_required(VERSION 3.10)

project(UrlShortenerProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(SOURCES
    src/main.cpp
    src/UrlShortener.cpp
)

add_executable(UrlShortenerApp ${SOURCES})

target_include_directories(UrlShortenerApp PUBLIC src)