#include "backend.h"
#include <QUrl>

PlayerBackend::PlayerBackend(QObject* parent) : QObject(parent) {
    m_player = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_player->setAudioOutput(m_audioOutput);
}

void PlayerBackend::playFile(const QString& path) {
    if (path.isEmpty()) return;

    m_player->setSource(QUrl::fromLocalFile(path));
    m_player->play();
}

