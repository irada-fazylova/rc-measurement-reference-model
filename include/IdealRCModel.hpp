#pragma once

// Ideal RC charging model.
class IdealRCModel {
public:

    IdealRCModel(double resistance, double capacitance, double supplyVoltage);

    // Returns tau = R * C.
    double tau() const;

    // Returns capacitor voltage at given time.
    double voltageAt(const double& time) const;


private:
    double resistance_;
    double capacitance_;
    double supplyVoltage_;
};