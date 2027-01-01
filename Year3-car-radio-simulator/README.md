# Car radio simulator

A C# desktop application built with WPF and .NET 8. Tune a simulated radio using a frequency slider, view station information, filter the station list and display results in a bar chart.

[Interface](CarRadioStations/MainWindow.xaml) · [Window logic](CarRadioStations/MainWindow.xaml.cs) · [Station loader](CarRadioStations/StationLoader.cs) · [xUnit tests](CarRadioStations.Tests/)

## Station data

The loader reads station names, travel information, radio text and frequencies from a [text file](CarRadioStations/StationsInformation.txt). It checks that each section has the same number of entries, then indexes stations by base frequency for tuning.

## Run on Windows

Install the .NET 8 SDK and copy the supplied station file to `C:\StationsInfo\StationsInformation.txt`. The loader expects that exact path.

Run these commands from the project folder in PowerShell. They target the application and test projects directly because the supplied solution file is empty.

```powershell
dotnet run --project .\CarRadioStations\CarRadioStations.csproj
dotnet test .\CarRadioStations.Tests\CarRadioStations.Tests.csproj
```

---

[← All projects](../README.md) · [Jamie O'Connor](https://github.com/by-Jamie)
