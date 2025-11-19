#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>

class Simulation;
class RadarWidget;
class MissileListModel;
class QTableView;
class QPushButton;
class QSlider;
class QComboBox;
class QLabel;
class QStatusBar;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onStartClicked();
    void onPauseClicked();
    void onResetClicked();
    void onAddMissileClicked();
    void onStrategyChanged(int index);
    void onSpeedChanged(int value);
    void onSimulationUpdated();
    void toggleRadarGrid();
    void toggleTrails();

private:
    void createMenuBar();
    void createCentralWidget();
    void createStatusBar();
    void updateStatusBar();
    
    std::unique_ptr<Simulation> simulation_;
    RadarWidget* radarWidget_;
    MissileListModel* missileModel_;
    QTableView* missileTable_;
    QPushButton* startButton_;
    QPushButton* pauseButton_;
    QPushButton* resetButton_;
    QPushButton* addMissileButton_;
    QComboBox* strategyCombo_;
    QSlider* speedSlider_;
    QLabel* speedLabel_;
    QStatusBar* statusBar_;
};

#endif // MAINWINDOW_H
