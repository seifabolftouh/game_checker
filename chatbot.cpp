#include "chatbot.h"
#include <QDebug>

ChatBot::ChatBot(QObject* parent)
    : QObject(parent)
{
    initializeGameDatabase();
}

ChatBot::~ChatBot()
{
}

void ChatBot::initializeGameDatabase()
{
    // Low-end compatible games (集成显卡/入门级独显)
    gameRequirements["low"] = QStringList() << "Minecraft" << "Stardew Valley" << "Terraria" 
        << "Hades" << "Celeste" << "Undertale" << "Hollow Knight" << "Cuphead";

    // Mid-range games (GTX 1660 / RTX 3060 级别)
    gameRequirements["mid"] = QStringList() << "Cyberpunk 2077" << "Red Dead Redemption 2" 
        << "Elden Ring" << "Baldur's Gate 3" << "God of War" << "Spider-Man" 
        << "The Witcher 3" << "Far Cry 6";

    // High-end games (RTX 4070+ 级别)
    gameRequirements["high"] = QStringList() << "Starfield" << "Alan Wake 2" 
        << "Avatar: Frontiers of Pandora" << "Dragon's Dogma 2" << "Final Fantasy XVI";

    // AAA games that need top-tier hardware
    gameRequirements["ultra"] = QStringList() << "Cyberpunk 2077 (RTX)" << "Metro Exodus Enhanced"
        << "Resident Evil 4 Remake" << "Dead Space Remake";
}

QString ChatBot::getRecommendation(const QString& cpu, const QString& gpu, int ramGB)
{
    QString tier = matchGameToHardware(cpu, gpu, ramGB);
    QStringList games = gameRequirements.value(tier);
    
    if (games.isEmpty()) {
        return "Sorry, I couldn't determine suitable games for your hardware.";
    }

    QString response = "Based on your specs:\n";
    response += QString("• CPU: %1\n• GPU: %2\n• RAM: %3GB\n\n").arg(cpu).arg(gpu).arg(ramGB);
    response += "Recommended games for you:\n\n";
    
    for (int i = 0; i < games.size() && i < 5; ++i) {
        response += QString("%1. %2\n").arg(i + 1).arg(games[i]);
    }
    
    response += "\nWould you like more details about any specific game?";
    
    return response;
}

QString ChatBot::matchGameToHardware(const QString& cpu, const QString& gpu, int ramGB)
{
    // Determine tier based on hardware
    bool isHighEnd = cpu.contains("i9") || cpu.contains("i7") || 
                     gpu.contains("RTX 40") || gpu.contains("RTX 3070") || 
                     gpu.contains("RTX 3080") || gpu.contains("RTX 4090");
    
    bool isMidRange = cpu.contains("i5") || cpu.contains("i3") ||
                      gpu.contains("GTX 16") || gpu.contains("RTX 3060") ||
                      gpu.contains("RTX 2060");
    
    if (isHighEnd && ramGB >= 16) {
        return "ultra";
    } else if (isHighEnd || (isMidRange && ramGB >= 12)) {
        return "high";
    } else if (isMidRange || ramGB >= 8) {
        return "mid";
    } else {
        return "low";
    }
}

QString ChatBot::processMessage(const QString& message)
{
    QString msg = message.toLower().trimmed();
    
    if (msg.contains("recommend") || msg.contains("suggest") || msg.contains("game")) {
        return "I can recommend games based on your PC specs! Just tell me your CPU, GPU, and RAM amount.";
    }
    else if (msg.contains("hello") || msg.contains("hi") || msg.contains("hey")) {
        return "Hello! I'm your Game Recommender bot. I can help you find games that match your hardware specs.";
    }
    else if (msg.contains("help")) {
        return "I can help you find games compatible with your PC. Just share your specs (CPU, GPU, RAM) and I'll suggest games!";
    }
    else {
        return "I'm not sure I understand. Try asking me for game recommendations or type 'help' for assistance.";
    }
}

QStringList ChatBot::getLowEndGames()
{
    return gameRequirements.value("low");
}

QStringList ChatBot::getMidRangeGames()
{
    return gameRequirements.value("mid");
}

QStringList ChatBot::getHighEndGames()
{
    return gameRequirements.value("high");
}

bool ChatBot::canRunGame(const QString& game, const QString& cpu, const QString& gpu, int ramGB)
{
    // Simplified check - could be expanded with more detailed requirements
    QString tier = matchGameToHardware(cpu, gpu, ramGB);
    return gameRequirements.value(tier).contains(game);
}