# Ultrasonic radar

A servo sweeps an HC-SR04 ultrasonic sensor through 180°. An Arduino Uno measures the echo time at each angle and sends the results to a Python polar plot.

[Arduino sketch](ultrasonic-radar.ino) · [Python visualiser](RadarVisualizer.py) · [Dependencies](requirements.txt)

## How the scan works

The servo moves in one-degree steps and reverses at each end of the sweep. The sketch transmits valid readings below 200 cm as `angle,distance` pairs at 9600 baud. The visualiser defaults to a 100 cm display radius.

## Run a scan

1. Connect the trigger to D6, echo to D5, servo signal to D7 and indicator LED to D4. The sketch uses a parallel 16×2 LCD with RS, E and D4–D7 on Arduino pins 13, 12, 8, 9, 10 and 11 respectively.
2. Upload the sketch and close the Arduino Serial Monitor.
3. Run `python -m pip install -r requirements.txt`. Change `COM4` in `RadarVisualizer.py` to the Arduino’s serial port if needed.
4. Run `python RadarVisualizer.py`. Press **Q** to quit.

---

[← All projects](../README.md) · [Jamie O'Connor](https://github.com/by-Jamie)
