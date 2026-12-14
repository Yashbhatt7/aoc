#include<iostream>
#include<fstream>
#include<unordered_map>
#include<algorithm>
// #include<string>

std::string readFile(const std::string& path) {
    std::ifstream f(path);

    if (!f.is_open()) {
        std::cerr << "Error: cannot open file!" << path << "\n";
        return "";
    }

    std::string content;
    char ch;

    while (f.get(ch)) {
        content.push_back(ch);
    }

    return content;
}

int get_distance(const std::string& str) {
    int distance = 0;
    char prev_char = 'r';

    std::unordered_map<char, int> key_val;
    key_val['r'] = 1;
    key_val['o'] = 2;
    key_val['y'] = 3;
    key_val['g'] = 4;
    key_val['b'] = 5;
    key_val['v'] = 6;


    for (int curr_char = 0; curr_char < str.size(); ++curr_char) {
        if (prev_char == str[curr_char]) {
            distance += 6;
        } else if (key_val[str[curr_char]] < key_val[prev_char]) {
            distance += (6 - key_val[prev_char]) + key_val[str[curr_char]];
        }
        else {
            distance += key_val[str[curr_char]] - key_val[prev_char];
        }

        prev_char = str[curr_char];
    }

    return distance;
}

int main() {
    std::string str = readFile("input.txt");
    // std::string str = "obbvb";

    if (str.empty()) {
        return 1;
    }

    std::cout << get_distance(str);

    std::cin.get();
}

