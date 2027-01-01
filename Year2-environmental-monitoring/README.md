# Environmental monitoring system

An Arduino samples temperature, humidity, light and gas sensor output. A Raspberry Pi logs the readings to Google Drive so the dashboard can display trends without a direct connection to the Arduino.

[Project report](EnvironmentalMonitoringSystemESTProjectReport.pdf) · [Firmware](environmental-monitoring.ino) · [CSV logger](DataToGoogleDrive.py) · [Dashboard](SensorDashboard.py)

## Try the dashboard

With Python 3.12, run these commands from this folder.

```bash
python -m pip install -r requirements.txt
python SensorDashboard.py
```

Open [localhost on port 8050](http://127.0.0.1:8050). The default view plots 30 [simulated readings](sample.csv) without hardware or Google credentials. Use `--csv sensor_data.csv` to plot a local log. The dashboard checks for updates once a minute.

## Live monitoring

The Arduino sends timestamped readings over serial at 9600 baud. The MQ135 plot shows raw sensor output, not a calibrated gas concentration.

1. Upload the [Arduino sketch](environmental-monitoring.ino) with DHT and RTClib installed. Close the serial monitor.
2. Enable the Google Drive API and save desktop OAuth credentials in this folder as `credentials.json`.
3. Run `python DataToGoogleDrive.py --serial-port COM4`, replacing `COM4` with the Arduino port, such as `/dev/ttyACM0`. Authorise access. The logger appends readings to `sensor_data.csv` and prints the Drive file ID after uploading.
4. Stop the demo and run `python SensorDashboard.py --file-id YOUR_FILE_ID` in a second terminal using that ID. Use `--port 8051` if port 8050 is busy.

Both scripts use `token.json`. If you used the original pickle cache, sign in again on first use. Keep credentials, tokens and live logs out of Git.

[System architecture](https://github.com/user-attachments/assets/2620b366-df36-4a94-9185-6aaba7b9a749) · [Original dashboard](https://github.com/user-attachments/assets/67397d5d-e181-456b-be03-25a13b383fa6)

**Team** · [Jamie O'Connor](https://github.com/404JayNotFound) · [Cathal O'Regan](https://github.com/oregancathal123) · [Alan O'Connell](https://github.com/Alan64578)

---

[← All projects](../README.md)
