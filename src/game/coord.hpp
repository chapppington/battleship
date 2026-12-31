#pragma once

struct Coord {
    int x;
    int y;
};

inline bool operator==(const Coord& a, const Coord& b){
    return a.x == b.x && a.y == b.y;
}

inline bool operator!=(const Coord& a, const Coord& b){
    return !(a == b);
}