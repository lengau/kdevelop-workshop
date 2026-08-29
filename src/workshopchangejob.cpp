#include "workshopchangejob.h"
#include "api/workshopapi.h"

#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <KLocalizedString>

WorkshopChangeJob::WorkshopChangeJob(const QString& projectId, const QString& workshopName,
                                     const QString& action, QObject* parent)
    : KJob(parent)
    , m_projectId(projectId)
    , m_workshopName(workshopName)
    , m_action(action)
    , m_pollTimer(new QTimer(this))
{
    m_pollTimer->setInterval(2000);
    connect(m_pollTimer, &QTimer::timeout, this, &WorkshopChangeJob::pollWait);
}

void WorkshopChangeJob::start()
{
    QJsonObject req;
    req.insert(QStringLiteral("names"), QJsonArray{ m_workshopName });
    req.insert(QStringLiteral("action"), m_action);

    WorkshopApi::queryAsync(
        QStringLiteral("/v1/projects/%1/workshops").arg(m_projectId),
        QJsonDocument(req).toJson(QJsonDocument::Compact), QStringLiteral("POST"), this,
        [this](const QJsonDocument& doc) { onPostFinished(doc); });
}

void WorkshopChangeJob::kill()
{
    m_killed = true;
    m_pollTimer->stop();
    setError(1);
    setErrorText(i18n("Operation was cancelled."));
    emitResult();
}

void WorkshopChangeJob::onPostFinished(const QJsonDocument& response)
{
    if (m_killed) {
        emitResult();
        return;
    }

    QString errorMessage;

    if (!response.isEmpty()) {
        QJsonObject respObj = response.object();
        if (respObj.value(QStringLiteral("type")).toString() == QLatin1String("error")) {
            errorMessage = respObj.value(QStringLiteral("result"))
                               .toObject()
                               .value(QStringLiteral("message"))
                               .toString();
        } else {
            m_changeId = respObj.value(QStringLiteral("result"))
                             .toObject()
                             .value(QStringLiteral("id"))
                             .toString();
        }
    } else {
        errorMessage = QStringLiteral("Connection failed or invalid response from workshopd API.");
    }

    if (m_changeId.isEmpty()) {
        if (!errorMessage.isEmpty()
            && (errorMessage.contains(QStringLiteral("not launched"))
                || errorMessage.contains(QStringLiteral("not found")))) {
            emitResult();
            return;
        }
        setError(1);
        setErrorText(errorMessage.isEmpty() ? QStringLiteral("Unknown error") : errorMessage);
        emitResult();
        return;
    }

    startPolling();
}

void WorkshopChangeJob::pollWait()
{
    if (m_killed) {
        m_pollTimer->stop();
        emitResult();
        return;
    }

    WorkshopApi::queryAsync(
        QStringLiteral("/v1/changes/%1/wait").arg(m_changeId), this,
        [this](const QJsonDocument& doc) { onWaitFinished(doc); });
}

void WorkshopChangeJob::onWaitFinished(const QJsonDocument& response)
{
    m_pollTimer->stop();

    if (m_killed) {
        emitResult();
        return;
    }

    if (!response.isEmpty()) {
        QJsonObject waitResult = response.object().value(QStringLiteral("result")).toObject();
        QString changeStatus = waitResult.value(QStringLiteral("status")).toString();
        if (changeStatus == QLatin1String("Error")) {
            QString err = waitResult.value(QStringLiteral("err")).toString();
            setError(1);
            setErrorText(err.isEmpty() ? QStringLiteral("Unknown daemon error during transition.")
                                           : err);
            emitResult();
            return;
        }
        if (changeStatus == QLatin1String("starting")
            || changeStatus == QLatin1String("stopping")
            || changeStatus == QLatin1String("launching")) {
            m_pollTimer->start();
            return;
        }
    } else {
        setError(1);
        setErrorText(QStringLiteral("Timed out waiting for change to complete."));
        emitResult();
        return;
    }

    emitResult();
}

void WorkshopChangeJob::startPolling()
{
    m_pollTimer->start();
}

void WorkshopChangeJob::stopPolling()
{
    m_pollTimer->stop();
}