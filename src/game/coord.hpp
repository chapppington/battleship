#pragma once

struct Coord {
    int x;
    int y;
};

inline bool operator==(const Coord& a, const Coord& b){
    return a.x == b.x && a.y == b.y;
}

inline bool is_valid_coord(Coord coord){
    return coord.x >= 0 && coord.x < 10 && coord.y >= 0 && coord.y < 10;
}