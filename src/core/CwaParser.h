#pragma once

#include "core/Observation.h"

#include <QByteArray>
#include <QList>
#include <QStringList>

// turn the JSON text into observation.
class CwaParser
{
public:
    struct Result
    {
        bool ok = false;               // false = something goes wrong
        QString errorString;
        QList<Observation> observations;
    };

    // keep only the stations data
    static Result parse(const QByteArray &json, const QStringList &wantedNames);

    // Turn s text value into a Reading
    static Reading toReading(const QString &text);
};
