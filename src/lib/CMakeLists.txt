add_library(quidditch_lib
    STATIC
        command_parser.cpp
)

target_include_directories(quidditch_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include  # Path to include/quidditch
)

target_link_libraries(quidditch_lib
    PRIVATE
        SFML::Graphics
)