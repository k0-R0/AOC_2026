#include <array>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>

constexpr auto create_map() {
    constexpr std::string_view str = "roygbv";
    constexpr int n = str.length();
    std::array<std::array<int, 10>, 128> table{};
    for (int i = 0; i < n; i++) {
        for (int step = 1; step <= n; step++) {
            char from = str[i];
            char to = str[(i + step) % n];
            table[from][step] = to;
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
    std::array<long long, 128> counts{};
    for (char ch : line) {
        counts[ch]++;
    }
    for (int i = 0; i < 6; i++) {
        char ch;
        int distance = 6;
        for (; distance > 0; distance--) {
            ch = DISTANCE_TABLE[start][distance];
            if (counts[ch])
                break;
        }
        if (distance == 0)
            break;
        total_distance += distance + 6 * (counts[ch] - 1);
        counts[ch] = 0;
        start = ch;
    }
    std::cout << total_distance << std::endl;
}
