#include "ui/StationMarker.h"

#include <QCursor>
#include <QPainter>

namespace {
const double kDotRadius = 7.0;
const double kLabelWidth = 82.0;
const double kLabelHeight = 38.0;
}

StationMarker::StationMarker(const Observation &observation, bool labelOnLeft)
    : m_obs(observation)
    , m_labelOnLeft(labelOnLeft)
{
    // Keep the pin the same size on screen
    setFlag(QGraphicsItem::ItemIgnoresTransformations, true);

    setCursor(QCursor(Qt::PointingHandCursor));
    setToolTip(m_obs.stationName + " · " + m_obs.county);
    // draw above the map image
    setZValue(10);
}

QColor StationMarker::temperatureColor(const Reading &temperature)
{
    if (!temperature.isValid())
        return QColor(90, 90, 90);        // no data: dark grey

    const double t = *temperature.value;
    if (t < 18.0)
        return QColor(57, 135, 229);      // cold: blue
    if (t < 26.0)
        return QColor(130, 140, 150);     // mild: grey
    return QColor(230, 103, 103);         // hot: red
}

void StationMarker::setSelected(bool selected)
{
    m_selected = selected;
    update();   // ask Qt to call paint()
}

// label sits beside (0, 0)
QRectF StationMarker::labelRect() const
{
    const double gap = kDotRadius + 6.0;
    const double x = m_labelOnLeft ? -gap - kLabelWidth : gap;
    return QRectF(x, -kLabelHeight / 2, kLabelWidth, kLabelHeight);
}

// a dot and a label in a rectangle
QRectF StationMarker::boundingRect() const
{
    const double r = kDotRadius + 6.0;
    QRectF dotArea(-r , -r, 2*r, 2*r);
    return dotArea.united(labelRect());
}

void StationMarker::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);

    // a selection ring
    if (m_selected) {
        painter->setPen(QPen(QColor(57, 135, 229), 2.0));
        painter->setBrush(Qt::NoBrush);
        painter->drawEllipse(QPointF(0, 0), kDotRadius + 4, kDotRadius + 4);
    }

    // a colored dot
    painter->setPen(QPen(QColor(26, 33, 42), 2.0));
    painter->setBrush(temperatureColor(m_obs.temperature));
    painter->drawEllipse(QPointF(0, 0), kDotRadius, kDotRadius);

    // a label background
    const QRectF label = labelRect();
    painter->setPen(Qt::NoPen);
    painter->setBrush(QColor(26, 33, 42, 230));
    painter->drawRoundedRect(label, 5, 5);

    // a label: name and temperature
    const QRectF top(label.x(), label.y() + 2, label.width(), label.height() / 2);
    const QRectF bottom(label.x(), label.center().y(), label.width(), label.height() / 2 - 2);

    QFont font = painter->font();
    font.setPointSizeF(9.0);
    font.setBold(true);
    painter->setFont(font);
    painter->setPen(QColor(230, 236, 242));
    painter->drawText(top, Qt::AlignCenter, m_obs.stationName);

    font.setBold(false);
    painter->setFont(font);
    painter->drawText(bottom, Qt::AlignCenter, m_obs.temperature.text("°C"));
}

void StationMarker::mousePressEvent(QGraphicsSceneMouseEvent *)
{
    emit clicked(m_obs.stationName);
}
