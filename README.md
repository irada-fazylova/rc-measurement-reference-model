# RC Time Constant Simulation

C++ project that simulates an RC charging system together with ADC measurements and time constant estimation.

The project combines:
- analog RC system modeling
- ADC measurement simulation
- parameter estimation algorithms
- error analysis between theoretical and estimated values
- CSV-based data export
- Python visualization tools

The goal of the project is to create a simplified system reference model of an analog measurement system similar to what is used during early-stage embedded and mixed-signal system design.

---

# Project Overview

For an RC circuit, the capacitor charging voltage is described by:

```math
V(t)=V_{supply}\left(1-e^{-t/\tau}\right), \quad \tau = RC
```

where:
- `R` — resistance,
- `C` — capacitance,
- `τ` — RC time constant.

The simulator generates ideal RC voltages, applies measurement imperfections, simulates ADC behavior, and estimates the time constant from sampled data.

---

# Features

## C++ Simulation

- Ideal RC charging model
- ADC sampling simulation
- Gaussian noise model
- Voltage clamping
- ADC quantization
- Voltage reconstruction from ADC counts
- Threshold-based τ estimation
- Least-squares τ estimation
- Error analysis
- CSV export for plotting and analysis
- Configurable simulation parameters
- Basic validation and error handling

 ## Python Visualization

- Automatic plotting of simulation results
- Visualization of ideal RC curves and ADC samples
- Visualization of τ estimation quality
- Comparison between theoretical and estimated behavior

---

# Software Architecture

## Project Structure

```text
rc-measurement-reference-model/
│
├── include/        # header files
├── src/            # C++ source files
├── scripts/        # Python plotting scripts
├── data/           # generated CSV output
├── images/         # generated plots
├── run_all.sh      # automated workflow
├── CMakeLists.txt
└── README.md
```

## Main Components

### `IdealRCModel`

Models the theoretical RC charging curve.

Responsibilities:
- compute capacitor voltage
- provide theoretical τ value

---

### `ADCModel`

Simulates ADC measurements.

Responsibilities:
- add noise
- clamp voltages
- quantize measurements
- reconstruct ADC voltage values

---

### `TauEstimator`

Estimates the RC time constant from sampled data.

Implemented methods:
- threshold-based estimation
- least-squares estimation

---

### `CSVWriter`

Exports simulation results into CSV files.

Generated files can be used for:
- Python plotting
- MATLAB analysis
- spreadsheet tools

---

### `RCMeasurementSimulation`

Main control class that runs the complete simulation.

Responsibilities:
- run complete simulation
- generate samples
- execute estimation algorithms
- print/export results


---

# Simulation Pipeline

The simulation performs the following steps:

1. Generate ideal RC charging voltage
2. Sample voltage at discrete time intervals
3. Add analog noise
4. Simulate ADC quantization
5. Reconstruct measured voltage
6. Estimate τ using two methods:
   - threshold-based estimation
   - least-squares estimation
7. Compare estimated and theoretical values
8. Export results to CSV file
9. Generate Python plots

---

# Example Output

```text
Configurations
------------------------------

R = 10000
C = 0.0001
V = 3.3
samplingRate = 100
duration = 5


RC Measurement Reference Model
------------------------------

Theoretical tau: 1 s
Least squares tau:   1.001 s
Threshold tau:   0.9 s
Least squares error: 0.100198 %
Threshold error: 10 %
```

---

# CSV Output

The simulation generates two CSV files.

The first CSV file contains:
- ideal analog voltages
- measered ADC samples

Example CSV structure:
```
time,idealVoltage,adcVoltage
0,0,0.118433
0.01,0.0328355,0
0.02,0.0653444,0.17644
...
```

The second CSV file is used for tau comparison plots and contains:
- ideal analog RC curve
- measured ADC samples
- RC curve based on the threshold-based tau estimate
- RC curve based on the least-squares tau estimate

Example CSV structure:

```csv
time,idealVoltage,adcVoltage,thresholdTauVoltage,leasrSquaresTauVoltage
0,0,0.118433,0,0
0.01,0.0328355,0,0.0364637,0.0328028
0.02,0.0653444,0.17644,0.0725245,0.0652796
...
```

---

# Python Visualization

The project includes a Python plotting script using:

- `pandas`

- `matplotlib`

The script automatically reads generated CSV files and visualizes:
- ideal RC charging curves
- ADC samples
- threshold-based τ estimation
- least-squares τ estimation

---
# Generated Plots

## RC Charging Curve and ADC Samples

This plot compares:

- the ideal continuous RC charging curve,

- discrete ADC measurement samples.

Purpose:

- visualize sampling behavior
- demonstrate quantization effects
- observe measurement noise
  
Example generated plot:
![RC Charging Curve and ADC Samples Plot](images/adc-samples-plot.png)

---

## RC Time Constant Estimation

This plot compares:

- theoretical RC behavior
- threshold-based estimation
- least-squares estimation

Purpose:

- evaluate estimation accuracy
- compare estimation algorithms
- visualize estimation errors

Example generated plot:
![RC Time Constant Estimation Plot](images/tau-comparison-plot.png)
![RC Time Constant Estimation zoomed Plot](images/tau-comparison-zoomed-plot.png)

# Error Handling

The project includes validation for:
- invalid RC parameters
- zero or negative capacitance/resistance
- invalid ADC resolution
- empty sample vectors
- division-by-zero situations
- invalid configuration values

Exceptions are handled in `main()`.

---

# Technologies

## C++
- C++17
- STL
- `<vector>`
- `<random>`
- `<fstream>`
- `<cmath>`

## Python

- pandas
- matplotlib

---
# Build and Run

The project includes an automation script that performs the full workflow:

1. builds the C++ simulation using CMake  
2. runs the RC measurement reference model  
3. generates CSV output data  
4. executes Python visualization scripts  
5. saves generated plots

## Requirements

- C++17 compatible compiler
- CMake ≥ 3.16
- Python 3
- matplotlib
- pandas

## macOS / Linux

Run:

```bash
chmod +x run_all.sh
./run_all.sh
```

The script automatically:

- configures and builds the C++ project using CMake
- launches the RC simulation executable
- generates simulation CSV data
- executes Python plotting scripts
- saves result figures into the `images/` folder

## Manual Build (Optional)

Configure and build:

```bash
cmake -S . -B build
cmake --build build
```

Run simulation:

```bash
./build/rc_simulation
```

Run plotting script:

```bash
python3 scripts/plot_results.py
```

# Possible Future Improvements


- RC discharging simulation
- Non-ideal ADC modeling
- Monte-Carlo statistical analysis
- Real STM32 measurement import
- Digital signal filtering
- Parameter sweep automation
- Interactive GUI visualization

---

# Educational Purpose

This project demonstrates concepts from:
- analog electronics
- embedded systems
- ADC signal acquisition
- numerical methods
- parameter estimation
- system modeling

It can also serve as a small-scale example of a mixed-signal system reference model for embedded and SoC-related applications.

---

# Author

Irada Fazylova — RWTH Aachen University  
Computer Engineering (CE)