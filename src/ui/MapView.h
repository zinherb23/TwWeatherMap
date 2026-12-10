#pragma once

#include "core/Observation.h"

#include <QGraphicsView>
#include <QList>

class StationMarker;

// The map: QGraphicsScene and QGraphicsView
class MapView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit MapView(QWidget *parent = nullptr);

    void setmapObservations(const QList<Observation> &observations);
    void setSelectedStation(const QString &stationName);

signals:
    void stationClicked(const QString &stationName);

protected:
    void wheelEvent(QWheelEvent *event) override;    // zoom
    void resizeEvent(QResizeEvent *event) override;  // fit map
private:
    QGraphicsScene *m_scene = nullptr;
    QList<StationMarker *> m_markers;
    QString m_selected;
};
