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
    std::string input_file_err = "/workspaces/SUPACPP_Labs/Exercises/Lab1and2/error2D_float.txt";
    std::ifstream error_file;

    error_file.open(input_file_err);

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

    // Choice menu
    do{ 
    
    std::cout << "What would you like to do? Select an option by typing that integer. " << std::endl;
    std::cout << "1. Print N lines of data. " << std::endl; // option 1
    std::cout << "2. Print magnitudes of all data points. " << std::endl; // option 2
    std::cout << "3. Both the above. " << std::endl; // option 3
    std::cout << "4. Fit a straight line to the data. " << std::endl; // option 4
    std::cout << "5. Calculate x^y." << std::endl; // option 5
    std::cout << "6. None of the above, Exit" << std::endl; // option 6

    std::cin >> choice;

    switch(choice){

        // option 1
        case 1: {
            int N;
            std::cout << "How many lines would you like printed?";
            std::cin >> N;

            // print the chosen N lines
            print_data(data_points, N);

            break;
        }

        // option 2
        case 2: {
            // calculate magnitudes for each data point
            std::vector<double> magnitudes = calculate_magnitude(data_points);

            // print the magnitudes
            std::cout << "Magnitudes: " << std::endl;
            print_data(magnitudes);

            save_data(magnitudes, "Magnitudes.txt");

            break;
        }

        case 3: {
            // choose N in terminal, prompted by a question
            int N;
            std::cout << "How many lines would you like printed?";
            std::cin >> N;

            // print the chosen N lines
            print_data(data_points, N);

            // calculate magnitudes for each data point
            std::vector<double> magnitudes = calculate_magnitude(data_points);

            // print the magnitudes
            std::cout << "Magnitudes: " << std::endl;
            print_data(magnitudes);

            save_data(magnitudes, "Magnitudes.txt");

            break;
        }

        case 4: {
            std::string result = fit_straight_line(data_points, error_points);
        
            print_data(result);

            save_data(result, "StraightLineFit.txt");

            break;
        }

        case 5: {
            auto powers = calc_x_power_y(data_points);

            std::cout << "Calculated powers: " << std::endl;
            print_data(powers);

            save_data(powers, "Powers.txt");

            break;
        }

        case 6: {
            std::cout << "Exiting." << std::endl;
            break;
        }

        default: {
            std::cout << "Invalid choice, try again." << std::endl;
        }

    }

} while (choice != 6);

    return 0;
}