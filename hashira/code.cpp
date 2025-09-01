#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <map>
#include <cassert>

// Function to decode a number string from base to decimal
long long decodeBase(const std::string &numStr, int base) {
    long long result = 0;
    for (char c : numStr) {
        int val;
        if (isdigit(c)) val = c - '0';
        else if (isalpha(c)) val = tolower(c) - 'a' + 10;
        else throw std::invalid_argument("Invalid character in number");
        result = result * base + val;
    }
    return result;
}

// Lagrange interpolation at x=0 to find constant term
double lagrangeConstantTerm(const std::vector<long long> &xs, const std::vector<long long> &ys) {
    int n = xs.size();
    double result = 0.0;
    for (int i = 0; i < n; ++i) {
        double term = ys[i];
        for (int j = 0; j < n; ++j) {
            if (j != i) {
                term *= (0.0 - xs[j]) / (xs[i] - xs[j]);
            }
        }
        result += term;
    }
    return result;
}

int main() {
    // Example input - in practice read from a file or std input (JSON string)
    // For demo, using the sample small test case:
    // n=4, k=3
    std::map<int, std::pair<int, std::string>> points = {
        {1, {10, "4"}},
        {2, {2, "111"}},
        {3, {10, "12"}},
        {6, {4, "213"}}
    };
    int k = 3; // degree + 1

    // Select first k points for interpolation
    std::vector<long long> xs;
    std::vector<long long> ys;
    int count = 0;
    for (auto &p : points) {
        if (count == k) break;
        xs.push_back(p.first);
        ys.push_back(decodeBase(p.second.second, p.second.first));
        count++;
    }

    double c = lagrangeConstantTerm(xs, ys);
    std::cout << "Constant term (c) = " << static_cast<long long>(round(c)) << std::endl;

    return 0;
}
