#pragma once

#include "core/Observation.h"

#include <QMainWindow>

class QLabel;
class QSortFilterProxyModel;
class QTableView;
class QTimer;
class MapView;
class StationModel;
class WeatherService;

//main window
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onObservations(const QList<Observation> &observations, bool offline);
    void onFailed(const QString &message);
    void selectStation(const QString &stationName);
    void onTableSelectionChanged();

private:
    void buildUi();

    WeatherService *m_weather = nullptr;
    StationModel *m_model = nullptr;
    QSortFilterProxyModel *m_sortProxy = nullptr;
    MapView *m_map = nullptr;
    QTableView *m_table = nullptr;
    QLabel *m_status = nullptr;
    QTimer *m_refreshTimer = nullptr;

    QString m_selected;   // name of the selected station
};
