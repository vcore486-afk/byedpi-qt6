#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    outputLabel = ui->outputLabel;
    outputLabel->show();
    statusLabel = ui->statusLabel;
    statusLabel->show();
    // Проверяем наличие процесса 'ciadpi' при старте программы
    checkProcessState();
    QProcess check;
    check.start("pgrep", QStringList() << "ciadpi");
    check.waitForFinished(300);

    if (!check.readAllStandardOutput().isEmpty()) {
        startLogMonitor();
    }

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
        statusLabel->setText("Процесс ciadpi обнаружен.");
    } else {
        outputLabel->setText("Процесс ciadpi не найден.");
        statusLabel->setText("Процесс ciadpi не обнаружен.");
    }
}


void MainWindow::on_startButton_clicked()
{
    QString logFile = "/tmp/byedpi.log";

    QString command =
        "ciadpi -Ku -a1 -An -o1 -At,r,s -d1 --ip 127.0.0.1  --debug 1 -p 8080"
        "> " + logFile + " 2>&1";

    bool success = QProcess::startDetached("/bin/sh",
                                           QStringList() << "-c" << command);

    startLogMonitor();
    
    if (!success)
    {
        outputLabel->setText("Ошибка запуска ciadpi");
    }
    else
    {
        outputLabel->setText("ciadpi запущен, лог: /tmp/byedpi.log");
    }

checkProcessState();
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
        statusLabel->setText("✅ ciadpi остановлен");
    } else {
        outputLabel->setText("❌ ciadpi всё ещё работает (PID: " + pid + ")");
        statusLabel->setText("❌ ciadpi всё ещё работает (PID: " + pid + ")");
}

}

void MainWindow::startLogMonitor()
{
    if (logProcess)
        return;

    logProcess = new QProcess(this);

    connect(logProcess, &QProcess::readyReadStandardOutput,
            this, [this]() {

        QString text = QString::fromUtf8(
            logProcess->readAllStandardOutput());

        for (const QString &line :
             text.split('\n', Qt::SkipEmptyParts)) {

            ui->proxyLog->append(line);
        }
    });

    logProcess->start("/usr/bin/tail",
                      {"-F", "/tmp/byedpi.log"});
}