#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

#include "Point.h"

void print_table(const std::vector<std::vector<double>>& matrix,
                 const std::vector<double>& free, size_t points_count);

int main() {
    std::string filename = "input.txt";
    std::ifstream fin(filename);
    if (!fin.is_open()) {
        std::cerr << "Cannot open file " << filename << "\n";
        return 0;
    }

    // std::cout << "Enter count of points: ";
    size_t points_count;
    fin >> points_count;

    std::vector<Point> points(points_count);
    points.reserve(points_count);

    for (size_t i = 0; i < points_count; ++i) {
        // std::cout << "Enter point " << i + 1 << ": ";
        fin >> points[i].x >> points[i].y;
    }

    size_t coeff_num = ((points_count - 1)) + (points_count * 2 - 4) + 2;

    std::vector<std::vector<double>> matrix(
        coeff_num, std::vector<double>(coeff_num, 0.0));
    std::vector<double> free(coeff_num, 0.0);

    // cubic equals
    std::vector<double> a_values(points_count - 1);
    for (size_t i = 0; i < a_values.size(); ++i) {
        a_values[i] = points[i].y;
        free[i] = points[i + 1].y - a_values[i];

        double diff = points[i + 1].x - points[i].x;

        matrix[i][i * 3] = diff;
        matrix[i][i * 3 + 1] = std::pow(diff, 2);
        matrix[i][i * 3 + 2] = std::pow(diff, 3);
    }

    //
    size_t idx = 1;
    for (size_t i = points_count - 1;
         i < points.size() * 2 + (points_count - 1) - 4; i += 2) {
        matrix[i][idx * 3 - 3] = 1;
        double diff = (points[idx].x - points[idx - 1].x);
        matrix[i][idx * 3 - 2] = 2 * diff;
        matrix[i][idx * 3 - 1] = 3 * std::pow(diff, 2);
        matrix[i][idx * 3] = -1;

        matrix[i + 1][idx * 3 - 2] = 2;
        matrix[i + 1][idx * 3 - 1] = 6 * diff;
        matrix[i + 1][idx * 3 + 1] = -2;

        ++idx;
    }

    matrix[matrix.size() - 2][matrix.size() - 1] =
        6 * (points[points.size() - 1].x - points[points.size() - 2].x);
    matrix[matrix.size() - 2][matrix.size() - 2] = 2;

    // C0 = 0
    for (size_t i = 0; i < matrix.size() - 1; ++i) {
        matrix[i][1] = 0;
    }
    matrix.back()[1] = 1;

    print_table(matrix, free, points_count);

    return 0;
}

void print_table(const std::vector<std::vector<double>>& matrix,
                 const std::vector<double>& free, size_t points_count) {
    std::cout << std::setw(7) << "│";
    for (size_t i = 0; i < points_count - 1; ++i) {
        std::cout << std::setw(5) << "b" << i << std::setw(5) << "c" << i
                  << std::setw(5) << "d" << i;
    }

    std::cout << std::setw(6) << "free" << std::endl << std::setw(7) << "├";
    for (size_t i = 0; i < (points_count - 1) * 18 + 6; ++i) {
        std::cout << "─";
    }

    std::cout << std::endl;
    int idx = 1;
    for (auto line : matrix) {
        std::cout << std::setw(3) << idx++ << " │";
        for (auto num : line) {
            std::cout << std::setw(6) << num;
        }
        std::cout << std::setw(6) << free[idx - 2];
        std::cout << std::endl;
    }
}
