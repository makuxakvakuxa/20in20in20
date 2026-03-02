#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QTime>
#include <QSound>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QApplication>
#include <QSettings>
#include <QScreen>
#include <QGroupBox>
#include <QTimeEdit>
#include <QFormLayout>
#include <QtWidgets>
#include <QCheckBox>
#include "help.h"
#include "window_information.h"

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);

public slots:
    void show();
    void hide();
    void start_work();
    void stop_work();
    void start_pause();
    void start_clicked();
    void stop_clicked();
    void updateCountdown();
    void updateDisplay();
    void play_sound();
    void apply_clicked();

private:
    void setup_timer();

    enum State { Stopped, Working, Paused };
    State current_state;
    QTimer *countdown_timer;

    QTime *time_work;
    QTime *time_pause;
    QTime *remain_time_work;
    QTime *remain_time_pause;

    QVBoxLayout *status_layout;
    QPushButton *start_button;
    QPushButton *stop_button;
    QPushButton *apply_button;
    QLabel *time_display_label;
    QGroupBox *status_group_box;
    QLabel *label1;
    QLabel *label2;
    QLabel *label3;
    QLabel *label4;
    QGroupBox *settings_group_box;
    QLabel *time_to_work_label;
    QTimeEdit *time_to_work_time_edit;
    QLabel *time_to_pause_label;
    QTimeEdit  *time_to_pause_time_edit;
    QSystemTrayIcon *psti;
    QMenu *st_menu;
    QAction *start;
    QAction *stop;
    QAction *certificate;
    QAction *open;
    QAction *close;
    Help *help;
    WindowInformation *window_information;
    QLabel *label_for_apply_button;
    QLabel *label_for_enabled_show_window_information;
    QCheckBox *enabled_show_window_information_check_box;
    QLabel *label_for_enabled_start_work_on_start_app;
    QCheckBox *enabled_start_work_on_start_app_check_box;
    QPushButton *certificate_button;
    QSettings *settings;
};

#endif // WIDGET_H
