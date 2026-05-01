#ifndef CHATBOT_H
#define CHATBOT_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QMap>

class ChatBot : public QObject
{
    Q_OBJECT

public:
    explicit ChatBot(QObject* parent = nullptr);
    ~ChatBot() override;

    QString getRecommendation(const QString& cpu, const QString& gpu, int ramGB);
    QString processMessage(const QString& message);

signals:
    void recommendationReady(const QString& response);

private:
    QString matchGameToHardware(const QString& cpu, const QString& gpu, int ramGB);
    QStringList getLowEndGames();
    QStringList getMidRangeGames();
    QStringList getHighEndGames();
    bool canRunGame(const QString& game, const QString& cpu, const QString& gpu, int ramGB);

    QMap<QString, QStringList> gameRequirements;
    void initializeGameDatabase();
};

#endif // CHATBOT_H