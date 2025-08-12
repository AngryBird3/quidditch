add_subdirectory(lib)
add_executable(quidditch main.cpp)

target_link_libraries(quidditch
    PRIVATE
        quidditch_lib  # Link your library
        SFML::Graphics
)

