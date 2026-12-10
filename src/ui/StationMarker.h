#pragma once

#include "core/Observation.h"

#include <QGraphicsObject>

// One station pin: a dot and a label with a name and temperature
//
// use QGraphicsObject to add a signal
//
// override boundingRect() and paint()
class StationMarker : public QGraphicsObject
{
    Q_OBJECT

public:
    explicit StationMarker(const Observation &observation, bool labelOnLeft);

    QString stationName() const { return m_obs.stationName; }
    void setSelected(bool selected);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option,
               QWidget *widget) override;

    // Blue = cold, grey = mild, red = hot.
    static QColor temperatureColor(const Reading &temperature);

signals:
    void clicked(const QString &stationName);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QRectF labelRect() const;

    Observation m_obs;
    bool m_labelOnLeft = false;
    bool m_selected = false;
};
