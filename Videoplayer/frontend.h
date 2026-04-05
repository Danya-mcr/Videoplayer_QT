#pragma once
#include <QMainWindow>
#include <QVideoWidget>
#include <QPushButton>
#include <QSlider>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "backend.h"

class PlayerFrontend : public QMainWindow {
    Q_OBJECT
public:
    explicit PlayerFrontend(QWidget* parent = nullptr);
    void setBackend(PlayerBackend* backend);

private slots:
    void onOpenClicked();
    void onPlayPauseClicked();
    void updateDuration(qint64 duration);
    void updatePosition(qint64 position);

private:
    PlayerBackend* m_backend = nullptr;

    // UI элементы
    QVideoWidget* m_videoWidget;
    QPushButton* m_openButton;
    QPushButton* m_playPauseButton;
    QSlider* m_positionSlider;
    QLabel* m_timeLabel;

    QString formatTime(qint64 ms);
    // в секции private:
    bool m_isSliderPressed = false;

    QLabel* m_imageLabel; // Виджет для отображения фото
    void updateViewMode(QString mode);  // Метод переключения видимости

    QString m_currentFilePath;

    QSlider* m_volumeSlider;
    QLabel* m_audioPlaceholder;

protected:
    void resizeEvent(QResizeEvent* event) override;

};
