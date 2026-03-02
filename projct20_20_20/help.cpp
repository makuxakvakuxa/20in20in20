#include "help.h"

Help::Help(const QString& strPath, const QString& strFileName, QWidget* pwgt)
    : QWidget(pwgt, Qt::Window)
{
    setWindowTitle("Справка");
        resize(800, 600);

        // Центрируем окно
    QScreen *screen = QApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();
    move(screenGeometry.center() - rect().center());
    ptxtBrowser  = new QTextBrowser;
    ptxtBrowser->setSearchPaths(QStringList() << strPath);
    ptxtBrowser->setSource(QString(strFileName));
    QString filePath = strPath + strFileName;
    QFile file(filePath);
        if (file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            QTextStream stream(&file);
            stream.setCodec("UTF-8");
            QString content = stream.readAll();
            file.close();
            if (strFileName.endsWith(".html") || content.contains("<html>"))
            {
                        ptxtBrowser->setHtml(content);
            }
            else
            {
                        ptxtBrowser->setPlainText(content);
            }
        }

    closeButton = new QPushButton("Закрыть", this);
    connect(closeButton, &QPushButton::clicked, this, &Help::close);

    // Layout
    layout = new QVBoxLayout(this);
    layout->addWidget(ptxtBrowser);
    layout->addWidget(closeButton, 0, Qt::AlignCenter);
    bottom_layout = new QHBoxLayout();
    copywrite = new QLabel("ѤУёSѝгєрчBѐтЯњЯёћѫFËT@WUAG6NBs");
    QString key = "vbdsbsdrwbgrfbfdf fbtrggwgwv fb frbfssdved4v edvdavaVDVD rbsfbfbbfdbdedbfbefd";
    copywrite->setText(xorEncrypt(copywrite->text(), key));
    bottom_layout->addWidget(copywrite);
    layout->addLayout(bottom_layout);
    setLayout(layout);
}

void Help::show_help()
{
    show();
    raise();
    activateWindow();
}

QString Help::xorEncrypt(const QString &source, const QString &key) {
    QString result;
    result.reserve(source.length()); // Оптимизация памяти

    for (int i = 0; i < source.length(); ++i) {
        // Берем символ ключа по модулю длины ключа
        QChar keyChar = key[i % key.length()];

        // XOR кодов символов
        QChar encryptedChar(source[i].unicode() ^ keyChar.unicode());

        result.append(encryptedChar);
    }

    return result;
}
