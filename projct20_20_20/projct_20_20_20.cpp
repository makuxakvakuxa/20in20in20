#include "projct_20_20_20.h"
#include "help.h"
#include "window_information.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , current_state(Stopped)
    ,  help(nullptr)
{
    settings = new QSettings("Anna_software", "20in20in20");
    time_work = new QTime(settings->value("/Settings/time_work_hour",0).toInt(), settings->value("/Settings/time_work_minutes",20).toInt() ,settings->value("/Settings/time_work_seconds",0).toInt());// интервал времени состояния "Работа"
    time_pause = new QTime(settings->value("/Settings/time_pause_hour",0).toInt(), settings->value("/Settings/time_pause_minutes",0).toInt() ,settings->value("/Settings/time_pause_seconds",20).toInt());//интервал времени состояния "Пауза"
    remain_time_work = new QTime(*time_work);
    remain_time_pause = new QTime(*time_pause);
    help = new Help(":/", "help.html", this);
    window_information = new WindowInformation();
    setup_timer();
    status_group_box = new QGroupBox("Текущее состояние");
    status_group_box->setAlignment(Qt::AlignHCenter);
    status_group_box->setStyleSheet(
        "QGroupBox::title {"
        "   font-weight: bold;"
        "}"
    );
    status_layout = new QVBoxLayout(status_group_box);
    start_button = new QPushButton("Старт");
    stop_button = new QPushButton("Стоп");
    stop_button->setVisible(false);
    time_display_label = new QLabel(QString::number(time_work->hour()) + ":" + QString::number(time_work->minute()) + ":" + QString::number(time_work->second()),this);
    label1 = new QLabel("Начнем работу,");
    label2 = new QLabel("приложение напомнит");
    label3 = new QLabel("о необходимости сделать");
    label4 = new QLabel("паузу в работе через время");
    label1->setAlignment(Qt::AlignCenter);
    label2->setAlignment(Qt::AlignCenter);
    label3->setAlignment(Qt::AlignCenter);
    label4->setAlignment(Qt::AlignCenter);
    time_display_label->setAlignment(Qt::AlignCenter);
    time_display_label->setStyleSheet(
           "QLabel {"
           "   font-size: 30px;"
           "   font-weight: bold;"
           "   color: #2c3e50;"
           "   background-color: #ecf0f1;"
           "   border: 3px solid #3498db;"
           "   border-radius: 10px;"
           "   padding: 20px;"
           "   min-width: 200px;"
           "}"
       );
    settings_group_box = new QGroupBox("Настройки");
    settings_group_box->setAlignment(Qt::AlignHCenter);
    settings_group_box->setStyleSheet(
        "QGroupBox::title {"
        "   font-weight: bold;"
        "}"
    );
    time_to_work_label = new QLabel("Интервал времени состояния \"Работа\":");
    time_to_work_time_edit = new QTimeEdit();
    time_to_work_time_edit->setDisplayFormat("hh:mm:ss");
    time_to_work_time_edit->setTime(*time_work);
    time_to_work_label->setBuddy(time_to_work_time_edit);
    QFormLayout *settings_layout = new QFormLayout(settings_group_box);
    settings_layout->addRow(time_to_work_label,time_to_work_time_edit);
    time_to_pause_label = new QLabel("Интервал времени состояния \"Пауза\":");
    time_to_pause_time_edit = new QTimeEdit();
    time_to_pause_time_edit->setDisplayFormat("hh:mm:ss");
    time_to_pause_time_edit->setTime(*time_pause);
    time_to_pause_label->setBuddy(time_to_pause_time_edit);
    time_to_work_time_edit->setTime(*time_work);
    time_to_pause_time_edit->setTime(*time_pause);
    settings_layout->addRow(time_to_pause_label,time_to_pause_time_edit);
    label_for_enabled_show_window_information = new QLabel("Показывать окно \"Сделай паузу\"");
    enabled_show_window_information_check_box = new QCheckBox();
    enabled_show_window_information_check_box->setChecked(settings->value("/Settings/enabled_show_window_information", true).toBool());
    settings_layout->addRow(label_for_enabled_show_window_information, enabled_show_window_information_check_box);
    label_for_enabled_start_work_on_start_app = new QLabel("Начинать отчсет при старте приложения");
    enabled_start_work_on_start_app_check_box = new QCheckBox();
    settings_layout->addRow(label_for_enabled_start_work_on_start_app, enabled_start_work_on_start_app_check_box);
    enabled_start_work_on_start_app_check_box->setChecked(settings->value("/Settings/enabled_start_work_on_start_app", true).toBool());
    certificate_button = new QPushButton("Открыть справку");
    settings_layout->addRow(certificate_button);
    label_for_apply_button = new QLabel("Чтобы активировать кнопку \"Применить\" остановите приложение");
    label_for_apply_button->setVisible(false);
    settings_layout->addRow(label_for_apply_button);
    apply_button = new QPushButton("Применить");
    settings_layout->addRow(apply_button);
    status_layout->addWidget(time_display_label);
    status_layout->addWidget(label1);
    status_layout->addWidget(label2);
    status_layout->addWidget(label3);
    status_layout->addWidget(label4);
    status_layout->addWidget(start_button);
    status_layout->addWidget(stop_button);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(status_group_box);
    layout->addWidget(settings_group_box);
    setLayout(layout);
    start = new QAction("Старт",this);
    stop = new QAction("Стоп",this);
    certificate = new QAction("Справка",this);
    open = new QAction("Открыть/Open",this);
    close = new QAction("Закрыть",this);
    start->setChecked(true);
    connect(open,SIGNAL(triggered()),this, SLOT(show()));
    connect(close,SIGNAL(triggered()),this, SLOT(hide()));
    connect(certificate,SIGNAL(triggered()),help, SLOT(show_help()));
    connect(start, SIGNAL(triggered()), this, SLOT(start_work()));
    connect(stop, SIGNAL(triggered()), this, SLOT(stop_clicked()));
    connect(start_button, SIGNAL(clicked()), this, SLOT(start_clicked()));
    connect(stop_button, SIGNAL(clicked()), this, SLOT(stop_clicked()));
    connect(certificate_button, SIGNAL(clicked()), help, SLOT(show_help()));
    connect(apply_button, SIGNAL(clicked()),this, SLOT(apply_clicked()));
    st_menu = new QMenu();
    st_menu->addAction(open);
    st_menu->addAction(start);
    st_menu->addAction(stop);
    st_menu->addAction(certificate);
    st_menu->addAction(close);
    psti = new QSystemTrayIcon(this);
    psti->setIcon(QPixmap(":/20.png"));
    psti->setContextMenu(st_menu);
    psti->setToolTip("Забота о зрении");
    psti->show();
    connect(psti, &QSystemTrayIcon::activated, [this](QSystemTrayIcon::ActivationReason reason)
    {
            if (reason == QSystemTrayIcon::DoubleClick)
            {
                show();
            }
    });
    Qt::WindowFlags flags = this->windowFlags();
    flags &= ~Qt::WindowMinimizeButtonHint;  // Убираем свернуть
    flags &= ~Qt::WindowMaximizeButtonHint;  // Убираем развернуть
    this->setWindowFlags(flags);
    if(enabled_start_work_on_start_app_check_box->isChecked())
    {
       start_work();
    }
}


