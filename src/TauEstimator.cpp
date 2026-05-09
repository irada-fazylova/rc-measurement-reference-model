#include "TauEstimator.hpp"
#include <cmath>
#include <limits>


TauEstimator::TauEstimator(double refVoltage) 
    : refVoltage_(refVoltage)
      //theoreticalTau_(theoreticalTau)
{}

EstimatedTau TauEstimator::estimateTau(const std::vector<ADCSample>& samples) const {
    EstimatedTau tau;
    tau.thresholdTau = getThresholdTau(samples);
    tau.leastSquaresTau = getLeastSquaresTau(samples);
    return tau;
}

double TauEstimator::getThresholdTau(const std::vector<ADCSample>& samples) const {
    double targetVoltage = 0.632 * refVoltage_;
    if (samples.empty()) {
        throw std::invalid_argument("Samples vector must not be empty.");
    }
    for (const ADCSample& sample : samples) {
        if (std::abs(sample.adcVoltage) >= std::abs(targetVoltage)) {
            return sample.time;
        }
    }
    throw std::invalid_argument("The voltage has not reachd 63.2 percent of the supply voltage.");
}


double TauEstimator::getLeastSquaresTau(const std::vector<ADCSample>& samples) const {
    if (samples.empty()) {
        throw std::invalid_argument("Samples vector must not be empty.");
    }
    double minTau = 1e-6;
    double maxTau = samples.back().time * 10.0;
    int steps = 1000;

    double minSum = std::numeric_limits<double>::max();
    double bestTau = minTau;

    for (int i = 0; i < steps; i++) {
        double candidateTau = minTau + (maxTau - minTau) * i / (steps - 1);

        double sum = 0.0;

        for (const ADCSample& sample : samples) {
            if (candidateTau == 0) {
                throw std::invalid_argument("Tau estimator Error: candidate for tau is 0");
            }
            double error = sample.adcVoltage - refVoltage_ * (1 - exp(-sample.time / candidateTau));
            sum += error * error;
        }
        if (minSum > sum) {
            minSum = sum;
            bestTau = candidateTau;
        }
    }
    return bestTau;
    
}
