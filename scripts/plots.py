import pandas as pd
import matplotlib.pyplot as plt

dataPlot1 = pd.read_csv("data/adc-ideal-plot.csv")

plt.figure()
plt.plot(dataPlot1["time"], dataPlot1["idealVoltage"], label="Ideal RC voltage", color="green")
plt.scatter(dataPlot1["time"], dataPlot1["adcVoltage"], label="ADC voltage", s=5, color="blue")

plt.xlabel("Time [s]")
plt.ylabel("Voltage [V]")
plt.title("RC Charging Curve and ADC Samples")
plt.legend()
plt.grid(True)


dataPlot2 = pd.read_csv("data/tau-comparison-plot.csv")
plt.figure()
plt.plot(dataPlot2["time"], dataPlot2["thresholdTauVoltage"], label="Threshold fit")
plt.plot(dataPlot2["time"], dataPlot2["leasrSquaresTauVoltage"], label="Least-squares fit")
plt.plot(dataPlot2["time"], dataPlot2["idealVoltage"], label="Ideal RC curve")
plt.scatter(dataPlot2["time"], dataPlot2["adcVoltage"], label="ADC samples", s=5, color = "grey")

plt.xlabel("Time [s]")
plt.ylabel("Voltage [V]")
plt.title("RC Time Constant Estimation")
plt.legend()
plt.grid(True)


plt.show()