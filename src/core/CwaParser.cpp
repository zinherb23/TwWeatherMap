#include "core/CwaParser.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <cmath>

// example:
//
// { "StationName": "臺中",
//   "StationId": "467490",
//   "ObsTime": { "DateTime": "2026-09-07T21:20:00+08:00" },
//   "GeoInfo": {
//       "CountyName": "臺中市",
//       "Coordinates": [ { "CoordinateName": "TWD67", ... },
//                        { "CoordinateName": "WGS84",
//                          "StationLatitude": "24.145736",
//                          "StationLongitude": "120.684075" } ] },
//   "WeatherElement": {
//       "AirTemperature": "26.0",
//       "RelativeHumidity": "75",
//       "WindSpeed": "1.1",
//       "Now": { "Precipitation": "0.0" } } }
//

Reading CwaParser::toReading(const QString &text)
{
    bool ok = false;
    const double v = text.trimmed().toDouble(&ok);
    if (!ok)
        return Reading{};   // empty or not a number -> no value

    // -99 and -990 are "no data"
    // tolerance for floating-point numbers
    if (std::abs(v - (-99.0)) < 0.001 || std::abs(v - (-990.0)) < 0.001)
        return Reading{};

    return Reading{ v };
}

namespace {

// Turn a JSON object into an Observation
bool readStation(const QJsonObject &s, Observation *o)
{
    o->stationName = s.value("StationName").toString();
    o->stationId = s.value("StationId").toString();

    const QJsonObject geo = s.value("GeoInfo").toObject();
    o->county = geo.value("CountyName").toString();

    // two coordinate systems: pick WGS84
    bool found = false;
    const QJsonArray coords = geo.value("Coordinates").toArray();
    for (const QJsonValue &c : coords) {
        const QJsonObject coord = c.toObject();
        if (coord.value("CoordinateName").toString() == "WGS84") {
            o->latitude = coord.value("StationLatitude").toString().toDouble();
            o->longitude = coord.value("StationLongitude").toString().toDouble();
            found = true;
        }
    }
    if (!found)
        return false;

    const QJsonObject we = s.value("WeatherElement").toObject();
    o->temperature = CwaParser::toReading(we.value("AirTemperature").toString());
    o->humidity    = CwaParser::toReading(we.value("RelativeHumidity").toString());
    o->windSpeed   = CwaParser::toReading(we.value("WindSpeed").toString());
    o->rain = CwaParser::toReading(
        we.value("Now").toObject().value("Precipitation").toString());

    const QString time = s.value("ObsTime").toObject().value("DateTime").toString();
    o->obsTime = QDateTime::fromString(time, Qt::ISODate);
    return true;
}

} // namespace

CwaParser::Result CwaParser::parse(const QByteArray &json, const QStringList &wantedNames)
{
    Result result;

    // a valid JSON or not
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        result.errorString = "Invalid JSON: " + error.errorString();
        return result;
    }

    // a valid JSON or not (CWA's own)
    const QJsonObject root = doc.object();
    if (root.value("success").toString() != "true") {
        result.errorString = "The API reported an error (success=" +
                             root.value("success").toString() + ")";
        return result;
    }

    // read every station into a list.
    QList<Observation> all;
    const QJsonArray stations = root.value("records").toObject().value("Station").toArray();
    for (const QJsonValue &v : stations) {
        Observation o;
        if (readStation(v.toObject(), &o))
            all.append(std::move(o));
    }

    // keep the stations we want
    for (const QString &name : wantedNames) {
        for (const Observation &o : all) {
            if (o.stationName == name) {
                result.observations.append(o);
                break;
            }
        }
    }

    if (result.observations.isEmpty()) {
        result.errorString = "None of the wanted stations were in the data";
        return result;
    }

    result.ok = true;
    return result;
}
