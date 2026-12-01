#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <algorithm>

template <typename T>
std::ostream& operator<<(std::ostream& out, const std::vector<T>& v) {
    if (!v.empty()) {
        out << '[';
        std::ranges::copy(v, std::ostream_iterator<T>(out, ", "));
        out << "\b\b]";
    }
    return out;
}

std::string md5(const std::string& input);
std::vector<std::string> readLines(const std::string& filename);
std::string readLine(const std::string& filename);
