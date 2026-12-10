#include "ui/MapView.h"

#include "core/GeoProjection.h"
#include "ui/StationMarker.h"

#include <QGraphicsPixmapItem>
#include <QWheelEvent>

namespace {
// (x,y,width,height)
const QRectF kTaiwanArea(260.0, 215.0, 530.0, 975.0);
}

MapView::MapView(QWidget *parent)
    : QGraphicsView(parent)
    , m_scene(new QGraphicsScene(this))
{
    setScene(m_scene);

    // load picture
    QGraphicsPixmapItem *map = m_scene->addPixmap(QPixmap(":/resources/images/taiwan.png"));
    map->setTransformationMode(Qt::SmoothTransformation);

    setBackgroundBrush(QColor(14, 20, 28));
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setMinimumSize(400, 300);
}

void MapView::setmapObservations(const QList<Observation> &observations)
{
    // delete all old pins, then create new ones.
    for (StationMarker *marker : m_markers) {
        m_scene->removeItem(marker);
        delete marker;
    }
    m_markers.clear();

    for (const Observation &o : observations) {
        // Convert latitude/longitude to a pixel on the map image.
        const QPointF pos = GeoProjection::toPixel(o.latitude, o.longitude);

        // stations on the west side get their label on the left
        const bool labelOnLeft = pos.x() < 660.0;

        auto *marker = new StationMarker(o, labelOnLeft);
        marker->setPos(pos);
        marker->setSelected(o.stationName == m_selected);
        m_scene->addItem(marker);
        m_markers.append(marker);

        // add the pin's click as signal
        connect(marker, &StationMarker::clicked, this, &MapView::stationClicked);
    }
}

void MapView::setSelectedStation(const QString &stationName)
{
    m_selected = stationName;
    for (StationMarker *marker : m_markers)
        marker->setSelected(marker->stationName() == stationName);
}

void MapView::wheelEvent(QWheelEvent *event)
{
    // Wheel up -> zoom in, wheel down -> zoom out
    const double factor = event->angleDelta().y() > 0 ? 1.15 : 1.0 / 1.15;
    scale(factor, factor);
}

void MapView::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    // make the map fill the view without stretching
    fitInView(kTaiwanArea, Qt::KeepAspectRatio);
}
