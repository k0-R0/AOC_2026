#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

constexpr auto create_map() {
    std::array<std::array<int, 128>, 128> table{};
    constexpr std::string_view str = "roygbv";
    constexpr int n = str.length();
    for (int i = 0; i < n; i++) {
        for (int j = 1; j <= n; j++) {
            char from = str[i];
            char to = str[(i + j) % n];
            table[from][to] = j;
        }
    }
    return table;
}

constexpr auto DISTANCE_TABLE = create_map();

int main() {
    std::ifstream file("input.txt");
    std::string line;
    getline(file, line);
    // create a mapping that tells you how far the next of each color is
    // go through the line assuming you start at r and keep adding the distances
    char start = 'r';
    long long total_distance = 0;
    for (char ch : line) {
        total_distance += DISTANCE_TABLE[start][ch];
        start = ch;
    }
    std::cout << total_distance << std::endl;
}
