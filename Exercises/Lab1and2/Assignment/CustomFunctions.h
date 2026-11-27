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
std::string fit_straight_line(const std::vector<std::pair<double,double>>& data_points,
                       const std::vector<std::pair<double, double>>& error_points); 

// Calculate chi-squared 
double calculate_chi_squared(const std::vector<std::pair<double, double>>& data_points, 
                             const std::vector<std::pair<double, double>>& error_points,
                             double p, double q);

// x^y function
double x_power_y(double x, int y);

// applying the above function
std::vector<double> calc_x_power_y(const std::vector<std::pair<double,double>> & data_points);


// Saving data functions
void save_data(const std::vector<double>& values, const std::string& filename);

void save_data(const std::string& result, const std::string& filename);