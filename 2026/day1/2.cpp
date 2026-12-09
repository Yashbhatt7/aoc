#include<iostream>
#include<fstream>
#include<vector>
#include<unordered_map>
#include<algorithm>
// #include<string>

std::vector<std::string> readFile(const std::string& path) {
    std::vector<std::string> content;
    std::ifstream f(path);
    std::string str;

    if (!f.is_open()) {
        std::cerr << "Error: cannot open file!" << path << "\n";
        return {""};
    }

    char ch;
    while (f.get(ch)) {
        str += ch;
        if (ch == '\n') {
            str.pop_back();
            content.push_back(str);
            str = "";
        }
    }

    return content;
}

int get_mult(const std::vector<std::string>& str_vec) {
    int result = 1;

    std::unordered_map<std::string, int> freq;

    for (const std::string& str : str_vec) {
        ++freq[str];
    }

    std::vector<std::pair<std::string, int>> v(freq.begin(), freq.end());

    std::sort(v.begin(), v.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second;
        }
    );

    for (int i = 0; i < 3; ++i) {
        std::cout << std::stoi(v[i].first) << "\n";
        result *= std::stoi(v[i].first);
    }

    return result;
}

int main() {
    std::vector<std::string> str_vec = readFile("input.txt");

    if (str_vec.empty()) {
        return 1;
    }

    std::cout << get_mult(str_vec);

    std::cin.get();
}

