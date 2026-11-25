#pragma once
#include <vector>
#include <utility>
#include <fstream> 

// Reading data function
std::vector<std::pair<double, double>> read_data(std::ifstream& data_file);

// Printing N data lines function
void print_data(const std::vector<std::pair<double, double>>& data_points, int N);

// Calculating magnitudes function
std::vector<double> calculate_magnitude(
    const std::vector<std::pair<double, double>>& data_points);

// Printing magnitudes
void print_data(const std::vector<double>& magnitudes);

// General string printing function
void print_data(const std::string& result);

// Fit a straight line function
void fit_straight_line(const std::vector<std::pair<double,double>>& data_points); 