void Widget::show()
{
    setVisible(true);
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();

    int x = (screenGeometry.width() - this->width()) / 2;
    int y = (screenGeometry.height() - this->height()) / 2;
    this->move(x, y);
}

void Widget::hide()
{
    QApplication::quit();
}


void Widget::start_clicked()
{
    start_work();
}

void Widget::stop_clicked()
{
    stop_work();
}

void Widget::apply_clicked()
{
    *time_work = time_to_work_time_edit->time();
    *time_pause = time_to_pause_time_edit->time();
    settings->setValue("/Settings/time_work_hour",time_work->hour());
    settings->setValue("/Settings/time_work_minutes",time_work->minute());
    settings->setValue("/Settings/time_work_seconds",time_work->second());
    settings->setValue("/Settings/time_pause_hour",time_pause->hour());
    settings->setValue("/Settings/time_pause_minutes",time_pause->minute());
    settings->setValue("/Settings/time_pause_seconds",time_pause->second());
    settings->setValue("/Settings/enabled_show_window_information", enabled_show_window_information_check_box->isChecked());
    settings->setValue("/Settings/enabled_start_work_on_start_app", enabled_start_work_on_start_app_check_box->isChecked());
}

void Widget::setup_timer()
{
    countdown_timer = new QTimer(this);
    countdown_timer->setInterval(1000);
    connect(countdown_timer, &QTimer::timeout, this, &Widget::updateCountdown);
    countdown_timer->start();
}

