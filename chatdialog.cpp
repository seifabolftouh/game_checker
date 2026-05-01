#include "chatdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QScrollBar>
#include <QDebug>

// Google Gemini API Configuration
const QString ChatDialog::API_KEY = "AIzaSyBcm9l1u0zM_ACLMNfslXM3eU0d_Tvg3HI";
const QString ChatDialog::API_URL = "https://generativelanguage.googleapis.com/v1beta/models/gemini-2.0-flash:generateContent";

ChatDialog::ChatDialog(const QString& cpu, const QString& gpu, int ram, QWidget* parent)
    : QDialog(parent)
    , currentCPU(cpu)
    , currentGPU(gpu)
    , currentRAM(ram)
    , networkManager(new QNetworkAccessManager(this))
{
    setupUI();
}

ChatDialog::~ChatDialog()
{
}

void ChatDialog::setupUI()
{
    setWindowTitle("🤖 Game Recommender Bot");
    setMinimumSize(450, 550);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(0);
    
    // Header with gradient
    QLabel* header = new QLabel("🎮  Game Recommender Bot");
    header->setStyleSheet("QLabel { "
                          "font-size: 18px; font-weight: bold; "
                          "padding: 15px; background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #0e639c, stop:1 #1a8ad4); "
                          "color: white; border: none; }");
    header->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(header);
    
    // Current specs display
    QString specsInfo = QString("📋 Your PC: %1 | %2 | %3 GB RAM")
        .arg(currentCPU).arg(currentGPU).arg(currentRAM);
    QLabel* specsLabel = new QLabel(specsInfo);
    specsLabel->setStyleSheet("color: #888; font-size: 12px; padding: 8px; background: #2d2d30;");
    specsLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(specsLabel);
    
    // Chat display
    chatDisplay = new QTextEdit(this);
    chatDisplay->setReadOnly(true);
    chatDisplay->setStyleSheet("QTextEdit { background: #1e1e1e; color: #ddd; "
                               "border: none; font-size: 13px; padding: 10px; }");
    mainLayout->addWidget(chatDisplay, 1);
    
    // Welcome message with hardware context
    QString welcomeMsg = QString(
        "<div style='margin: 10px;'>"
        "<span style='color: #4ec9b0; font-weight: bold;'>🤖 Bot:</span><br><br>"
        "<b>Hello! I'm your AI Game Recommender!</b><br><br>"
        "I can answer questions about what games your PC can run based on:<br>"
        "• <b>CPU:</b> %1<br>"
        "• <b>GPU:</b> %2<br>"
        "• <b>RAM:</b> %3 GB<br><br>"
        "<b>Try asking me:</b><br>"
        "• \"What games can I play?\"<br>"
        "• \"Can I run Cyberpunk 2077?\"<br>"
        "• \"What are the system requirements for...\"<br>"
        "• \"Recommend games for my specs\""
        "</div>"
    ).arg(currentCPU).arg(currentGPU).arg(currentRAM);
    
    appendMessage("Bot", welcomeMsg, true);
    
    // Input area
    QWidget* inputWidget = new QWidget(this);
    inputWidget->setStyleSheet("background: #2d2d30; padding: 10px;");
    QHBoxLayout* inputLayout = new QHBoxLayout(inputWidget);
    inputLayout->setContentsMargins(10, 5, 10, 5);
    
    chatInput = new QLineEdit(inputWidget);
    chatInput->setPlaceholderText("Ask me about games your PC can run...");
    chatInput->setStyleSheet("QLineEdit { padding: 10px; border: 1px solid #3e3e42; "
                             "border-radius: 20px; background: #1e1e1e; color: white; "
                             "font-size: 13px; } QLineEdit:focus { border: 1px solid #0e639c; }");
    chatInput->setMinimumHeight(40);
    connect(chatInput, &QLineEdit::returnPressed, this, &ChatDialog::onSendMessage);
    inputLayout->addWidget(chatInput);
    
    sendButton = new QPushButton("➤", inputWidget);
    sendButton->setStyleSheet("QPushButton { background: #0e639c; color: white; border: none; "
                              "width: 40px; height: 40px; border-radius: 20px; font-size: 18px; }"
                              "QPushButton:hover { background: #1177bb; }");
    sendButton->setFixedSize(40, 40);
    connect(sendButton, &QPushButton::clicked, this, &ChatDialog::onSendMessage);
    inputLayout->addWidget(sendButton);
    
    mainLayout->addWidget(inputWidget);
    
    // Quick action buttons
    QWidget* quickWidget = new QWidget(this);
    quickWidget->setStyleSheet("background: #252526; padding: 8px;");
    QHBoxLayout* quickLayout = new QHBoxLayout(quickWidget);
    quickLayout->setContentsMargins(10, 0, 10, 0);
    quickLayout->setSpacing(8);
    
    QStringList quickQuestions = {"What can I play?", "Recommend games", "System requirements"};
    for (const QString& q : quickQuestions) {
        QPushButton* btn = new QPushButton(q, quickWidget);
        btn->setStyleSheet("QPushButton { background: #3e3e42; color: #ccc; border: none; "
                          "padding: 6px 12px; border-radius: 15px; font-size: 11px; }"
                          "QPushButton:hover { background: #0e639c; color: white; }");
        connect(btn, &QPushButton::clicked, [this, q]() {
            chatInput->setText(q);
            onSendMessage();
        });
        quickLayout->addWidget(btn);
    }
    quickLayout->addStretch();
    mainLayout->addWidget(quickWidget);
}

