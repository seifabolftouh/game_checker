#ifndef CHATDIALOG_H
#define CHATDIALOG_H

#include <QDialog>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QMap>

class ChatDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ChatDialog(const QString& cpu, const QString& gpu, int ram, QWidget* parent = nullptr);
    ~ChatDialog() override;

private slots:
    void onSendMessage();
    void onNetworkReply();

private:
    void setupUI();
    void appendMessage(const QString& sender, const QString& message, bool isHtml = false);
    QString processWithAI(const QString& prompt);
    QString getFallbackResponse(const QString& question) const;
    QString getGameCompatibilityResponse() const;
    QString getGameRecommendations() const;
    QString getSpecificGameResponse(const QString& game) const;

    QTextEdit* chatDisplay;
    QLineEdit* chatInput;
    QPushButton* sendButton;
    QNetworkAccessManager* networkManager;
    QString lastUserMessage;
    
    QString currentCPU;
    QString currentGPU;
    int currentRAM;
    
    static const QString API_KEY;
    static const QString API_URL;
};

#endif // CHATDIALOG_H