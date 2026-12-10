# Study guide: understand this project in 3 days

The project has about 1,200 lines, including many comments and the tests.
Every line uses one of the 12 Qt ideas below. Learn them in this order and you can explain the whole app.

**Rule for every day:** read the code, then **change something and run it**.
Breaking code and fixing it teaches you more than reading it.

---

## The 12 ideas — where to find them

| # | Qt idea | File | Explain it in one sentence |
|---|---|---|---|
| 1 | CMake + Qt | `CMakeLists.txt` | `find_package` finds Qt; `qt_standard_project_setup()` turns on moc, which Qt needs for signals and slots. |
| 2 | QApplication + event loop | `main.cpp` | `app.exec()` waits for events (clicks, timers, network replies) and calls my code when one happens. |
| 3 | Parent/child ownership | every `new X(this)` | When a parent QObject is deleted, it deletes its children, so I rarely write `delete`. |
| 4 | Signals and slots | `MainWindow` constructor | `connect(sender, &Sender::signal, receiver, &Receiver::slot)`: when the signal is emitted, the slot is called. |
| 5 | QMainWindow, layouts | `MainWindow::buildUi` | Toolbar, central widget (a `QSplitter` with map and table), and status bar. |
| 6 | QTimer | `MainWindow` constructor | Emits `timeout` every 10 minutes; I connect it to `refresh`. |
| 7 | Async networking | `WeatherService.cpp` | `get()` returns immediately; the `finished` signal tells me when the download is done, so the window never freezes. |
| 8 | JSON | `CwaParser.cpp` | `QJsonDocument` → `QJsonObject` → `QJsonArray`. All numbers in this API are strings. |
| 9 | Missing data with `std::optional` | `Observation.h`, `CwaParser::toReading` | The API sends −99 for "no data"; I store "nothing" instead, so the app never shows −99 °C. |
| 10 | Model/View | `StationModel.*` | The model holds data and answers `rowCount`, `columnCount`, `data`, `headerData`; the view only draws. |
| 11 | Sorting with a proxy | `MainWindow` constructor | `QSortFilterProxyModel` sorts without changing the model. It sorts by `SortRole` (raw numbers), not by text. |
| 12 | Graphics View | `MapView.*`, `StationMarker.*` | The scene holds the map picture and the pins; each pin draws itself in `paint()` and reports clicks. |

Bonus (small, easy to explain): **Qt Resources** (`:/` paths, the map and
sample JSON are inside the .exe) and **QtTest** (`tests/`).

---

## Day 1 — The basics: build, run, signals and slots

Ideas 1–6.

1. **Build and run.** Run the tests too (in Qt Creator: Tools ▸ Tests, or
   `ctest`). Click everything: pins, rows, column headers, Refresh.
2. **Read `main.cpp`** (short). Change a colour in the palette and run it.
3. **Read `MainWindow.cpp` top to bottom.** The constructor has 4 numbered
   steps. Find every `connect(...)` and say out loud: *"when ___ happens, ___ is called."*
4. **Exercise:** change `kRefreshMinutes` to 1 and watch the status bar time change.
   Put it back to 10.
5. **Exercise:** add a second toolbar button "Quit" that closes the window.
   Hint: `toolbar->addAction(tr("Quit"))` and connect `&QAction::triggered`
   to `this, &QWidget::close`.
6. **Learn to say it:** *"What happens when I click a pin?"*
   → `StationMarker::mousePressEvent` emits `clicked` → `MapView` forwards it as
   `stationClicked` → `MainWindow::selectStation` highlights the pin and selects the table row.

## Day 2 — Data: network, JSON, model

Ideas 7–11.

1. **Read `Observation.h`, then `CwaParser.cpp`.** Open
   `resources/data/sample_observation.json` next to it and match each JSON
   field to the line of code that reads it.
2. **Break it on purpose:** in `toReading`, delete the `-99` check. Run
   `tst_cwaparser` and watch it fail. Undo.
3. **Read `WeatherService.cpp`.** Turn off your Wi-Fi, press Refresh, and read
   the status bar. Turn Wi-Fi back on.
4. **Read `StationModel.cpp`.**
5. **Main exercise — add a "Wind" column.** Wind speed is already parsed
   (`Observation::windSpeed`) but not shown. You only need to change
   `StationModel`:
   - add `Wind` to the `Column` enum (before `ColumnCount`)
   - add a `case Wind:` in `data()` for DisplayRole (`o.windSpeed.text("m/s")`) and for SortRole
   - add a `case Wind:` in `headerData()`

   The table updates without touching `MainWindow`. **This is the best thing to
   show in the interview**: it proves you understand Model/View.
