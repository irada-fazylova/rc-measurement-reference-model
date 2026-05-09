#pragma once

// Stores all user-defined parameters for the RC measurement simulation.
struct SimulationConfig {
    double resistance;      // Resistance in ohms.
    double capacitance;     // Capacitance in farads.
    double supplyVoltage;   // Supply voltage in volts.
    double samplingRate;    // Number of samples per second.
    double duration;        // Total simulation time in seconds.
    int adcBits;            // ADC resolution in bits.
    double noiseLevel;      // Maximum noise amplitude in volts.
    int randomSeed;         // Seed for reproducible random noise.
};

// Represents one generic time-voltage data point.
struct DataPoint {
    double time;     // Time in seconds.
    double voltage;  // Voltage in volts.
};

// Represents one simulated ADC measurement.
struct ADCSample {
    double time;          // Time in seconds.
    double idealVoltage;  // Ideal RC voltage before noise.
    double noisyVoltage;  // Voltage after adding noise.
    int adcCount;      // Quantized ADC digital value.
    double adcVoltage;    // Voltage reconstructed from ADC count.
};


// Stores tau values estimated by different methods.
struct EstimatedTau {
    double thresholdTau;     // Tau estimated using the 63.2% threshold method.
    double leastSquaresTau;  // Tau estimated using least-squares curve fitting.
};


// Stores estimation error compared to the theoretical tau.
struct ErrorTau {
    double absError;  // Absolute error in seconds.
    double relError;  // Relative error in percent.
};


// Stores data used for comparing tau estimation curves.
struct TauComparisonPoint {
    double time;                    // Time in seconds.
    double idealVoltage;            // Ideal RC voltage at this time.
    double adcVoltage;              // Measured/reconstructed ADC voltage.
    double thresholdTauVoltage;     // Voltage predicted using threshold-based tau.
    double leastSquaresTauVoltage;  // Voltage predicted using least-squares tau.
};