void ChatDialog::appendMessage(const QString& sender, const QString& message, bool isHtml)
{
    Q_UNUSED(isHtml);
    QString color = (sender == "Bot") ? "#4ec9b0" : "#569cd6";
    QString formatted = QString(
        "<div style='margin: 12px 15px;'>"
        "<span style='color: %1; font-weight: bold;'>%2:</span> "
        "<span style='color: #ccc;'>%3</span>"
        "</div>"
    ).arg(color).arg(sender).arg(message);
    
    chatDisplay->append(formatted);
    chatDisplay->verticalScrollBar()->setValue(chatDisplay->verticalScrollBar()->maximum());
}

QString ChatDialog::processWithAI(const QString& prompt)
{
    // Build the full prompt with context
    QString fullPrompt = QString(
        "You are a helpful PC gaming expert assistant. "
        "You help users determine if their PC can run specific games. "
        "Current user hardware: CPU=%1, GPU=%2, RAM=%3 GB. "
        "When asked about game compatibility, provide specific recommendations. "
        "Keep responses concise and helpful. "
        "User question: %4"
    ).arg(currentCPU).arg(currentGPU).arg(currentRAM).arg(prompt);
    
    // Create network request
    QUrl url(QString("%1?key=%2").arg(API_URL).arg(API_KEY));
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    // Build JSON payload
    QJsonObject contents;
    contents["parts"] = QJsonArray({ QJsonObject{{"text", fullPrompt}} });
    
    QJsonObject payload;
    payload["contents"] = QJsonArray({ contents });
    payload["generationConfig"] = QJsonObject({
        {"temperature", 0.9},
        {"maxOutputTokens", 500},
        {"topP", 0.95},
        {"topK", 40}
    });
    
    QByteArray jsonData = QJsonDocument(payload).toJson();
    
    // Send request
    QNetworkReply* reply = networkManager->post(request, jsonData);
    connect(reply, &QNetworkReply::finished, this, &ChatDialog::onNetworkReply);
    
    return QString();
}

void ChatDialog::onSendMessage()
{
    QString userMessage = chatInput->text().trimmed();
    if (userMessage.isEmpty())
        return;

    // Store for fallback
    lastUserMessage = userMessage;
    
    // Show user message
    appendMessage("You", userMessage);
    chatInput->clear();
    chatInput->setEnabled(false);
    sendButton->setEnabled(false);

    // Show thinking indicator
    appendMessage("Bot", "<i>🤔 Thinking...</i>", true);

    // Process with Google AI
    processWithAI(userMessage);
}

void ChatDialog::onNetworkReply()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    chatInput->setEnabled(true);
    sendButton->setEnabled(true);

    QString userMsg = lastUserMessage;
    lastUserMessage.clear();

    if (reply->error() != QNetworkReply::NoError) {
        // API error - use fallback local responses
        QString fallbackResponse = getFallbackResponse(userMsg);
        appendMessage("Bot", fallbackResponse + "<br><br><i>(Offline mode - API quota exceeded)</i>", true);
        reply->deleteLater();
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    
    QString botResponse;
    
    if (doc.isObject()) {
        QJsonObject obj = doc.object();
        if (obj.contains("candidates") && obj["candidates"].isArray()) {
            QJsonArray candidates = obj["candidates"].toArray();
            if (!candidates.isEmpty()) {
                QJsonObject candidate = candidates[0].toObject();
                if (candidate.contains("content") && candidate["content"].isObject()) {
                    QJsonObject content = candidate["content"].toObject();
                    if (content.contains("parts") && content["parts"].isArray()) {
                        QJsonArray parts = content["parts"].toArray();
                        if (!parts.isEmpty()) {
                            botResponse = parts[0].toObject()["text"].toString();
                        }
                    }
                }
            }
        }
    }

    if (botResponse.isEmpty()) {
        // Empty response - use fallback
        botResponse = getFallbackResponse(userMsg);
    }

    appendMessage("Bot", botResponse, true);
    reply->deleteLater();
}

