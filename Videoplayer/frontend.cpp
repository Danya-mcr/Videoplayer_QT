#include "frontend.h"
#include <QFileDialog>
#include <QTime>
#include <QResizeEvent>
#include <QDebug>
#include <QAudioOutput>

PlayerFrontend::PlayerFrontend(QWidget* parent) : QMainWindow(parent), m_isSliderPressed(false) {
    setWindowTitle("Modern Media Player");
    resize(900, 700);

    auto* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    auto* mainLayout = new QVBoxLayout(centralWidget);

    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(5);

    // 1. ВИДЖЕТЫ МЕДИА (Видео, Фото, Аудио-заглушка)
    m_videoWidget = new QVideoWidget(this);
    m_videoWidget->setStyleSheet("background-color: black;");

    m_imageLabel = new QLabel(this);
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setStyleSheet("background-color: black;");
    m_imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    m_imageLabel->hide();

    m_audioPlaceholder = new QLabel("🎵 Music Mode", this);
    m_audioPlaceholder->setAlignment(Qt::AlignCenter);
    m_audioPlaceholder->setStyleSheet("background-color: #1a1a1a; color: #0078d7; font-size: 50px;");
    m_audioPlaceholder->hide();

    mainLayout->addWidget(m_videoWidget, 1);
    mainLayout->addWidget(m_imageLabel, 1);
    mainLayout->addWidget(m_audioPlaceholder, 1);

    // 2. ПАНЕЛЬ УПРАВЛЕНИЯ
    auto* controlsLayout = new QVBoxLayout();
    controlsLayout->setContentsMargins(5, 5, 5, 5);
    controlsLayout->setSpacing(10);

    m_positionSlider = new QSlider(Qt::Horizontal, this);
    m_positionSlider->setRange(0, 0);
    controlsLayout->addWidget(m_positionSlider);

    auto* buttonsLayout = new QHBoxLayout();
    m_playPauseButton = new QPushButton("Play", this);
    m_openButton = new QPushButton("Open File", this);
    m_timeLabel = new QLabel("00:00 / 00:00", this);

    // Громкость
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(70);
    m_volumeSlider->setFixedWidth(100);
    QLabel* volLabel = new QLabel("Vol:", this);

    buttonsLayout->addWidget(m_playPauseButton);
    buttonsLayout->addWidget(m_openButton);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(volLabel);
    buttonsLayout->addWidget(m_volumeSlider);
    buttonsLayout->addWidget(m_timeLabel);

    controlsLayout->addLayout(buttonsLayout);
    mainLayout->addLayout(controlsLayout);

    // --- КОННЕКТЫ ---
    connect(m_positionSlider, &QSlider::sliderPressed, [this]() { m_isSliderPressed = true; });
    connect(m_positionSlider, &QSlider::sliderReleased, [this]() {
        if (m_backend) m_backend->getMediaPlayer()->setPosition(m_positionSlider->value());
        m_isSliderPressed = false;
        });
    connect(m_positionSlider, &QSlider::sliderMoved, [this](int pos) {
        if (m_backend) m_backend->getMediaPlayer()->setPosition(pos);
        });

    connect(m_volumeSlider, &QSlider::valueChanged, [this](int value) {
        if (m_backend) m_backend->getMediaPlayer()->audioOutput()->setVolume(value / 100.0);
        });

    connect(m_openButton, &QPushButton::clicked, this, &PlayerFrontend::onOpenClicked);
    connect(m_playPauseButton, &QPushButton::clicked, this, &PlayerFrontend::onPlayPauseClicked);

    // --- СТИЛИ ---
    this->setStyleSheet(R"(
        QMainWindow { background-color: #121212; }
        QWidget { color: #e0e0e0; font-family: "Segoe UI"; font-size: 14px; }
        QPushButton { background-color: #333333; border: 1px solid #444444; border-radius: 4px; padding: 8px; min-width: 80px; }
        QPushButton:hover { background-color: #444444; }
        QSlider::groove:horizontal { height: 6px; background: #333333; border-radius: 3px; }
        QSlider::handle:horizontal { background: #0078d7; width: 14px; height: 14px; margin: -4px 0; border-radius: 7px; }
    )");
}

void PlayerFrontend::setBackend(PlayerBackend* backend) {
    m_backend = backend;
    if (m_backend) {
        auto* player = m_backend->getMediaPlayer();
        player->setVideoOutput(m_videoWidget);
        connect(player, &QMediaPlayer::durationChanged, this, &PlayerFrontend::updateDuration);
        connect(player, &QMediaPlayer::positionChanged, this, &PlayerFrontend::updatePosition);
    }
}

void PlayerFrontend::updateDuration(qint64 duration) {
    m_positionSlider->setRange(0, static_cast<int>(duration));
}

void PlayerFrontend::updatePosition(qint64 position) {
    if (!m_isSliderPressed) m_positionSlider->setValue(static_cast<int>(position));
    qint64 duration = m_backend->getMediaPlayer()->duration();
    m_timeLabel->setText(formatTime(position) + " / " + formatTime(duration));
}

void PlayerFrontend::onPlayPauseClicked() {
    if (!m_backend) return;
    auto* player = m_backend->getMediaPlayer();
    if (player->playbackState() == QMediaPlayer::PlayingState) {
        player->pause();
        m_playPauseButton->setText("Play");
    }
    else {
        player->play();
        m_playPauseButton->setText("Pause");
    }
}

QString PlayerFrontend::formatTime(qint64 ms) {
    QTime time(0, 0);
    time = time.addMSecs(ms);
    return time.toString("mm:ss");
}

void PlayerFrontend::onOpenClicked() {
    QString file = QFileDialog::getOpenFileName(this, "Open", "", "Media (*.mp3 *.wav *.mp4 *.mkv *.jpg *.png *.jpeg)");
    if (file.isEmpty()) return;

    m_currentFilePath = file;
    QString ext = file.split('.').last().toLower();

    if (ext == "jpg" || ext == "jpeg" || ext == "png") {
        if (m_backend) m_backend->getMediaPlayer()->stop();
        updateViewMode("image");
        QPixmap pix(m_currentFilePath);
        m_imageLabel->setPixmap(pix.scaled(centralWidget()->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    else if (ext == "mp3" || ext == "wav") {
        if (m_backend) m_backend->playFile(file);
        updateViewMode("audio");
        m_playPauseButton->setText("Pause");
    }
    else {
        if (m_backend) m_backend->playFile(file);
        updateViewMode("video");
        m_playPauseButton->setText("Pause");
    }
}

void PlayerFrontend::updateViewMode(QString mode) {
    m_videoWidget->setVisible(mode == "video");
    m_imageLabel->setVisible(mode == "image");
    m_audioPlaceholder->setVisible(mode == "audio");

    bool isMedia = (mode == "video" || mode == "audio");
    m_positionSlider->setEnabled(isMedia);
    m_playPauseButton->setEnabled(isMedia);

    if (mode == "image") m_timeLabel->setText("Image View");
    if (mode == "audio") m_timeLabel->setText("Audio Mode");
}

void PlayerFrontend::resizeEvent(QResizeEvent* event) {
    QMainWindow::resizeEvent(event);
    if (m_imageLabel->isVisible() && !m_currentFilePath.isEmpty()) {
        QPixmap pix(m_currentFilePath);
        m_imageLabel->setPixmap(pix.scaled(m_imageLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}
