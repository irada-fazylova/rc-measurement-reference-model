#pragma once
#include <vector>
#include "DataTypes.hpp"


// Estimates the RC time constant tau from ADC samples.
class TauEstimator {
public:

    TauEstimator(double refVoltage);

    // Estimates tau using available estimation methods.
    EstimatedTau estimateTau(const std::vector<ADCSample>& samples) const;
    

private:

    // Estimates tau using the 63.2% threshold method.
    double getThresholdTau(const std::vector<ADCSample>& samples) const;

    // Estimates tau by fitting the ideal RC curve to measured samples.
    double getLeastSquaresTau(const std::vector<ADCSample>& samples) const;

    double refVoltage_;
};