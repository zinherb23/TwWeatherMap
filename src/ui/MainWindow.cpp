#include "ui/MainWindow.h"

#include "core/StationModel.h"
#include "core/WeatherService.h"
#include "ui/MapView.h"

#include <QDateTime>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QLabel>
#include <QSortFilterProxyModel>
#include <QSplitter>
#include <QStatusBar>
#include <QTableView>
#include <QTimer>
#include <QToolBar>

namespace {
//four stations
const QStringList kStations = { "陽明山", "臺中", "高雄", "花蓮" };
//refresh information every 30 minutes
const int kRefreshMinutes = 30;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    //create the non-UI objects
    m_weather = new WeatherService(kStations, this);
    m_model = new StationModel(this);

    // set a sorting proxy
    m_sortProxy = new QSortFilterProxyModel(this);
    m_sortProxy->setSourceModel(m_model);
    m_sortProxy->setSortRole(StationModel::SortRole);

    // create the widgets
    buildUi();

    // signals and slots
    connect(m_weather, &WeatherService::observationsReceived, this, &MainWindow::onObservations);
    connect(m_weather, &WeatherService::failed, this, &MainWindow::onFailed);
    connect(m_map, &MapView::stationClicked, this, &MainWindow::selectStation);
    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, &MainWindow::onTableSelectionChanged);

    // a timer in every 30 minutes
    m_refreshTimer = new QTimer(this);
    m_refreshTimer->setInterval(kRefreshMinutes * 60 * 1000);
    connect(m_refreshTimer, &QTimer::timeout, m_weather, &WeatherService::refresh);
    m_refreshTimer->start();

    // show the sample first then refresh
    m_weather->loadOfflineSample();
    m_weather->refresh();
}

void MainWindow::buildUi()
{
    setWindowTitle(tr("Taiwan Weather Map"));
    resize(800, 600);

    // add buttons
    QToolBar *toolbar = addToolBar(tr("Main"));
    toolbar->setMovable(false);
    QAction *refreshAction = toolbar->addAction(tr("Refresh"));
    refreshAction->setShortcut(QKeySequence::Refresh);   // F5
    QAction *quitAction = toolbar->addAction(tr("Quit"));
    quitAction->setShortcut(QKeySequence("Ctrl+Q"));
    connect(refreshAction, &QAction::triggered, m_weather, &WeatherService::refresh);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);

    // left side
    m_map = new MapView(this);

    // right side
    m_table = new QTableView(this);
    m_table->setModel(m_sortProxy);                       // shows table by proxy
    m_table->setSortingEnabled(true);
    m_table->sortByColumn(-1, Qt::AscendingOrder);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->hide();
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // a splitter
    auto *splitter = new QSplitter(this);
    splitter->addWidget(m_map);
    splitter->addWidget(m_table);
    splitter->setSizes({ 500, 300 });
    setCentralWidget(splitter);

    // status bar text
    m_status = new QLabel(tr("Starting…"), this);
    statusBar()->addWidget(m_status);
}

void MainWindow::onObservations(const QList<Observation> &observations, bool offline)
{
    // send the new data to the model and the map
    m_model->setObservations(observations);
    m_map->setmapObservations(observations);

    // put the table's selection back
    if (!m_selected.isEmpty())
        selectStation(m_selected);

    const QString time = QDateTime::currentDateTime().toString("HH:mm:ss");
    if (offline)
        m_status->setText(tr("Showing built-in sample data (%1)").arg(time));
    else
        m_status->setText(tr("Updated %1 stations at %2").arg(observations.size()).arg(time));
}

void MainWindow::onFailed(const QString &message)
{
    // show the old data to report the problem
    m_status->setText(tr("Refresh failed: %1 (showing last data)").arg(message));
}

void MainWindow::selectStation(const QString &stationName)
{
    m_selected = stationName;
    m_map->setSelectedStation(stationName);

    // Find the station's row in the MODEL, then convert it to a row in the
    // PROXY (the table may be sorted, so the row numbers can be different).
    const int modelRow = m_model->rowOfStation(stationName);
    if (modelRow < 0)
        return;
    const QModelIndex proxyIndex = m_sortProxy->mapFromSource(m_model->index(modelRow, 0));
    m_table->selectRow(proxyIndex.row());
}

void MainWindow::onTableSelectionChanged()
{
    const QModelIndexList rows = m_table->selectionModel()->selectedRows();
    if (rows.isEmpty())
        return;

    // The table gives us a PROXY index; convert it back to the MODEL's row.
    const QModelIndex modelIndex = m_sortProxy->mapToSource(rows.first());
    const QString name = m_model->observationAt(modelIndex.row()).stationName;

    m_selected = name;
    m_map->setSelectedStation(name);
}
