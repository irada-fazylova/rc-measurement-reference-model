#include "IdealRCModel.hpp"
#include <cmath>

IdealRCModel::IdealRCModel(double resistance, double capacitance, double supplyVoltage) 
    : resistance_(resistance),
      capacitance_(capacitance),
      supplyVoltage_(supplyVoltage)
{}

double IdealRCModel::tau() const
{
    return resistance_*capacitance_;
}

double IdealRCModel::voltageAt(const double& time) const
{
    return supplyVoltage_ * (1.0 - std::exp(-time / tau()));
}
