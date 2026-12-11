# Taiwan Weather Map

A Qt 6 Widgets desktop app. It downloads live weather data from the
Central Weather Administration (CWA) and shows four stations — 陽明山, 臺中,
高雄, 花蓮 — as pins on a map of Taiwan and in a sortable table.

## Features

- Downloads data from CWA Open Data (dataset `O-A0003-001`)
- Converts each station's latitude/longitude into a position on the map
- Pin colour shows temperature: blue < 18 °C, grey 18–26 °C, red ≥ 26 °C
- Table with temperature, humidity, rain and time; click a header to sort
- Click a pin or a table row: both stay in sync
- Refreshes automatically every 30 minutes, or press "Refresh" or F5
- Starts with sample data, so the window is never empty


## Build and run

Need Qt 6.4+ and CMake 3.21+.

**Qt Creator:** 
Build: Clear CMake Configuration, then Build: Run CMake.

**Command line:**

```bash
cmake -S . -B build
cmake --build build
./build/tw_weather_map
```

## Code layout

```
src/
  main.cpp                 creates the app, sets the dark theme, shows the window
  core/                    no widgets here, so it can be unit tested
    Observation.h          the data: Reading (a number that may be missing) and Observation
    GeoProjection.*        latitude/longitude -> pixel on the map
    CwaParser.*            JSON text -> list of Observation
    WeatherService.*       downloads the JSON (QNetworkAccessManager)
    StationModel.*         table model (QAbstractTableModel)
  ui/
    MainWindow.*           toolbar, splitter, table, status bar, timer; connects everything
    MapView.*              the map (QGraphicsView + QGraphicsScene)
    StationMarker.*        one pin (QGraphicsObject with custom paint)
resources/                 map picture and sample JSON (compiled into the .exe)
```

## Data flow:

```
Refresh button ─► WeatherService::refresh() ─► (download runs in background)
                                                       │
                     WeatherService::onFinished() ◄────┘
                                │
                         CwaParser::parse()
                                │
              signal observationsReceived(list)
                                │
                     MainWindow::onObservations()
                       ├─► StationModel  ─► table
                       └─► MapView       ─► pins
```

## Data source

CWA Open Data, <https://opendata.cwa.gov.tw/>.

