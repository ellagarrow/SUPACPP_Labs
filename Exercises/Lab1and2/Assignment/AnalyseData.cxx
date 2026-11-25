#include <iostream>
#include <vector>
#include<cmath>
#include<fstream>
#include <utility>
#include "CustomFunctions.h" // created header file


int main(){

    // reading main data file
    std::string input_file = "/workspaces/SUPACPP_Labs/Exercises/Lab1and2/input2D_float.txt"; // define file name
    std::ifstream data_file;  

    // open using path to the file
    data_file.open(input_file);

    // check file was opened correctly 
    if (!data_file.is_open()){
        std::cout << "Error opening file: " << input_file << std::endl;
        return -1;
    }
    else{
        std::cout << "File: " << input_file << " opened successfully!" << std::endl;
    }

    // reading error data file
    std::string error_file = "/workspaces/SUPACPP_Labs/Exercises/Lab1and2/error2D_float.txt";
    std::ifstream error_file;

    error_file.open();

    if (!error_file.is_open()) {
        std::cout << "Error opening error file!" << std::endl;
        return -1;
    }

    // using read data function 
    auto data_points = read_data(data_file);
    auto error_points = read_data(error_file);

    // closing the datafile 
    data_file.close(); 
    error_file.close();

    // asking user what function they would like to use
    int choice;
    
    std::cout << "What would you like to do? Select an option by typing that integer. " << std::endl;
    std::cout << "1. Print N lines of data. " << std::endl; // option 1
    std::cout << "2. Print magnitudes of all data points. " << std::endl; // option 2
    std::cout << "3. Both the above. " << std::endl; // option 3
    std::cout << "4. Fit a straight line to the data. " << std::endl; // option 4
    std::cout << "5. None of the above, Exit" << std::endl; // option 5

    std::cin >> choice;

    // option 1
    if (choice == 1){
        // choose N in terminal, prompted by a question
        int N;
        std::cout << "How many lines would you like printed?";
        std::cin >> N;

        // print the chosen N lines
        print_data(data_points, N);

    }
    
    // option 2
    else if (choice == 2){
        // calculate magnitudes for each data point
        std::vector<double> magnitudes = calculate_magnitude(data_points);

        // print the magnitudes
        print_data(magnitudes);
    }

    // option 3
    else if (choice == 3){
        // choose N in terminal, prompted by a question
        int N;
        std::cout << "How many lines would you like printed?";
        std::cin >> N;

        // print the chosen N lines
        print_data(data_points, N);

        // calculate magnitudes for each data point
        std::vector<double> magnitudes = calculate_magnitude(data_points);

        // print the magnitudes
        print_data(magnitudes);
        
    }

    if (choice == 4){
        fit_straight_line(data_points);
    }

    // option 5
    if (choice == 5){
        std::cout << "Exiting." << std::endl;
    }

    // if any other integer chosen:
    if (choice < 1 || choice > 5) {
        std::cout << "Invalid choice" << std::endl;
    }

    return 0;
}