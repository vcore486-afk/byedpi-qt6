#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    outputLabel = ui->outputLabel;
   outputLabel->show();
    // Проверяем наличие процесса 'ciadpi' при старте программы
    checkProcessState();

}

MainWindow::~MainWindow()
{
    delete ui;
}


// Метод для проверки состояния процесса
void MainWindow::checkProcessState()
{
    QProcess psProcess;
    psProcess.start("ps", {"aux"});

    if (!psProcess.waitForFinished(2000)) {
        outputLabel->setText("Ошибка выполнения ps");
        return;
    }

    QByteArray psOutput = psProcess.readAllStandardOutput();

    if (psOutput.contains("ciadpi")) {
        outputLabel->setText("Процесс ciadpi обнаружен.");
    } else {
        outputLabel->setText("Процесс ciadpi не найден.");
    }
}



void MainWindow::on_startButton_clicked()
{
    QString program = "ciadpi";
    QStringList arguments;
    arguments << "-Ku" << "-a1" << "-An" << "-o1" << "-At,r,s" << "-d1" << "--ip" << "127.0.0.1" << "-p" << "8080";


    bool success = QProcess::startDetached(program, arguments); // Запускаем процесс в фоновом режиме

    if (!success)
    {
        outputLabel->setText("Ошибка запуска процесса.");
    }
    else
    {
        outputLabel->setText("Процесс запущен успешно!");
    }
}

QString MainWindow::getCiadpiPid()
{
    QProcess ps;
    ps.start("pgrep", {"-f", "ciadpi"});
    ps.waitForFinished(1000);
    return QString(ps.readAllStandardOutput()).trimmed();
}


void MainWindow::on_stopButton_clicked()
{
        QProcess kill;
    kill.start("pkill", {"-9", "ciadpi"});
    kill.waitForFinished();

    QString pid = getCiadpiPid();
    if (pid.isEmpty()) {
        outputLabel->setText("✅ ciadpi остановлен");
    } else {
        outputLabel->setText("❌ ciadpi всё ещё работает (PID: " + pid + ")");
}

}