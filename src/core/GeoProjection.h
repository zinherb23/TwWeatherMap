#pragma once

#include <QPointF>

// convert latitude/longitude into a pixel position on a 1000 x 1000 map

class GeoProjection
{
public:
    // reference points
    static constexpr double kRefLatitude  = 25.300;
    static constexpr double kRefLongitude = 120.035;
    static constexpr double kRefX = 480.5;
    static constexpr double kRefY = 261.0;

    // pixel per latitude/longitude
    static constexpr double kPxPerLat = 202.25;
    static constexpr double kPxPerLon = 183.00;

    static constexpr double kImageSize = 1000.0;

    // latitude/longitude -> pixel
    static QPointF toPixel(double latitude, double longitude);

    // pixel -> latitude/longitude
    static QPointF toLatLon(const QPointF &pixel);
};