void Widget::start_work()
{
    current_state = Working;
    countdown_timer->start();
    apply_button->setEnabled(false);
    label_for_apply_button->setVisible(true);
    if(enabled_show_window_information_check_box->isChecked())
    {
        window_information->hideMessage();
    }
    stop_button->setVisible(true);
    label1->setVisible(false);
    label2->setVisible(false);
    label3->setVisible(false);
    label4->setVisible(false);
    remain_time_work->setHMS(time_work->hour(), time_work->minute(), time_work->second());
    updateDisplay();
    play_sound();
    setVisible(false);
}

void Widget::stop_work()
{
    current_state = Stopped;
    apply_button->setEnabled(true);
    label_for_apply_button->setVisible(false);
    if(enabled_show_window_information_check_box->isChecked())
    {
        window_information->hideMessage();
    }
    countdown_timer->stop();
    remain_time_work->setHMS(time_work->hour(), time_work->minute(), time_work->second());
    remain_time_pause->setHMS(time_pause->hour(), time_pause->minute(), time_pause->second());
    psti->setToolTip("20in20 - Забота о зрении\nТекущее состояние: Остановлено");
    updateDisplay();
}

void Widget::start_pause()
{
    current_state = Paused;
    apply_button->setEnabled(false);
    label_for_apply_button->setVisible(true);
    if(enabled_show_window_information_check_box->isChecked())
    {
        window_information->showMessage();
    }
    remain_time_pause->setHMS(time_pause->hour(), time_pause->minute(), time_pause->second());
    setVisible(true);
    play_sound();
    updateDisplay();
}


void Widget::updateCountdown()
{
    if (current_state == Working)
    {
        *remain_time_work = remain_time_work->addSecs(-1);
        if (remain_time_work->hour() == 0 && remain_time_work->minute() == 0 && remain_time_work->second() == 0)
        {
            start_pause();
        }
    }
    else if (current_state == Paused)
    {
        *remain_time_pause = remain_time_pause->addSecs(-1);
        if (remain_time_pause->hour() == 0 && remain_time_pause->minute() == 0 && remain_time_pause->second() == 0)
        {
            start_work();
        }
    }
    updateDisplay();
}

void Widget::updateDisplay()
{
    if(current_state == Working)
    {
        QString display = remain_time_work->toString("hh:mm:ss");
        time_display_label->setText("Начало работы.\nОсталось: " + display);
        time_display_label->setStyleSheet(
                    "QLabel {"
                    "   font-size: 48px;"
                    "   font-weight: bold;"
                    "   color: #27ae60;"
                    "   background-color: #ecf0f1;"
                    "   border: 3px solid #27ae60;"
                    "   border-radius: 10px;"
                    "   padding: 20px;"
                    "}"
                );
        start_button->setEnabled(false);
        start->setEnabled(false);
        stop->setEnabled(true);
        stop_button->setEnabled(true);
    }
    else if(current_state == Paused)
    {
        QString display = remain_time_pause->toString("hh:mm:ss");
        time_display_label->setText("Начало перерыва.\nОсталось: " + display);
        time_display_label->setStyleSheet(
                    "QLabel {"
                    "   font-size: 48px;"
                    "   font-weight: bold;"
                    "   color: #e74c3c;"
                    "   background-color: #fdf2e9;"
                    "   border: 3px solid #e74c3c;"
                    "   border-radius: 10px;"
                    "   padding: 20px;"
                    "}"
                );
        start->setEnabled(false);
        start_button->setEnabled(false);
        stop_button->setEnabled(true);
        stop->setEnabled(true);
    }
    else if(current_state == Stopped)
    {
        time_display_label->setText("Остановлено");
        time_display_label->setStyleSheet(
            "QLabel {"
            "   font-size: 48px;"
            "   font-weight: bold;"
            "   color: #3498db;"          // Синий текст
            "   background-color: #ebf5fb;" // Светло-синий фон
            "   border: 3px solid #3498db;" // Синяя рамка
            "   border-radius: 10px;"
            "   padding: 20px;"
            "}"
        );
        start->setEnabled(true);
        start_button->setEnabled(true);
        stop_button->setEnabled(false);
        stop->setEnabled(false);
    }
}

void Widget::play_sound()
{
    QSound::play(":/sound.wav");
}
