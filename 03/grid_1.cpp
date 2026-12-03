#include <cstdint>
#include <fstream>
#include <iostream>
#include <unordered_set>
#include <vector>

typedef uint64_t ll;

inline int get_row(ll point) { return point >> 32; }
inline int get_col(ll point) { return point & (0xFFFFFFFF); }
inline ll create_point(int row, int col) {
    ll point = row;
    point = (point << 32) | col;
    return point;
}

std::unordered_set<ll> get_points(std::vector<std::string> &grid) {
    std::unordered_set<ll> points_set;
    int row = 0, col = 0;
    for (std::string curr_row : grid) {
        for (char ch : curr_row) {
            if (ch == '#') {
                points_set.insert(create_point(row, col));
            }
            col++;
        }
        col = 0;
        row++;
    }
    return points_set;
}

int main() {

    std::ifstream file("input.txt");
    std::string line;
    std::vector<std::string> grid;

    while (getline(file, line))
        grid.push_back(line);
    std::unordered_set<ll> points = get_points(grid);

    int square_count = 0;
    for (ll top_left_point : points) {
        int top_left_row = get_row(top_left_point);
        int top_left_col = get_col(top_left_point);
        for (ll point : points) {
            int row = get_row(point);
            int col = get_col(point);
            if (row > top_left_row && col > top_left_col) {
                if (row - top_left_row == col - top_left_col) {
                    ll point3 = create_point(row, top_left_col);
                    ll point4 = create_point(top_left_row, col);
                    if (points.count(point3) && points.count(point4))
                        square_count++;
                }
            }
        }
    }

    std::cout << square_count << std::endl;
}
