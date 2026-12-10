#pragma once

#include "core/Observation.h"

#include <QAbstractTableModel>
#include <QList>

// model in model/view
class StationModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit StationModel(QObject *parent = nullptr);

    enum Column { Station, Temperature, Humidity, Rain, Time, ColumnCount };

    // an extra role to give raw number
    static constexpr int SortRole = Qt::UserRole;

    // replace all rows with new data.
    void setObservations(const QList<Observation> &observations);

    const Observation &observationAt(int row) const { return m_rows.at(row); }

    int rowOfStation(const QString &stationName) const;   // -1 if not found

    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    // basic functions for every table model
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;


private:
    QList<Observation> m_rows;
};