6. **Exercise:** click the Temp. header to sort. Then in `MainWindow`, remove
   `setSortRole(StationModel::SortRole)`. Sorting now compares text. Put it back.

## Day 3 — The map, then practise talking

Idea 12, then rehearsal.

1. **Read `GeoProjection.h/.cpp`.** Understand the two formulas. Run
   `tst_geoprojection`.
2. **Read `MapView.cpp`, then `StationMarker.cpp`.** In `paint()` the 4
   numbered steps draw ring, dot, label box, text.
3. **Exercise:** change the colour rule in `temperatureColor` (e.g. add a
   4th colour for ≥ 30 °C). Run and look.
4. **Exercise:** change one station in `kStations` (in `MainWindow.cpp`) to
   `"臺北"` and check that the pin lands on Taipei.
5. **Rehearse the questions below out loud** until the answers feel boring.
6. **Prepare your demo** (2 minutes): start app → point at pins and colours →
   click a pin → sort the table → press Refresh → show the Wind column you added
   → show the tests passing.

---

## Interview questions and simple answers

**"Walk me through what happens when I press Refresh."**
The button's `triggered` signal calls `WeatherService::refresh()`. It builds the
URL with `QUrlQuery` and calls `get()`, which returns immediately. When the
download finishes, the reply's `finished` signal calls `onFinished()`. That
passes the JSON to `CwaParser`, then emits `observationsReceived`.
`MainWindow` gives the list to the model (the table updates) and to the map
(the pins are redrawn).

**"Why doesn't the window freeze during the download?"**
Because nothing waits for it. `QNetworkAccessManager` is asynchronous: it
works in the background and tells me with a signal when it's done. So I don't
need a thread.

**"What is a signal and slot?"**
A signal is a message an object sends ("I was clicked"). A slot is a function.
`connect` links them, so when the signal is emitted, the slot runs. The
sender doesn't need to know who is listening.

**"Why use a model instead of `QTableWidget`?"**
The model keeps the data in one place, and the view only displays it. To add
a column I changed only the model (show the Wind column). With a proxy I also
got sorting without changing the data.

**"Why does sorting use a special role?"**
The display text is `"9.0 °C"`. Sorting text compares characters, so
`"28.1"` would come before `"9.0"`. `SortRole` returns the raw number, so it
sorts correctly.

**"How do you handle missing data?"**
CWA sends −99 or −990 when there is no reading. My parser turns those into an
empty `std::optional`. The table shows "—" and the pin turns dark grey,
instead of showing −99 °C. There is a unit test for this.

**"What if there is no internet?"**
At start-up the app loads sample JSON compiled into the .exe, so the window
is never empty. If a refresh fails, the status bar shows the error and the
last data stays on screen.

**"How did you put the stations on the map?"**
The map picture is a simple equirectangular map, so pixel x is a straight-line
function of longitude, and y of latitude. The numbers were measured from the
picture, and a unit test checks that stations land in the right place.

**"How did you test it?"**
The non-UI code is in a separate library (`twcore`) with no widgets, so I can
test the parser and the projection with QtTest, without opening a window.

**"Who deletes all the objects you create with `new`?"**
Qt's parent/child system. Objects created with `this` as parent are deleted
when the window is deleted. The pins are owned by the scene. The network reply
I delete with `deleteLater()`, because I'm still inside its signal when I'm done with it.

**"What would you add next?"**
Save each refresh to a SQLite database and draw a 24-hour temperature chart
(Qt Charts). The database write would block, so I'd move it to a worker thread
with `moveToThread`. Also: automatic retry when the network fails, more
stations, and a Chinese translation with Qt Linguist.

**"Did you write this yourself?"**
Answer honestly. A good answer: *"I started from a larger example project,
simplified it to the parts I understand, and then added the Wind column myself."*
Then show it.

---

## Words to know

| Word | Meaning |
|---|---|
| **moc** | Qt's tool that generates extra code for classes with `Q_OBJECT` (needed for signals/slots) |
| **event loop** | `app.exec()`: waits for events and calls your code |
| **slot** | an ordinary function that can be connected to a signal |
| **emit** | send a signal |
| **role** | which kind of data the view asks the model for (text to show, alignment, sort value…) |
| **proxy model** | a model that sits between the real model and the view, e.g. to sort |
| **scene / view** | scene = the items; view = the widget that shows (and zooms) them |
| **asynchronous** | starts now, finishes later, and tells you with a signal |
| **resource** (`:/`) | a file compiled into the .exe |
