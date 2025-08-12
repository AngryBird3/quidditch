#pragma once

namespace quidditch {

struct Point {
    int x{0};
    int y{0};

    Point(int x = 0, int y = 0) : x(x), y(y) {}
};

}