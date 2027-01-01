"""View simulated readings, a local log or the logger's Google Drive file."""
import argparse
import io
from pathlib import Path

import pandas as pd
import plotly.express as px
from dash import Dash, Input, Output, dcc, html, no_update

DEMO = Path(__file__).with_name("sample.csv")
CHANNELS = {
    "Temperature (°C)": "Temperature (°C)",
    "Humidity (%)": "Humidity (%)",
    "Light Level (%)": "Light level (%)",
    "Gas Concentration (MQ135)": "MQ135 raw reading",
}


def load_data(source):
    data = pd.read_csv(source, encoding="utf-8-sig")
    if "Temperature (°C)" not in data:
        data.rename(columns={"Temperature (C)": "Temperature (°C)"}, inplace=True)
    missing = {"Timestamp", *CHANNELS} - set(data)
    if missing:
        raise ValueError("Missing columns: " + ", ".join(sorted(missing)))
    data["Timestamp"] = pd.to_datetime(data["Timestamp"], errors="coerce")
    for column in CHANNELS:
        data[column] = pd.to_numeric(data[column], errors="coerce")
    data = data.dropna(subset=["Timestamp", *CHANNELS])
    if data.empty:
        raise ValueError("No complete readings yet.")
    return data.sort_values("Timestamp")


def drive_reader(file_id):
    from DataToGoogleDrive import authenticate_google_drive

    service = authenticate_google_drive()

    def read():
        # Keep the logger's local CSV separate from the downloaded snapshot.
        content = service.files().get_media(fileId=file_id).execute()
        return load_data(io.BytesIO(content))

    return read


def create_app(read, source_name):
    app = Dash(__name__, title="Environmental monitoring")
    grid = {"display": "grid", "gridTemplateColumns": "repeat(auto-fit, minmax(min(100%, 440px), 1fr))"}
    app.layout = html.Main([
        html.H1("Environmental monitoring"),
        html.P(source_name, style={"color": "#006e70", "fontWeight": "bold"}),
        html.Div(id="status", role="status"),
        dcc.Interval(id="refresh", interval=60000, n_intervals=0),
        html.Div([dcc.Graph(id=f"graph-{i}", responsive=True) for i in range(4)], style=grid),
    ], style={"maxWidth": "1200px", "margin": "auto", "padding": "1rem",
              "fontFamily": "system-ui, sans-serif", "color": "#16364a"})

    @app.callback([Output("status", "children")] +
                  [Output(f"graph-{i}", "figure") for i in range(4)],
                  Input("refresh", "n_intervals"))
    def refresh(_):
        try:
            data = read()
        except Exception as exc:
            # Preserve the last successful plots during a failed refresh.
            app.logger.warning("Refresh failed (%s)", type(exc).__name__)
            return ["Refresh failed. Check the source and CSV headers. Retrying in one minute."] + [no_update] * 4

        figures = []
        for column, title in CHANNELS.items():
            fig = px.line(data, x="Timestamp", y=column, title=title,
                          markers=len(data) < 40, template="plotly_white",
                          color_discrete_sequence=["#007d80"])
            fig.update_layout(xaxis_title=None, yaxis_title=None, margin=dict(l=50, r=20, b=55))
            figures.append(fig)
        return [f"{len(data)} readings · Latest sample {data['Timestamp'].iloc[-1]}"] + figures

    return app


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    source = parser.add_mutually_exclusive_group()
    source.add_argument("--file-id", help="Google Drive CSV file ID")
    source.add_argument("--csv", type=Path, help="Local CSV log")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=8050)
    args = parser.parse_args()
    if args.file_id:
        app = create_app(drive_reader(args.file_id), "Google Drive · refreshes every minute")
    elif args.csv:
        if not args.csv.is_file():
            parser.error("CSV file not found")
        app = create_app(lambda: load_data(args.csv), args.csv.name + " · refreshes every minute")
    else:
        app = create_app(lambda: load_data(DEMO), "Demo · simulated readings")
    app.run(host=args.host, port=args.port, debug=False, threaded=False)
