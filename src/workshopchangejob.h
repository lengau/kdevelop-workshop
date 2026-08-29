#ifndef WORKSHOPCHANGEJOB_H
#define WORKSHOPCHANGEJOB_H

#include <KJob>
#include <QString>
#include <QTimer>

class WorkshopChangeJob : public KJob
{
    Q_OBJECT
public:
    WorkshopChangeJob(const QString& projectId, const QString& workshopName, const QString& action,
                      QObject* parent = nullptr);

    void start() override;
    void kill();

private Q_SLOTS:
    void onPostFinished(const QJsonDocument& response);
    void onWaitFinished(const QJsonDocument& response);
    void pollWait();

private:
    void startPolling();
    void stopPolling();

    QString m_projectId;
    QString m_workshopName;
    QString m_action;
    QString m_changeId;
    bool m_killed = false;
    QTimer* m_pollTimer;
};

#endif // WORKSHOPCHANGEJOB_H
