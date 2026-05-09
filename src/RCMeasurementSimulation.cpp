#include "RCMeasurementSimulation.hpp"
#include "IdealRCModel.hpp"
#include "ADCModel.hpp"
#include "TauEstimator.hpp"
#include "DataTypes.hpp"
#include <iostream>
#include <cmath>
#include "CSVWriter.hpp"


RCMeasurementSimulation::RCMeasurementSimulation(const SimulationConfig& config)
    : config_(config)
{
    validateConfig();
}

void RCMeasurementSimulation::validateConfig() const {
    if (config_.resistance <= 0.0) {
        throw std::invalid_argument("Resistance must be greater than zero.");
    }

    if (config_.capacitance <= 0.0) {
        throw std::invalid_argument("Capacitance must be greater than zero.");
    }

    if (config_.supplyVoltage <= 0.0) {
        throw std::invalid_argument("Supply voltage must be greater than zero.");
    }

    if (config_.samplingRate <= 0.0) {
        throw std::invalid_argument("Sampling rate must be greater than zero.");
    }

    if (config_.duration <= 0.0) {
        throw std::invalid_argument("Simulation duration must be greater than zero.");
    }
    if (config_.adcBits <= 0.0 || config_.adcBits > 16) {
        throw std::invalid_argument("ADC resolution must be between 1 and 16 bits.");
    }
    if (config_.noiseLevel <= 0.0) {
        throw std::invalid_argument("Noise level must be greater than zero.");
    }
}


void RCMeasurementSimulation::run() {

    IdealRCModel rcModel(config_.resistance, config_.capacitance, config_.supplyVoltage);
    ADCModel adcModel(config_.supplyVoltage, config_.noiseLevel, config_.adcBits, config_.randomSeed);
    std::vector<ADCSample> samples = runSamples(rcModel, adcModel);
    TauEstimator estimator(config_.supplyVoltage);
    EstimatedTau tau = estimator.estimateTau(samples);
    std::vector<TauComparisonPoint> points = buildTauComparisonData(samples, tau, config_.supplyVoltage);
    ErrorTau errorLeastSquares = runErrorAnalysis(rcModel.tau(), tau.leastSquaresTau);
    ErrorTau errorThreshold = runErrorAnalysis(rcModel.tau(), tau.thresholdTau);
    CSVWriter::adcSamplesWrite("data/adc-ideal-plot.csv", samples);
    CSVWriter::comparisonTauWrite("data/tau-comparison-plot.csv", points);

    std::cout << "Configurations" << "\n";
    std::cout << "------------------------------\n\n";
    std::cout << "R = " << config_.resistance << "\n";
    std::cout << "C = " << config_.capacitance << "\n";
    std::cout << "V = " << config_.supplyVoltage << "\n";
    std::cout << "samplingRate = " << config_.samplingRate << "\n";
    std::cout << "duration = " << config_.duration << "\n\n\n";

    std::cout << "RC Measurement Reference Model\n";
    std::cout << "------------------------------\n\n";
    std::cout << "Theoretical tau: " << rcModel.tau() << " s\n";

    std::cout << "Least squares tau:   " << tau.leastSquaresTau << " s\n";
    std::cout << "Threshold tau:   " << tau.thresholdTau << " s\n";
    std::cout << "Least squares error: " << errorLeastSquares.relError << " %\n";
    std::cout << "Threshold error: " << errorThreshold.relError << " %\n";
}



std::vector<ADCSample> RCMeasurementSimulation::runSamples(const IdealRCModel& rcModel, ADCModel& adcModel) {
    std::vector<ADCSample> samples;
    double timeStep = 1 / config_.samplingRate;
    for (double time = 0; time < config_.duration; time += timeStep) {
        double idealVoltage = rcModel.voltageAt(time);
        ADCSample sample = adcModel.measureADC(time, idealVoltage);
        samples.push_back(sample);
        // std::cout << "Sample " << time << ": " << sample.time << ", " << sample.idealVoltage << ", " << sample.adcVoltage << "\n"; 
    }
    return samples;
}


std::vector<TauComparisonPoint> RCMeasurementSimulation::buildTauComparisonData(
    const std::vector<ADCSample>& samples,
    const EstimatedTau& tau,
    double supplyVoltage
)
{
    std::vector<TauComparisonPoint> comparison;

    if (samples.empty()) {
        throw std::invalid_argument("Samples vector must not be empty.");
    }

    for (const ADCSample& sample : samples) {
        TauComparisonPoint point;

        point.time = sample.time;
        point.idealVoltage = sample.idealVoltage;
        point.adcVoltage = sample.adcVoltage;

        if (tau.thresholdTau == 0) {
            throw std::invalid_argument("Threshold tau is 0");
        }
        point.thresholdTauVoltage = supplyVoltage * (1.0 - std::exp(-sample.time / tau.thresholdTau));

        if (tau.thresholdTau == 0) {
            throw std::invalid_argument("Least Squares tau is 0");
        }
        point.leastSquaresTauVoltage = supplyVoltage * (1.0 - std::exp(-sample.time / tau.leastSquaresTau));

        comparison.push_back(point);
    }

    return comparison;
}



ErrorTau RCMeasurementSimulation::runErrorAnalysis(double referenceTau, double estimatedTau) {
    ErrorTau error;
    double absError = referenceTau - estimatedTau;
    error.absError = absError;
    error.relError = 100 * std::abs(absError) / referenceTau;
    return error;
}
