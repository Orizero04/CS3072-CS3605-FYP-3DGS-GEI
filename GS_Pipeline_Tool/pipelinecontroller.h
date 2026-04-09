#ifndef PIPELINECONTROLLER_H
#define PIPELINECONTROLLER_H

#include <QObject>
#include <QProcess>

class PipelineController : public QObject
{
    Q_OBJECT

public:
    explicit PipelineController(QObject *parent = nullptr);

    void runSfM(const QString &imagesPath, const QString &outputPath);
    void runGaussianTraining(const QString &outputPath, int iterations, int resolutionDownscale, bool debug);

signals:
    void logMessage(const QString &message);
    void finished();

private:
    enum Stage {
        None,
        FeatureExtraction,
        Matching,
        Mapping,
        Undistortion,
        GaussianTraining
    };

    Stage currentStage = None;

    QProcess *process;

    QString imagesDir;
    QString outputDir;
    QString databasePath;
    QString sparsePath;
    QString colmapDir;
    QString datasetDir;
    QString undistortedDir;
    QString modelDir;
    QString pythonExecutable;
    QString gsRepoDir;

    void runFeatureExtraction();
    void runMatching();
    void runMapper();
    void runImageUndistorter();
    void fixDatasetStructure();
};

#endif // PIPELINECONTROLLER_H
