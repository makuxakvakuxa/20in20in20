#ifndef HELPWINDOW_H
#define HELPWINDOW_H

#include <QWidget>
#include <QTextBrowser>
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QScreen>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>

class Help : public QWidget
{
    Q_OBJECT
public:
    explicit Help(const QString& strPath, const QString& strFileName, QWidget* pwgt = 0);

protected:

public slots:
    void show_help();
    QString xorEncrypt(const QString &source, const QString &key);


private:
    QTextBrowser *ptxtBrowser;
    QPushButton *closeButton;
    QVBoxLayout *layout;
    QHBoxLayout *bottom_layout;
    QLabel *copywrite;
};

#endif // HELPWINDOW_H
