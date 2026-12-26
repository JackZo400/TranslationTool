#include "MainWindow.h"
#include "FileHandler.h"
#include <QApplication>
#include <QFile>
#include <QPushButton>
#include <QStandardPaths>
#include <QSettings>
#include <QTemporaryDir>
#include <QTextEdit>
#include <QTimer>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);
    QStandardPaths::setTestModeEnabled(true);
    QTemporaryDir dir;
    if (!dir.isValid())
        return 1;
    QSettings::setDefaultFormat(QSettings::IniFormat);
    QSettings::setPath(QSettings::NativeFormat, QSettings::UserScope, dir.path());
    MainWindow window;
    const auto edits = window.findChildren<QTextEdit*>();
    QPushButton* start = nullptr;
    for (auto* button : window.findChildren<QPushButton*>()) {
        if (button->text() == "开始翻译")
            start = button;
    }
    if (edits.size() != 2 || !start)
        return 2;

    const QString prefix = "【翻译结果】";
    const QString longText = QString("hello ").repeated(800).trimmed() + "!";
    edits.first()->setPlainText("Qt中文。\n第二行");
    start->click();
    QTimer::singleShot(1500, &window, [&]() {
        if (!start->isEnabled() || edits.last()->toPlainText() != prefix + "Qt 中文。\n第二行") {
            app.exit(3);
            return;
        }
        edits.first()->setPlainText(longText);
        start->click();
        QTimer::singleShot(1500, &window, [&]() {
            const QString result = edits.last()->toPlainText();
            if (!start->isEnabled() || result != prefix + longText) {
                app.exit(4);
                return;
            }
            FileHandler handler;
            QFile saved(dir.filePath("result.txt"));
            const bool ok = handler.writeFile(saved.fileName(), result)
                && saved.open(QIODevice::ReadOnly) && saved.readAll() == result.toUtf8();
            app.exit(ok ? 0 : 5);
        });
    });
    return app.exec();
}
