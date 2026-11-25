#include "CustomFunctions.h"  // the created header file
#include <iostream> // the remaining libraries 
#include <cmath>
#include <string>
#include <fstream>

// Reading data function 
// chosen container for x, y data to be a vector
std::vector<std::pair<double,double>> read_data(std::ifstream& data_file){

    // call the vector data points
    std::vector<std::pair<double,double>> data_points;

    // define x and y, and comma between them
    double x, y;
    char comma;

    // skip header line
    std::string header;
    std::getline(data_file, header);

    // write the data to the vector 
    while (data_file >> x >> comma >> y){
        data_points.push_back({x, y});
    }

    // return the data points in the vector 
    return data_points;
}

// function to print data
// printing the vector, for the first N lines
void print_data(const std::vector<std::pair<double,double>>& data_points, int N){

    // if N is chosen too large, print this message and set N = 5 
    if (N > data_points.size()) {
        std::cout << "N is too large!" << std::endl;
        N = 5;
    }

    // if N chosen to be negative, print this message and return no data
    if (N < 0){
        std::cout << "N cannot be negative!" << std::endl;
        return;
    }

    // printing the data
    for (int i = 0; i < N; i++){
        std::cout << data_points[i].first << "," << data_points[i].second << std::endl;
    }
}


// function to calculate magnitudes, and store them in a vector
std::vector<double> calculate_magnitude(const std::vector<std::pair<double,double>>& data_points){

    // store them in a vector called magnitudes
    std::vector<double> magnitudes; 

    // loop through data points 
    for (auto data: data_points){

        // calculate the magnitude 
        double magnitude = std::sqrt(data.first*data.first + data.second*data.second);

        // storing the calculated magnitudes in the vector
        magnitudes.push_back(magnitude);
    }

    return magnitudes;

}

// function for printing magnitudes 
void print_data(const std::vector<double>& magnitudes){

    std::cout << "Magnitudes: " << std::endl;

    for (double magnitude : magnitudes){
        std::cout << magnitude << std::endl;
    }
}

// Printing a string
void print_data(const std::string& result){

    std::cout << result << std::endl;
}

// function to fit a straight line to data 
void fit_straight_line(const std::vector<std::pair<double,double>>& data_points){

    // number of data points in file
    int n = data_points.size();

    // need at least 2 to fit a line 
    if (n < 2){
        std::cout << "Not enough data points" << std::endl;
        return;
    }

    // setting up the sums in the formulae
    double sum_x = 0;
    double sum_y = 0;
    double sum_xy = 0;
    double sum_x2 = 0;

    // loop through the data points
    for (auto data : data_points){

        double x = data.first;
        double y = data.second;

        // computing the sums
        sum_x += x;
        sum_y += y;
        sum_xy += x * y;
        sum_x2 += x * x;
    }

    // define denominator, convenient as is the same for both p and q 
    double denominator = n * sum_x2 - (sum_x * sum_x);
    
    // protect against dividing by 0
    if (denominator == 0){
        std::cout << "Cannot fit line!" << std::endl;
        return;
    }

    double p = (n * sum_xy - (sum_x * sum_y)) / denominator;
    double q = ((sum_x2 * sum_y) - (sum_xy * sum_x)) / denominator;

    // print equation
    std::string result = "y = " + std::to_string(p)
                   + "x + (" + std::to_string(q) + ")";

    print_data(result);

    // write result to a new file 
    std::ofstream output_file("StraightLineFit.txt");

    if (!output_file.is_open()){
        std::cout << "Error opening output file." << std::endl;
        return;
    }

    output_file << result << std::endl;

    output_file.close();

    std::cout << "Fit saved to StraightLineFit.txt" << std::endl;
}
