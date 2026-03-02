#include "window_information.h"
#include <QScreen>
#include <QApplication>
#include <QGraphicsDropShadowEffect>
#include <QCloseEvent>

WindowInformation::WindowInformation(QWidget *parent)
    : QWidget(parent, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(350, 250); // Фиксированный размер окна
    setupUI();
    // Изначально скрываем
    hide();
}

void WindowInformation::setupUI()
{
    // Основной виджет с фоном
    mainWidget = new QWidget(this);
    mainWidget->setObjectName("mainWidget");
    mainWidget->setGeometry(0, 0, width(), height()); // Занимает всё окно

    // Градиентный фон и скругления
    mainWidget->setStyleSheet(R"(
        #mainWidget {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1,
                stop:0 #2E8B57, stop:1 #3CB371);
            border-radius: 15px;
            border: 3px solid #228B22;
        }
    )");

    // Добавляем тень для объема
    auto shadow = new QGraphicsDropShadowEffect(mainWidget);
    shadow->setBlurRadius(25);
    shadow->setColor(QColor(0, 0, 0, 180));
    shadow->setOffset(0, 5);
    mainWidget->setGraphicsEffect(shadow);

    // Кнопка закрытия в правом верхнем углу
    closeButton = new QPushButton(mainWidget);
    closeButton->setText("×"); // Символ крестика
    closeButton->setObjectName("closeButton");

    // Устанавливаем размер и положение
    int buttonSize = 35; // Размер кнопки
    int margin = 5; // Отступ от краев
    closeButton->setGeometry(
        width() - buttonSize - margin,
        margin,
        buttonSize,
        buttonSize
    );

    // Стилизация кнопки
    closeButton->setStyleSheet(R"(
        QPushButton#closeButton {
            background-color: #2E8B57;
            color: white;
            border-radius: 17px;
            border: 2px solid #2E8B57;
            font-size: 20px;
            font-weight: bold;
        }
        QPushButton#closeButton:hover {
            background-color: #4CBB75;
            border: 2px solid #000000;
        }
        QPushButton#closeButton:pressed {
            background-color: #E84118;
        }
    )");

    // Подключаем сигнал закрытия окна
    connect(closeButton, &QPushButton::clicked, this, &WindowInformation::close);

    // Текст сообщения
    messageLabel = new QLabel(mainWidget);
    messageLabel->setText("ВРЕМЯ ОТДОХНУТЬ!\n\n"
                         "Сделайте паузу в работе\n"
                         "для отдыха глаз.\n"
                         "Посмотрите вдаль\n"
                         "на 20 секунд.");
    messageLabel->setAlignment(Qt::AlignCenter);
    messageLabel->setWordWrap(true);
    messageLabel->setStyleSheet(R"(
        QLabel {
            color: white;
            font-size: 18px;
            font-weight: bold;
            font-family: 'Segoe UI', Arial, sans-serif;
            text-align: center;
            line-height: 1.5;
            padding-top: 0px;
            padding-left: 20px;
            padding-right: 20px;
            padding-bottom: 20px;
        }
    )");

    // Центрируем текст с учетом кнопки
    int textTopMargin = 60; // Увеличиваем отступ сверху для кнопки
    messageLabel->setGeometry(
        10,
        textTopMargin,
        width() - 20,
        height() - textTopMargin - 10
    );
}
void WindowInformation::showMessage()
{
    // Получаем размер экрана
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();

    // Рассчитываем позицию: справа внизу
    // Правая граница: край экрана - 20px отступа
    // Нижняя граница: низ экрана - 20px отступа
    int x = screenGeometry.right() - width() - 20;
    int y = screenGeometry.bottom() - height() - 20;

    // Перемещаем окно в правый нижний угол
    move(x, y);

    // Показываем окно
    show();

    // Поднимаем поверх всех окон
    raise();
    activateWindow();
}

void WindowInformation::hideMessage()
{
    // Просто скрываем окно
    hide();
}

void WindowInformation::closeEvent(QCloseEvent *event)
{
    // При попытке закрыть окно - просто скрываем его
    hideMessage();
    event->ignore(); // Не закрываем окно, только скрываем
}
