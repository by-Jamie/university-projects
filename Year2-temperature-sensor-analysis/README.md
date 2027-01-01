# Temperature sensor response in LabVIEW

Which sensor responds first when both are warmed by hand? This LabVIEW experiment compares an LM35 with a 22 kΩ NTC thermistor using two analogue voltage channels.

[Main VI](LabVIEW-SensorResponseComparison.vi) · [LM35 rate of change](Sub-VI/RateOfChangeLM35.vi) · [Thermistor rate of change](Sub-VI/RateofChangeThermistor.vi)

## Run the comparison

1. Connect the LM35 output at J2 pin 1 to one DAQ input. Connect the thermistor in a potential divider and measure its voltage on the second input.
2. Open the main VI in LabVIEW 2018 or later with a compatible DAQ device. Keep the `Sub-VI` folder beside the main VI.
3. Run the VI, let the readings settle, then hold both sensors when prompted. Compare the onset and slope of each voltage trace.

## Interpreting the traces

The first detectable change and the steepest slope describe different parts of the response. The thermistor’s voltage also depends on the divider arrangement. Comparing rates in °C/s would require converting each voltage trace to temperature first.

---

[← All projects](../README.md) · [Jamie O'Connor](https://github.com/by-Jamie)
