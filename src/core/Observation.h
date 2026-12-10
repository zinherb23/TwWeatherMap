#pragma once

#include <QDateTime>
#include <QString>

#include <optional>

// data with unit
struct Reading
{
    std::optional<double> value;

    bool isValid() const { return value.has_value(); }

    QString text(const QString &unit) const
    {
        if (!value)
            return "—";
        return QString::number(*value, 'f', 1) + " " + unit;
    }
};

// the plain data
struct Observation
{
    QString stationName;   // "臺中"
    QString stationId;
    QString county;        // "臺中市"

    double latitude = 0.0;
    double longitude = 0.0;

    Reading temperature;   // °C
    Reading humidity;      // %
    Reading rain;          // mm per hour
    Reading windSpeed;     // m/s

    QDateTime obsTime;     // time
};
