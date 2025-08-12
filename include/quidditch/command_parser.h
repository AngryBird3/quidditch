#pragma once

#include "common_types.h"
#include "scene.h"

namespace quidditch
{

class CommandParser
{

public:
    CommandParser() = default;

    /**
     * Parses the command line from user input
     */
    void ParseAndUpdate(const std::string& commands, Scene& scene);
};

}