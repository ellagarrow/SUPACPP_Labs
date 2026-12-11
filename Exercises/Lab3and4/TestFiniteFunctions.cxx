#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"

int main(){

    // Testing Plotting Mystery Data
    // Read in the data
    std::ifstream input_file("Outputs/data/MysteryData11341.txt");

    std::vector<double> mystery_data;
    double x;

    // Read the data points from the file into the vector
    while (input_file >> x){
        mystery_data.push_back(x);
    }

    input_file.close();

    std::cout << "Number of data points: "
              << mystery_data.size() << std::endl;

    // Construct the function
    FiniteFunction MyFunction(-10.0, 10.0, "MyInvXsq");

    // Calculate the integral
    MyFunction.integral(1000);

    // Print
    MyFunction.printInfo();

    // Plotting
    MyFunction.plotFunction();
    MyFunction.plotData(mystery_data, 50, true);

    // Parameters for Metropolis sampling
    int Nsamples = 10000; 
    double proposed_sigma = 2.0; // chosen after investigation

    // Testing the normal distribution function: 
    // Construct
    Normal MyNormal(-10.0, 10.0, -2.0, 2.0, "MyNormal");

    // Calculate the integral
    MyNormal.integral(1000);

    // Print
    MyNormal.printInfo();

    // Plotting
    MyNormal.plotFunction();
    MyNormal.plotData(mystery_data, 50, true);

    // Metropolis sampling for the normal distribution
    std::vector<double> normal_samples = MyNormal.sampleMetropolis(Nsamples, proposed_sigma);
    MyNormal.plotData(normal_samples, 50, false);

    // Testing the Cauchy-Lorentz distribution function:
    // Construct
    CauchyLorentz MyCauchy(-10.0, 10.0, -2.0, 2.0, "MyCauchy");

    // Calculate the integral
    MyCauchy.integral(1000);

    // Print
    MyCauchy.printInfo();

    // Plotting
    MyCauchy.plotFunction();
    MyCauchy.plotData(mystery_data, 50, true);

    // Metropolis sampling for the Cauchy-Lorentz distribution

    // Testing different sigma parameters for this distribution
    std::vector<double> sigma_values = {0.1, 0.5, 1.0, 2.0, 5.0, 10.0};

    for (double sigma : sigma_values) { 

        // Giving a unique name for each plot
        std::string filename = "MyCauchy_sigma_" + std::to_string(sigma);

        // Construct the Cauchy-Lorentz distribution
        CauchyLorentz TestCauchy(-10.0, 10.0, -2.0, 2.0, filename);

        TestCauchy.integral(1000);

        // Generate sampled data
        std::vector<double> cauchy_samples = TestCauchy.sampleMetropolis(Nsamples, sigma);

        // Plot 
        TestCauchy.plotFunction();
        TestCauchy.plotData(mystery_data, 50, true);
        TestCauchy.plotData(cauchy_samples, 50, false);

    }

   /* 
   From visual inspection I deemed the Cauchy-Lorentz function to best 
   fit the mystery data, before looking at the Metropolis sampling.
   
   I used the Metropolis sampling method for each of the three distributions, 
   but then moved on to only test the different paramaters with the 
   Cauchy-Lorentz distribution. 
   
   After comparing the acceptance rates and visually inspecting how the 
   generated data fits the distribution, I deem a sigma value of 2 to
   be the best choice, of the ones tested. Smaller widths result in higher 
   acceptance rates, yet limit how well they fit the distribution. A width
   of 2 is a good balance. */

    // Testing the Crystal Ball distribution function:
    // Construct
    CrystalBall MyCrystalBall(-10.0, 10.0, 1.0, 2.0, -2.0, 2.0, "MyCrystalBall");

    // Calculate the integral
    MyCrystalBall.integral(1000);

    // Print
    MyCrystalBall.printInfo();

    // Plotting
    MyCrystalBall.plotFunction();
    MyCrystalBall.plotData(mystery_data, 50, true);

    // Metropolis sampling for the Crystal Ball distribution
    std::vector<double> crystalball_samples = MyCrystalBall.sampleMetropolis(Nsamples, proposed_sigma);
    MyCrystalBall.plotData(crystalball_samples, 50, false); 

    return 0;
}

