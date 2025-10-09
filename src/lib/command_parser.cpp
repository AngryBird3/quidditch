#include "quidditch/command_parser.h"
#include "quidditch/circle.h"
#include "quidditch/line.h"

#include <sstream>
#include <string>
#include <iostream>
#include <memory>

namespace quidditch
{

    void CommandParser::ParseAndUpdate(const std::string& command, Scene &scene)
    {
        // Parse string. each line is asking to draw shape.
        // For now, they start with: Add. Support Line. Circle
        // We add that in our scene
        if (command.starts_with("add circle")) {
            // Extract parameters for Circle
            // For example: "Add Circle (10, 20) 5.0" means center (10, 20) and radius 5
            float x, y;
            float radius;
            std::sscanf(command.c_str(), "add circle (%f, %f) %f", &x, &y, &radius);
            std::cout << "[DHARA_DEBUG CommandParser] Adding Circle at (" << x << ", " << y << ") with radius " << radius << "\n";
            scene.Update(std::make_unique<Circle>(Point{x, y}, radius));
        }
        else if (command.starts_with("add line")) {
            // Extract parameters for Line
            // For example: "add line (0, 0) (1, 1)" means line from (0, 0) to (1, 1)
            float x0{0}, y0{0}, x1{0}, y1{0};
            std::sscanf(command.c_str(), "add line (%f, %f) (%f, %f)", &x0, &y0, &x1, &y1);
            std::cout << "[DHARA_DEBUG CommandParser] Adding Line from (" << x0 << ", " << y0 << ") to (" << x1 << ", " << y1 << ")\n";
            scene.Update(std::make_unique<Line>(Point{x0, y0}, Point{x1, y1}));
        }
        else
        {
            std::cout << "Unknown command: " << command << "\n";
        }

    }
}