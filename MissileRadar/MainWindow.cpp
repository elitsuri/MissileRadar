#include "MainWindow.h"
#include "Simulation.h"
#include "RadarWidget.h"
#include "MissileListModel.h"
#include "SimpleDistanceStrategy.h"
#include "AltitudeSensitiveStrategy.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QTableView>
#include <QSlider>
#include <QComboBox>
#include <QLabel>
#include <QGroupBox>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QStatusBar>
#include <QHeaderView>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    
    setWindowTitle("Missile Tracker System");
    resize(1400, 800);
    
    // Create simulation
    simulation_ = std::make_unique<Simulation>();
    
    // Create UI
    createMenuBar();
    createCentralWidget();
    createStatusBar();
    
    // Connect signals
    connect(simulation_.get(), &Simulation::simulationUpdated, this, &MainWindow::onSimulationUpdated);
    
    // Add some initial missiles
    for (int i = 0; i < 5; ++i) {
        simulation_->addRandomMissile();
    }
}

MainWindow::~MainWindow() = default;

void MainWindow::createMenuBar() {
    QMenuBar* menuBar = new QMenuBar(this);
    setMenuBar(menuBar);
    
    // File menu
    QMenu* fileMenu = menuBar->addMenu("&File");
    QAction* exitAction = fileMenu->addAction("E&xit");
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);
    
    // View menu
    QMenu* viewMenu = menuBar->addMenu("&View");
    QAction* gridAction = viewMenu->addAction("Toggle Radar &Grid");
    connect(gridAction, &QAction::triggered, this, &MainWindow::toggleRadarGrid);
    
    QAction* trailsAction = viewMenu->addAction("Toggle &Trails");
    connect(trailsAction, &QAction::triggered, this, &MainWindow::toggleTrails);
    
    // Simulation menu
    QMenu* simMenu = menuBar->addMenu("&Simulation");
    QAction* startAction = simMenu->addAction("&Start");
    connect(startAction, &QAction::triggered, this, &MainWindow::onStartClicked);
    
    QAction* pauseAction = simMenu->addAction("&Pause");
    connect(pauseAction, &QAction::triggered, this, &MainWindow::onPauseClicked);
    
    QAction* resetAction = simMenu->addAction("&Reset");
    connect(resetAction, &QAction::triggered, this, &MainWindow::onResetClicked);
}

void MainWindow::createCentralWidget() {
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    
    // Left side - Radar
    radarWidget_ = new RadarWidget();
    radarWidget_->setSimulation(simulation_.get());
    mainLayout->addWidget(radarWidget_, 2);
    
    // Right side - Controls and Table
    QVBoxLayout* rightLayout = new QVBoxLayout();
    mainLayout->addLayout(rightLayout, 1);
    
    // Control Panel
    QGroupBox* controlGroup = new QGroupBox("Control Panel");
    QVBoxLayout* controlLayout = new QVBoxLayout(controlGroup);
    
    // Buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    startButton_ = new QPushButton("Start");
    pauseButton_ = new QPushButton("Pause");
    resetButton_ = new QPushButton("Reset");
    addMissileButton_ = new QPushButton("Add Missile");
    
    connect(startButton_, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    connect(pauseButton_, &QPushButton::clicked, this, &MainWindow::onPauseClicked);
    connect(resetButton_, &QPushButton::clicked, this, &MainWindow::onResetClicked);
    connect(addMissileButton_, &QPushButton::clicked, this, &MainWindow::onAddMissileClicked);
    
    buttonLayout->addWidget(startButton_);
    buttonLayout->addWidget(pauseButton_);
    buttonLayout->addWidget(resetButton_);
    controlLayout->addLayout(buttonLayout);
    controlLayout->addWidget(addMissileButton_);
    
    // Strategy selection
    controlLayout->addWidget(new QLabel("Tracking Strategy:"));
    strategyCombo_ = new QComboBox();
    strategyCombo_->addItem("Simple Distance");
    strategyCombo_->addItem("Altitude Sensitive");
    connect(strategyCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onStrategyChanged);
    controlLayout->addWidget(strategyCombo_);
    
    // Speed control
    controlLayout->addWidget(new QLabel("Simulation Speed:"));
    speedSlider_ = new QSlider(Qt::Horizontal);
    speedSlider_->setMinimum(10);
    speedSlider_->setMaximum(500);
    speedSlider_->setValue(100);
    connect(speedSlider_, &QSlider::valueChanged, this, &MainWindow::onSpeedChanged);
    controlLayout->addWidget(speedSlider_);
    
    speedLabel_ = new QLabel("1.0x");
    controlLayout->addWidget(speedLabel_);
    
    rightLayout->addWidget(controlGroup);
    
    // Missile Table
    QGroupBox* tableGroup = new QGroupBox("Missile List");
    QVBoxLayout* tableLayout = new QVBoxLayout(tableGroup);
    
    missileTable_ = new QTableView();
    missileModel_ = new MissileListModel(simulation_.get(), this);
    missileTable_->setModel(missileModel_);
    missileTable_->horizontalHeader()->setStretchLastSection(true);
    missileTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    missileTable_->setAlternatingRowColors(true);
    
    tableLayout->addWidget(missileTable_);
    rightLayout->addWidget(tableGroup);
}

void MainWindow::createStatusBar() {
    statusBar_ = new QStatusBar(this);
    setStatusBar(statusBar_);
    updateStatusBar();
}

void MainWindow::onStartClicked() {
    simulation_->start();
    startButton_->setEnabled(false);
    pauseButton_->setEnabled(true);
}

void MainWindow::onPauseClicked() {
    simulation_->pause();
    startButton_->setEnabled(true);
    pauseButton_->setEnabled(false);
}

void MainWindow::onResetClicked() {
    simulation_->reset();
    startButton_->setEnabled(true);
    pauseButton_->setEnabled(false);
    missileModel_->refresh();
}

void MainWindow::onAddMissileClicked() {
    simulation_->addRandomMissile();
    missileModel_->refresh();
}

void MainWindow::onStrategyChanged(int index) {
    if (index == 0) {
        simulation_->getTracker().setStrategy(std::make_unique<SimpleDistanceStrategy>());
    } else if (index == 1) {
        simulation_->getTracker().setStrategy(std::make_unique<AltitudeSensitiveStrategy>());
    }
}

void MainWindow::onSpeedChanged(int value) {
    double speed = value / 100.0;
    simulation_->setSpeedMultiplier(speed);
    speedLabel_->setText(QString("%1x").arg(speed, 0, 'f', 1));
}

void MainWindow::onSimulationUpdated() {
    missileModel_->refresh();
    updateStatusBar();
}

void MainWindow::updateStatusBar() {
    int missileCount = static_cast<int>(simulation_->getMissiles().size());
    QString status = QString("Missiles in air: %1 | Status: %2")
        .arg(missileCount)
        .arg(simulation_->isRunning() ? "Running" : "Paused");
    statusBar_->showMessage(status);
}

void MainWindow::toggleRadarGrid() {
    static bool showGrid = true;
    showGrid = !showGrid;
    radarWidget_->setShowGrid(showGrid);
}

void MainWindow::toggleTrails() {
    static bool showTrails = false;
    showTrails = !showTrails;
    radarWidget_->setShowTrails(showTrails);
}
