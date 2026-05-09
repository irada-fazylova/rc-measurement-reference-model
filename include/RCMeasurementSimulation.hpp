
#pragma once
#include "DataTypes.hpp"
#include "IdealRCModel.hpp"
#include "ADCModel.hpp"
#include "TauEstimator.hpp"
#include <vector>

// Coordinates the full RC measurement simulation.
class RCMeasurementSimulation {
public:
    // Creates a simulation using the given configuration. 
    RCMeasurementSimulation(const SimulationConfig& config);

    // Runs the full simulation: ideal model, ADC sampling, tau estimation and error analysis.
    void run();
    

private:
    // Checks whether the simulation configuration is physically and numerically valid.
    void validateConfig() const;

    // Generates ADC samples from the ideal RC model.
    std::vector<ADCSample> runSamples(const IdealRCModel& rcModel, ADCModel& adcModel);

    // Builds comparison data between the ideal RC curve and measured ADC samples.
    std::vector<TauComparisonPoint> buildTauComparisonData(const std::vector<ADCSample>& samples, const EstimatedTau& tau, double supplyVoltage);

    // Calculates estimation errors compared to the theoretical reference tau.
    ErrorTau runErrorAnalysis(double referenceTau, double estimatedTau);
    
    
    SimulationConfig config_;

};