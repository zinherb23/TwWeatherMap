#pragma once

#include "core/Observation.h"

#include <QList>
#include <QObject>
#include <QStringList>

class QNetworkAccessManager;
class QNetworkReply;

// Download the data from CWA Open Data.
class WeatherService : public QObject
{
    Q_OBJECT

public:
    explicit WeatherService(const QStringList &stations, QObject *parent = nullptr);

public slots:
    // download fresh data
    void refresh();
    // load the sample data
    void loadOfflineSample();

signals:
    // fresh data is ready
    void observationsReceived(const QList<Observation> &observations, bool offline);
    // something went wrong
    void failed(const QString &message);

private:
    void onFinished();
    void handleJson(const QByteArray &json, bool offline);

    QNetworkAccessManager *m_network = nullptr;
    QNetworkReply *m_reply = nullptr;
    QStringList m_stations;
};
