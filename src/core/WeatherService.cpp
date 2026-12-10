#include "core/WeatherService.h"

#include "core/CwaParser.h"

#include <QFile>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QSettings>
#include <QUrl>
#include <QUrlQuery>

namespace {
const QString kUrl = "https://opendata.cwa.gov.tw/api/v1/rest/datastore/O-A0003-001";

// Read the API key from config.ini
QString apiKey()
{
    QSettings config(TW_CONFIG_FILE, QSettings::IniFormat);
    return config.value("cwa/api_key").toString();
}
}

WeatherService::WeatherService(const QStringList &stations, QObject *parent)
    : QObject(parent)
    , m_network(new QNetworkAccessManager(this))
    , m_stations(stations)
{
}

void WeatherService::refresh()
{
    if (m_reply)
        return;   // a download is already running

    const QString key = apiKey();
    if (key.isEmpty()) {
        emit failed("No API key, showing sample data. See config.example.ini");
        return;
    }

    // encodes the Chinese characters by QUrlQuery and build the URL by QUrl
    QUrlQuery query;
    query.addQueryItem("Authorization", key);
    query.addQueryItem("StationName", m_stations.join(','));

    QUrl url(kUrl);
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setTransferTimeout(15000);   // wait for 15s

    // asynchronous
    m_reply = m_network->get(request);

    connect(m_reply, &QNetworkReply::finished, this, &WeatherService::onFinished);
}

void WeatherService::onFinished()
{
    QNetworkReply *reply = m_reply;
    m_reply = nullptr;

    // delete later
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit failed(reply->errorString());
        return;
    }

    handleJson(reply->readAll(), false);
}

void WeatherService::loadOfflineSample()
{
    QFile file(":/resources/data/sample_observation.json");
    if (!file.open(QIODevice::ReadOnly)) {
        emit failed("The sample data is missing.");
        return;
    }
    handleJson(file.readAll(), true);
}

void WeatherService::handleJson(const QByteArray &json, bool offline)
{
    //qDebug() << "downloaded" << json.size() << "bytes";
    const CwaParser::Result result = CwaParser::parse(json, m_stations);
    if (!result.ok) {
        emit failed(result.errorString);
        return;
    }
    emit observationsReceived(result.observations, offline);
}
