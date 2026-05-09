#pragma once
#include "DataTypes.hpp"
#include <random>

// Simulates an ADC measurement with noise, clamping and quantization
class ADCModel {
public:

    ADCModel(double refVoltage, double noiseLevel, int bits, unsigned int seed);

    // Returns one ADC sample for a given time and ideal input voltage.
    ADCSample measureADC(double time, double idealVoltage);

    
private:
    // Adds random noise to the ideal input voltage.
    double addNoises(double idealVoltage);

    // Limits voltage to the ADC input range [0, refVoltage].
    double clamp(double noisyVoltage);

    // Converts voltage to a discrete ADC count.
    int quantize(double noisyVoltage);

    // Converts an ADC count back to voltage.
    double reconstructVoltage(int adcCount);


    double refVoltage_;
    double noiseLevel_;
    int bits_;
    std::mt19937 generator_;
};