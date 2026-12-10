#include "core/GeoProjection.h"

QPointF GeoProjection::toPixel(double latitude, double longitude)
{
    const double x = kRefX + (longitude - kRefLongitude) * kPxPerLon;
    const double y = kRefY + (kRefLatitude - latitude) * kPxPerLat;
    return QPointF(x, y);
}

QPointF GeoProjection::toLatLon(const QPointF &pixel)
{
    const double longitude = kRefLongitude + (pixel.x() - kRefX) / kPxPerLon;
    const double latitude = kRefLatitude - (pixel.y() - kRefY) / kPxPerLat;
    return QPointF(latitude, longitude);
}
