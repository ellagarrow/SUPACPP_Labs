#include <iostream>
#include <cmath>
#include <numbers>
#include "CustomFunctions.h"

// Normal distribution: 
// Constructor
Normal::Normal(double range_min, double range_max, double mean,
     double std_dev, std::string outfile) : FiniteFunction(range_min, range_max, outfile),
     m_mean(mean), m_std_dev(std_dev) {

        m_mean = mean;
        m_std_dev = std_dev;

     }


// Evaluate
double Normal::callFunction(double x) {

    double power = -(0.5 * std::pow((x - m_mean) / m_std_dev, 2));
    double normalisation = 1.0 / (m_std_dev * std::sqrt(2.0 * std::numbers::pi));
    return normalisation * std::exp(power);

}

// Print information
void Normal::printInfo() {

    FiniteFunction::printInfo(); 

    std::cout << "Normal distribution parameters:" << std::endl;
    std::cout << "Mean: " << m_mean << std::endl;
    std::cout << "Standard Deviation: " << m_std_dev << std::endl;

}

// Cauchy-Lorentz distribution:
// Constructor
CauchyLorentz::CauchyLorentz(double range_min, double range_max, double x0,
     double gamma, std::string outfile) : FiniteFunction(range_min, range_max, outfile),
     m_x0(x0), m_gamma(gamma) {

        m_x0 = x0;
        m_gamma = gamma;

     }

// Evaluate
double CauchyLorentz::callFunction(double x) {

    double denominator = std::pow((x - m_x0), 2) + std::pow(m_gamma, 2);
    double normalisation = 1.0 / (std::numbers::pi);
    return normalisation * (m_gamma / denominator);

}

// Print
void CauchyLorentz::printInfo() {

    FiniteFunction::printInfo(); 

    std::cout << "Cauchy-Lorentz distribution parameters:" << std::endl;
    std::cout << "Location parameter (x0): " << m_x0 << std::endl;
    std::cout << "Scale parameter (gamma): " << m_gamma << std::endl;

}
// Crystal Ball distribution:
// Constructor
CrystalBall::CrystalBall(double range_min, double range_max, double alpha, double n,
        double mean, double std_dev, std::string outfile)
        : FiniteFunction(range_min, range_max, outfile) {

        m_alpha = alpha;
        m_n = n;
        m_mean = mean;
        m_std_dev = std_dev;

        }

// Evaluate
double CrystalBall::callFunction(double x) {

    double z = (x - m_mean) / m_std_dev; 

    double alpha_abs = std::abs(m_alpha);

    // Calculating constants 
    double A = std::pow(m_n / alpha_abs, m_n) * std::exp(-0.5 * alpha_abs * alpha_abs);

    double B = (m_n / alpha_abs) - alpha_abs;

    double C = (m_n / (alpha_abs * (m_n - 1.0))) 
    * std::exp(-0.5 * alpha_abs * alpha_abs);

    double D = std::sqrt(std::numbers::pi / 2.0) * (1.0 + std::erf(alpha_abs / std::sqrt(2.0)));

    // Normalisation factor
    double normalisation = 1.0 / (m_std_dev * (C + D));

    // Piecewise function
    if (z > -alpha_abs) {

        return normalisation * std::exp(-0.5 * z * z);

    } else {
        
        return normalisation * A * std::pow(B - z, -m_n);

    }       
}

// Print
void CrystalBall::printInfo() {

    FiniteFunction::printInfo(); 

    std::cout << "Crystal Ball distribution parameters:" << std::endl;
    std::cout << "Alpha: " << m_alpha << std::endl;
    std::cout << "n: " << m_n << std::endl;
    std::cout << "Mean: " << m_mean << std::endl;
    std::cout << "Standard Deviation: " << m_std_dev << std::endl;

}