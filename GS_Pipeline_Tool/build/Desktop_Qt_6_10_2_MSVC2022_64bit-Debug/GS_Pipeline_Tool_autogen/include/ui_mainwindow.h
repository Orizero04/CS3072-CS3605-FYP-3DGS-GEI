/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QLabel *FselInput;
    QLineEdit *imagesPathEdit;
    QPushButton *browseImagesBtn;
    QLabel *FselOutput;
    QLineEdit *outputPathEdit;
    QPushButton *browseOutputBtn;
    QComboBox *engineCombo;
    QPushButton *runSfmBtn;
    QPushButton *trainGSBtn;
    QLabel *Valitteration;
    QSpinBox *iterationsSpinBox;
    QLabel *ValResolution;
    QSpinBox *resolutionSpinBox;
    QCheckBox *debugCheckBox;
    QPushButton *exportBtn;
    QPlainTextEdit *logWindow;
    QProgressBar *progressBar;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(672, 600);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        FselInput = new QLabel(centralwidget);
        FselInput->setObjectName("FselInput");

        verticalLayout_2->addWidget(FselInput);

        imagesPathEdit = new QLineEdit(centralwidget);
        imagesPathEdit->setObjectName("imagesPathEdit");

        verticalLayout_2->addWidget(imagesPathEdit);

        browseImagesBtn = new QPushButton(centralwidget);
        browseImagesBtn->setObjectName("browseImagesBtn");

        verticalLayout_2->addWidget(browseImagesBtn);

        FselOutput = new QLabel(centralwidget);
        FselOutput->setObjectName("FselOutput");

        verticalLayout_2->addWidget(FselOutput);

        outputPathEdit = new QLineEdit(centralwidget);
        outputPathEdit->setObjectName("outputPathEdit");

        verticalLayout_2->addWidget(outputPathEdit);

        browseOutputBtn = new QPushButton(centralwidget);
        browseOutputBtn->setObjectName("browseOutputBtn");

        verticalLayout_2->addWidget(browseOutputBtn);

        engineCombo = new QComboBox(centralwidget);
        engineCombo->addItem(QString());
        engineCombo->addItem(QString());
        engineCombo->setObjectName("engineCombo");

        verticalLayout_2->addWidget(engineCombo);

        runSfmBtn = new QPushButton(centralwidget);
        runSfmBtn->setObjectName("runSfmBtn");

        verticalLayout_2->addWidget(runSfmBtn);

        trainGSBtn = new QPushButton(centralwidget);
        trainGSBtn->setObjectName("trainGSBtn");

        verticalLayout_2->addWidget(trainGSBtn);

        Valitteration = new QLabel(centralwidget);
        Valitteration->setObjectName("Valitteration");

        verticalLayout_2->addWidget(Valitteration);

        iterationsSpinBox = new QSpinBox(centralwidget);
        iterationsSpinBox->setObjectName("iterationsSpinBox");
        iterationsSpinBox->setMinimum(100);
        iterationsSpinBox->setMaximum(30000);
        iterationsSpinBox->setValue(2500);

        verticalLayout_2->addWidget(iterationsSpinBox);

        ValResolution = new QLabel(centralwidget);
        ValResolution->setObjectName("ValResolution");

        verticalLayout_2->addWidget(ValResolution);

        resolutionSpinBox = new QSpinBox(centralwidget);
        resolutionSpinBox->setObjectName("resolutionSpinBox");
        resolutionSpinBox->setMinimum(1);
        resolutionSpinBox->setMaximum(16);
        resolutionSpinBox->setValue(4);

        verticalLayout_2->addWidget(resolutionSpinBox);

        debugCheckBox = new QCheckBox(centralwidget);
        debugCheckBox->setObjectName("debugCheckBox");

        verticalLayout_2->addWidget(debugCheckBox);

        exportBtn = new QPushButton(centralwidget);
        exportBtn->setObjectName("exportBtn");

        verticalLayout_2->addWidget(exportBtn);

        logWindow = new QPlainTextEdit(centralwidget);
        logWindow->setObjectName("logWindow");

        verticalLayout_2->addWidget(logWindow);

        progressBar = new QProgressBar(centralwidget);
        progressBar->setObjectName("progressBar");
        progressBar->setValue(0);

        verticalLayout_2->addWidget(progressBar);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 672, 21));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        FselInput->setText(QCoreApplication::translate("MainWindow", "Images Folder", nullptr));
        browseImagesBtn->setText(QCoreApplication::translate("MainWindow", "Browse Images", nullptr));
        FselOutput->setText(QCoreApplication::translate("MainWindow", "Output Folder", nullptr));
        browseOutputBtn->setText(QCoreApplication::translate("MainWindow", "Browse Output", nullptr));
        engineCombo->setItemText(0, QCoreApplication::translate("MainWindow", "Unity", nullptr));
        engineCombo->setItemText(1, QCoreApplication::translate("MainWindow", "Unreal", nullptr));

        runSfmBtn->setText(QCoreApplication::translate("MainWindow", "Compute Camera Position", nullptr));
        trainGSBtn->setText(QCoreApplication::translate("MainWindow", "Train 3DGS", nullptr));
        Valitteration->setText(QCoreApplication::translate("MainWindow", "Itteration value", nullptr));
        ValResolution->setText(QCoreApplication::translate("MainWindow", "Resolution Value", nullptr));
        debugCheckBox->setText(QCoreApplication::translate("MainWindow", "Debug Mode (Fast Preview)", nullptr));
        exportBtn->setText(QCoreApplication::translate("MainWindow", "Export", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
