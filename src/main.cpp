#include <stdexcept>
#include <iostream>

#include "RCMeasurementSimulation.hpp"
#include "IdealRCModel.hpp"
#include "ADCModel.hpp"
#include "TauEstimator.hpp"
#include "DataTypes.hpp"

int main() {
    try {
        SimulationConfig config;

        config.resistance = 10000.0;
        config.capacitance = 100e-6;
        config.supplyVoltage = 3.3;
        config.samplingRate = 10.0;
        config.duration = 5.0;
        config.adcBits = 12;
        config.noiseLevel = 0.1;
        config.randomSeed = 50;

        RCMeasurementSimulation simulation(config);
        simulation.run();
    } 
    catch (const std::exception& error) {

        std::cerr << "Error: " << error.what() << std::endl;
        return 1;

    }
    return 0;
}