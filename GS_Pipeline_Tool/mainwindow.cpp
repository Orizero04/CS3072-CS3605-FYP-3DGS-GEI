#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QProcess>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    ,currentProcess(nullptr)
{
    ui->setupUi(this);
    // Browse Images
    connect(ui->browseImagesBtn, &QPushButton::clicked, this, [=]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Select Images Folder");
        if (!dir.isEmpty()) {
            ui->imagesPathEdit->setText(dir);
            ui->logWindow->appendPlainText("Images folder selected: " + dir);
        }
    });

    // Browse Output
    connect(ui->browseOutputBtn, &QPushButton::clicked, this, [=]() {
        QString dir = QFileDialog::getExistingDirectory(this, "Select Output Folder");
        if (!dir.isEmpty()) {
            ui->outputPathEdit->setText(dir);
            ui->logWindow->appendPlainText("Output folder selected: " + dir);
        }
    });

    controller = new PipelineController(this);
    connect(controller, &PipelineController::logMessage, ui -> logWindow, &QPlainTextEdit::appendPlainText);
    //Camera Structure position/normalization
    connect(ui->runSfmBtn, &QPushButton::clicked, this, [=]()
    {
        QString imagesPath = ui->imagesPathEdit->text();
        QString outputPath = ui->outputPathEdit->text();
        if(imagesPath.isEmpty() || outputPath.isEmpty())
        {
            ui -> logWindow -> appendPlainText("Please select folders First");
                return;
        }
        controller -> runSfM(imagesPath,outputPath);
    });
    //Training Button
    connect(ui->trainGSBtn, &QPushButton::clicked, this, [=]()
            {
                QString imagesPath = ui->imagesPathEdit->text();
                QString outputPath = ui->outputPathEdit->text();
                int iterations = ui->iterationsSpinBox->value();
                int resolutionDownscale = ui->resolutionSpinBox->value();
                bool debug = ui->debugCheckBox->isChecked();
                if(imagesPath.isEmpty() || outputPath.isEmpty())
                {
                    ui -> logWindow -> appendPlainText("Please select folders First");
                    return;
                }
                controller->runGaussianTraining(outputPath, iterations, resolutionDownscale, debug);
            });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::runCommand(const QString &program, const QStringList &arguements)
{
    if (currentProcess)
    {
        currentProcess->deleteLater();
    }
    currentProcess = new QProcess(this);
    connect(currentProcess, &QProcess::readyReadStandardOutput, this, [=]()
    {
        ui->logWindow->appendPlainText(currentProcess->readAllStandardOutput());
    });
    connect(currentProcess, &QProcess::readyReadStandardOutput, this, [=]()
    {
        ui->logWindow->appendPlainText(currentProcess->readAllStandardError());
    });
    connect(currentProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, [=](int exitCode, QProcess::ExitStatus)
    {
        ui->logWindow->appendPlainText("Process finshed with code: " +QString::number(exitCode));
    });
    ui->logWindow->appendPlainText("Running: " + program);
    currentProcess->start(program, arguements);
}
