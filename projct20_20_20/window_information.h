#ifndef WINDOW_INFORMATION_H
#define WINDOW_INFORMATION_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QPushButton>

class WindowInformation : public QWidget
{
    Q_OBJECT

public:
    explicit WindowInformation(QWidget *parent = nullptr);

    void showMessage();  // Показать уведомление справа внизу
    void hideMessage();  // Скрыть уведомление

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    void setupUI();  // Настройка интерфейса

    QWidget *mainWidget;   // Основной виджет с фоном
    QLabel *messageLabel;  // Метка с текстом
    QPushButton* closeButton;
};

#endif // WINDOW_INFORMATION_H
