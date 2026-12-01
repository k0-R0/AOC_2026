#include <fstream>
#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using Pair = std::pair<int, int>;
struct Compare {
    bool operator()(const Pair &a, const Pair &b) const {
        if (a.first == b.first)
            return a.second > b.second;
        return a.first < b.first;
    }
};

int main() {
    // read entire input into vector
    std::ifstream file("input.txt");
    std::string line;
    std::vector<int> arr;
    while (std::getline(file, line)) {
        arr.push_back(std::stoi(line));
    }
    std::unordered_map<int, int> map;
    for (int i : arr)
        map[i]++;
    std::priority_queue<Pair, std::vector<Pair>, Compare> pq;
    for (auto &[val, freq] : map) {
        pq.push({freq, val});
        if (pq.size() > 3)
            pq.pop();
    }
    long long result = 1;
    for (int i = 0; i < 3; i++) {
        std::cout << pq.top().second << std::endl;
        result *= pq.top().second;
        pq.pop();
    }
    std::cout << result << std::endl;
}
