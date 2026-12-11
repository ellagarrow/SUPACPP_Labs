#pragma once
#include "FiniteFunctions.h"

// Normal distribution class
// accesses public members of the FiniteFunction class
class Normal : public FiniteFunction {

public: 

    // Constructor
    Normal(double range_min, double range_max, double mean, double std_dev, std::string outfile);

    // Override methods, the ones defined as virtual previously
    double callFunction(double x) override;
    void printInfo() override;

private:

    double m_mean;
    double m_std_dev;
};

// Cauchy-Lorentz distribution class
class CauchyLorentz : public FiniteFunction {

public: 

    // Constructor
    CauchyLorentz(double range_min, double range_max, double x0, double gamma, std::string outfile);

    // Override methods
    double callFunction(double x) override;
    void printInfo() override;

private:

    double m_x0;
    double m_gamma;
};

// Crystal Ball distribution class
class CrystalBall : public FiniteFunction {

public: 

    // Constructor
    CrystalBall(double range_min, double range_max, double alpha, double n,
         double mean, double std_dev, std::string outfile);

    // Override methods
    double callFunction(double x) override;
    void printInfo() override;

private:

    double m_alpha;
    double m_n;
    double m_mean;
    double m_std_dev;
};

