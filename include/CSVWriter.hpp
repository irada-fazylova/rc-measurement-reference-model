#pragma once
#include <vector>
#include <string>
#include "DataTypes.hpp"
#include "ADCModel.hpp"


// Provides helper functions for writing simulation results to CSV files.
class CSVWriter {
public:

    // Writes ADC samples and ideal curve to a CSV file.
    static void adcSamplesWrite(
        const std::string& filename, 
        const std::vector<ADCSample>& samples);

    // Writes tau comparison data to a CSV file.
    static void comparisonTauWrite(
        const std::string& filename, 
        const std::vector<TauComparisonPoint>& points);
};