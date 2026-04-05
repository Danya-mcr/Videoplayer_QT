#pragma once
#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>

class PlayerBackend : public QObject {
    Q_OBJECT
public:
    explicit PlayerBackend(QObject* parent = nullptr);
    void playFile(const QString& path);
    QMediaPlayer* getMediaPlayer() { return m_player; }

private:
    QMediaPlayer* m_player;
    QAudioOutput* m_audioOutput;
};
