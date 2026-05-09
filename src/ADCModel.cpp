#include "ADCModel.hpp"
#include <random>
#include <cmath>

ADCModel::ADCModel(double refVoltage, double noiseLevel, int bits, unsigned int seed)
    : refVoltage_(refVoltage),
      noiseLevel_(noiseLevel),
      bits_(bits),
      generator_(seed)
{}


double ADCModel::addNoises(double idealVoltage)
{
    std::uniform_real_distribution<double> distribution(-noiseLevel_, noiseLevel_);
    double noise = distribution(generator_);
    return idealVoltage + noise;
}


double ADCModel::clamp(double noisyVoltage) {
    if (noisyVoltage < 0) { 
        return 0; 
    }
    else if (noisyVoltage > refVoltage_) { 
        return refVoltage_; 
    }
    else {
        return noisyVoltage;
    }
    
}


int ADCModel::quantize(double noisyVoltage) {
    double adcCount = noisyVoltage / refVoltage_ * std::pow(2.0, bits_);
    return int(adcCount);
}

double ADCModel::reconstructVoltage(int adcCount) {
    double dReconstruct = adcCount / std::pow(2.0, bits_) * refVoltage_;
    return double(dReconstruct);
}

ADCSample ADCModel::measureADC(double time, double idealVoltage) 
{
    struct ADCSample currentSample;
    currentSample.time = time;
    currentSample.idealVoltage = idealVoltage;
    currentSample.noisyVoltage = addNoises(idealVoltage);
    currentSample.adcCount = quantize(clamp(currentSample.noisyVoltage));
    //currentSample.resolutionVoltage = quantize(currentSample.noisyVoltage);
    currentSample.adcVoltage = reconstructVoltage(currentSample.adcCount);
    return currentSample;
}