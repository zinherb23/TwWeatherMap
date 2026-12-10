#include "core/StationModel.h"

StationModel::StationModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void StationModel::setObservations(const QList<Observation> &observations)
{
    // announce a whole change
    beginResetModel();
    m_rows = observations;
    endResetModel();
}

int StationModel::rowOfStation(const QString &stationName) const
{
    for (int i = 0; i < m_rows.size(); ++i) {
        if (m_rows[i].stationName == stationName)
            return i;
    }
    return -1;
}

int StationModel::rowCount(const QModelIndex &parent) const
{
    // a table has no child rows, so for any valid parent the answer is 0.
    return parent.isValid() ? 0 : m_rows.size();
}

int StationModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : ColumnCount;
}

QVariant StationModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    const Observation &o = m_rows.at(index.row());

    // display role
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case Station:     return o.stationName;
        case Temperature: return o.temperature.text("°C");
        case Humidity:    return o.humidity.text("%");
        case Rain:        return o.rain.text("mm");
        case Time:        return o.obsTime.toString("HH:mm");
        }
    }

    // sorting role
    if (role == SortRole) {
        switch (index.column()) {
        case Station:     return o.stationName;
        case Temperature: return o.temperature.isValid() ? QVariant(*o.temperature.value) : QVariant();
        case Humidity:    return o.humidity.isValid() ? QVariant(*o.humidity.value) : QVariant();
        case Rain:        return o.rain.isValid() ? QVariant(*o.rain.value) : QVariant();
        case Time:        return o.obsTime;
        }
    }

    // alignment role for text
    if (role == Qt::TextAlignmentRole && index.column() != Station)
        return int(Qt::AlignRight | Qt::AlignVCenter);

    return QVariant();   // default
}

QVariant StationModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (orientation != Qt::Horizontal || role != Qt::DisplayRole)
        return QVariant();

    switch (section) {
    case Station:     return tr("Station");
    case Temperature: return tr("Temp.");
    case Humidity:    return tr("Humidity");
    case Rain:        return tr("Rain");
    case Time:        return tr("Time");
    }
    return QVariant();
}
