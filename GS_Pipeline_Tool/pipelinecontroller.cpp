#include "pipelinecontroller.h"
#include <QDir>
#include <QFile>

PipelineController::PipelineController(QObject *parent)
    : QObject(parent),
    process(new QProcess(this))
{
    connect(process, &QProcess::readyReadStandardOutput, this, [=]() {
        emit logMessage(process->readAllStandardOutput());
    });

    connect(process, &QProcess::readyReadStandardError, this, [=]() {
        emit logMessage(process->readAllStandardError());
    });

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [=](int exitCode, QProcess::ExitStatus) {

                emit logMessage("Step finished with code: " + QString::number(exitCode));

                // Determine next step
                if (exitCode != 0) {
                    emit logMessage("Process failed. Stopping pipeline.");
                    return;
                }

                switch (currentStage) {
                case FeatureExtraction:
                    runMatching();
                    break;

                case Matching:
                    runMapper();
                    break;

                case Mapping:
                    emit logMessage("SfM Complete.");
                    runImageUndistorter();
                    break;

                case Undistortion:
                    fixDatasetStructure();
                    emit logMessage("Sfm and Undistortion Complete~");
                    emit finished();
                    break;

                default:
                    break;
                }
            });
}

void PipelineController::runSfM(const QString &imagesPath, const QString &outputPath)
{
    imagesDir = imagesPath;
    outputDir = outputPath;
    colmapDir = outputDir + "/colmap";
    datasetDir = outputDir + "/dataset";
    undistortedDir = datasetDir;
    databasePath = colmapDir + "/database.db";
    sparsePath = colmapDir + "/sparse";

    QDir().mkpath(sparsePath);
    QDir().mkpath(datasetDir);

    QDir().mkpath(colmapDir);

    runFeatureExtraction();
}

void PipelineController::runFeatureExtraction()
{
    currentStage = FeatureExtraction;
    emit logMessage("Running feature extraction...");
    QStringList args;
    args << "feature_extractor"
         << "--database_path" << databasePath
         << "--image_path" << imagesDir;

    process->start("P:/uni/FYP_3DGS/Colmap/bin/colmap.exe", args);
    if (!process->waitForStarted())
    {
        emit logMessage("Error: Failed to start colmap");
    }
}

void PipelineController::runMatching()
{
    currentStage = Matching;
    emit logMessage("Running matching...");
    QStringList args;
    args << "exhaustive_matcher"
         << "--database_path" << databasePath;

    process->start("P:/uni/FYP_3DGS/Colmap/bin/colmap.exe", args);
}

void PipelineController::runMapper()
{
    currentStage = Mapping;
    emit logMessage("Running mapper...");
    QStringList args;
    args << "mapper"
         << "--database_path" << databasePath
         << "--image_path" << imagesDir
         << "--output_path" << sparsePath;

    process->start("P:/uni/FYP_3DGS/Colmap/bin/colmap.exe", args);
}

void PipelineController::runImageUndistorter()
{
    currentStage = Undistortion;
    emit logMessage("Running image undistotion...");
    QStringList args;
    args << "image_undistorter"
         << "--image_path" << imagesDir
         << "--input_path" << sparsePath + "/0"
         << "--output_path" << undistortedDir
         << "--output_type" << "COLMAP";
    process->start("P:/uni/FYP_3DGS/Colmap/bin/colmap.exe", args);
}

void PipelineController::fixDatasetStructure()
{
    QString sparseRoot = datasetDir + "/sparse";
    QString modelZero = sparseRoot + "/0";

    QDir dir;
    dir.mkpath(modelZero);

    QStringList files;
    files << "cameras.bin"
          << "images.bin"
          << "points3D.bin";

    for (const QString &file : files)
    {
        QString source = sparseRoot + "/" + file;
        QString dest   = modelZero + "/" + file;

        if (QFile::exists(source))
        {
            QFile::remove(dest);      // prevent overwrite issues
            QFile::rename(source, dest);
        }
    }

    emit logMessage("Dataset structure fixed (sparse/0 created).");
}

void PipelineController::runGaussianTraining(const QString &outputPath, int iterations, int resolutionDownscale, bool debug)
{
    currentStage = GaussianTraining;

    QString datasetDir = outputPath + "/dataset";
    QString modelDir   = outputPath + "/model";

    QString gsRepoDir = "P:/uni/FYP_3DGS/GS/gaussian-splatting";
    QString pythonExecutable = gsRepoDir + "/venv/Scripts/python.exe";

    if (!QFile::exists(pythonExecutable)) { emit logMessage("ERROR: Python not found: " + pythonExecutable); return; }
    if (!QDir(datasetDir).exists())       { emit logMessage("ERROR: Dataset folder not found: " + datasetDir); return; }

    // graphdeco expects dataset/images and dataset/sparse/0
    if (!QDir(datasetDir + "/images").exists())    emit logMessage("WARN: dataset/images not found (check undistorter output)");
    if (!QFile::exists(datasetDir + "/sparse/0/images.bin") && !QFile::exists(datasetDir + "/sparse/0/images.txt"))
        emit logMessage("WARN: dataset/sparse/0 missing COLMAP model files");

    // clamp resolution downscale to safe values
    if (resolutionDownscale < 1) resolutionDownscale = 1;
    if (!(resolutionDownscale == 1 || resolutionDownscale == 2 || resolutionDownscale == 4 || resolutionDownscale == 8)) {
        emit logMessage("Resolution must be 1,2,4,8. Forcing 4.");
        resolutionDownscale = 4;
    }

    QDir().mkpath(modelDir);

    // prevent starting another run while one is active
    if (process->state() != QProcess::NotRunning) {
        emit logMessage("ERROR: A process is already running. Stop it before starting training.");
        return;
    }

    emit logMessage("Starting Gaussian Splatting training...");
    emit logMessage(QString("Iterations: %1").arg(iterations));
    emit logMessage(QString("Resolution downscale: %1").arg(resolutionDownscale));
    emit logMessage(debug ? "Debug mode ENABLED" : "Debug mode DISABLED");

    QStringList args;
    args << "-u" << gsRepoDir + "/train.py"
         << "-s" << datasetDir
         << "-m" << modelDir;

    if (debug) {
        args << "--iterations" << "500"
             << "--densify_until_iter" << "300"
             << "--sh_degree" << "0"
             << "--resolution" << "8";
    } else {
        args << "--iterations" << QString::number(iterations)
        << "--resolution" << QString::number(resolutionDownscale);
    }

    //Force unbuffered output
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONUNBUFFERED", "1");
    process->setProcessEnvironment(env);

    process->setWorkingDirectory(gsRepoDir);
    process->start(pythonExecutable, args);

    if (!process->waitForStarted(3000)) {
        emit logMessage("ERROR: Failed to start training: " + process->errorString());
        return;
    }
}
