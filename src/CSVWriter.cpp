#include "CSVWriter.hpp"
#include <fstream>


void CSVWriter::adcSamplesWrite(const std::string& filename, const std::vector<ADCSample>& samples) {
    std::ofstream file(filename);
    file << "time,idealVoltage,adcVoltage\n";

    for (const ADCSample& sample : samples) {
        file << sample.time << "," << sample.idealVoltage << "," << sample.adcVoltage << "\n";
    }
}

void CSVWriter::comparisonTauWrite(const std::string& filename, const std::vector<TauComparisonPoint>& points) {
    std::ofstream file(filename);
    file << "time,idealVoltage,adcVoltage,thresholdTauVoltage,leasrSquaresTauVoltage\n";
    for (const TauComparisonPoint& point : points) {
        
        file << point.time << "," << point.idealVoltage << "," << point.adcVoltage << "," << point.thresholdTauVoltage << "," << point.leastSquaresTauVoltage << "\n";
    }
}