QString ChatDialog::getFallbackResponse(const QString& question) const
{
    QString q = question.toLower();
    
    // Game compatibility questions
    if (q.contains("can i run") || q.contains("can my pc run") || q.contains("system requirement")) {
        return getGameCompatibilityResponse();
    }
    
    // Recommendations
    if (q.contains("recommend") || q.contains("suggest") || q.contains("what can i play") || q.contains("play")) {
        return getGameCompatibilityResponse();
    }
    
    // Specific game questions
    QStringList popularGames = {"cyberpunk", "elden ring", "witcher", "gta", "red dead", "far cry", 
                               "minecraft", "fortnite", "valorant", "league", "dota", "csgo", 
                               "call of duty", "battlefield", "halo", "god of war"};
    
    for (const QString& game : popularGames) {
        if (q.contains(game)) {
            return getSpecificGameResponse(game);
        }
    }
    
    // General responses
    if (q.contains("hello") || q.contains("hi") || q.contains("hey")) {
        return "Hello! 👋 I'm your Game Recommender. Ask me about games your PC can run!";
    }
    
    if (q.contains("help")) {
        return "<b>You can ask me:</b><br>"
               "• \"What games can I play?\"<br>"
               "• \"Can I run [game name]?\"<br>"
               "• \"Recommend games for my specs\"<br>"
               "• \"What are the requirements for [game]?\"";
    }
    
    // Default response with hardware context
    return QString(
        "Based on your specs (<b>%1</b>, <b>%2</b>, <b>%3 GB RAM</b>):<br><br>"
        "Try asking me about specific games or request recommendations!"
    ).arg(currentCPU).arg(currentGPU).arg(currentRAM);
}

QString ChatDialog::getGameCompatibilityResponse() const
{
    // Determine tier
    QString tier;
    QStringList recommended;
    
    bool isHighEnd = currentCPU.contains("i9") || currentCPU.contains("i7-14") || 
                     currentGPU.contains("RTX 4070") || currentGPU.contains("RTX 4080") || 
                     currentGPU.contains("RTX 4090");
    
    bool isMidRange = currentCPU.contains("i5") || currentCPU.contains("i7-12") ||
                      currentGPU.contains("RTX 3060") || currentGPU.contains("RTX 4060") ||
                      currentGPU.contains("RTX 2070");
    
    if (isHighEnd) {
        tier = "High-End";
        recommended = {"Cyberpunk 2077", "Elden Ring", "Red Dead Redemption 2", "Baldur's Gate 3", 
                      "Starfield", "God of War", "Spider-Man", "The Witcher 3"};
    } else if (isMidRange) {
        tier = "Mid-Range";
        recommended = {"Cyberpunk 2077 (Low-Med)", "Elden Ring", "GTA V", "Fortnite", "Valorant",
                      "Minecraft", "Hades", "Celeste"};
    } else {
        tier = "Entry-Level";
        recommended = {"Minecraft", "Stardew Valley", "Terraria", "Hades", "Celeste", 
                      "Undertale", "Hollow Knight", "Cuphead"};
    }
    
    QString response = QString("<b>Your Tier: %1</b><br><br>").arg(tier);
    response += "<b>✅ Games you can play:</b><br>";
    for (const QString& g : recommended) {
        response += "• " + g + "<br>";
    }
    response += QString("<br><b>RAM:</b> %1 GB").arg(currentRAM);
    
    return response;
}

QString ChatDialog::getGameRecommendations() const
{
    return getGameCompatibilityResponse();
}

QString ChatDialog::getSpecificGameResponse(const QString& game) const
{
    // Simple game requirements database
    QMap<QString, QStringList> gameReqs;
    
    gameReqs["cyberpunk"] = {"CPU: i5-7600K / Ryzen 5 1600", "GPU: GTX 1060 6GB / RX 570", "RAM: 8 GB"};
    gameReqs["elden ring"] = {"CPU: i5-8400 / Ryzen 5 3600", "GPU: GTX 1060 / RX 5600 XT", "RAM: 12 GB"};
    gameReqs["witcher"] = {"CPU: i5-2500K / FX-8150", "GPU: GTX 660 / HD 7870", "RAM: 6 GB"};
    gameReqs["gta"] = {"CPU: i5-4460 / Ryzen 5 1400", "GPU: GTX 760 / RX 570", "RAM: 8 GB"};
    gameReqs["red dead"] = {"CPU: i7-4770K / Ryzen 5 1500X", "GPU: GTX 1060 / RX 480", "RAM: 8 GB"};
    gameReqs["minecraft"] = {"CPU: Any modern processor", "GPU: Any with OpenGL 4.2", "RAM: 4 GB"};
    gameReqs["fortnite"] = {"CPU: i3-6100 / Ryzen 3", "GPU: GTX 660 / RX 550", "RAM: 4 GB"};
    gameReqs["valorant"] = {"CPU: i3-6100 / Ryzen 3", "GPU: Intel HD 630", "RAM: 4 GB"};
    
    QStringList reqs = gameReqs.value(game, {"Unknown game"});
    QString response = QString("<b>System Requirements for %1:</b><br>").arg(game.toUpper());
    response += "• <b>CPU:</b> " + reqs[0] + "<br>";
    if (reqs.size() > 1) response += "• <b>GPU:</b> " + reqs[1] + "<br>";
    if (reqs.size() > 2) response += "• <b>RAM:</b> " + reqs[2] + "<br>";
    response += "<br><b>Your Specs:</b> " + currentCPU + ", " + currentGPU + ", " + QString::number(currentRAM) + " GB";
    
    return response;
}