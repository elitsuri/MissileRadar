#include "RadarWidget.h"
#include "Simulation.h"
#include "SimulationConfig.h"
#include "Missile.h"
#include <QPainter>
#include <QPaintEvent>
#include <QMouseEvent>
#include <QToolTip>
#include <cmath>

RadarWidget::RadarWidget(QWidget* parent)
    : QWidget(parent),
      simulation_(nullptr),
      sweepAngle_(0.0),
      showGrid_(true),
      showTrails_(false) {
    
    setMinimumSize(600, 600);
    setMouseTracking(true);
    
    sweepTimer_ = new QTimer(this);
    connect(sweepTimer_, &QTimer::timeout, this, &RadarWidget::updateSweep);
    sweepTimer_->start(50);
}

void RadarWidget::setSimulation(Simulation* simulation) {
    simulation_ = simulation;
    if (simulation_) {
        connect(simulation_, &Simulation::simulationUpdated, this, QOverload<>::of(&QWidget::update));
    }
}

void RadarWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    drawRadarBackground(painter);
    if (showGrid_) {
        drawRadarGrid(painter);
    }
    drawSweepLine(painter);
    drawDefensePoint(painter);
    drawMissiles(painter);
}

void RadarWidget::drawRadarBackground(QPainter& painter) {
    painter.fillRect(rect(), QColor(10, 20, 30));
}

void RadarWidget::drawRadarGrid(QPainter& painter) {
    int centerX = width() / 2;
    int centerY = height() / 2;
    int radius = std::min(centerX, centerY) - 20;
    
    double radarRange = SimulationConfig::getInstance().getRadarRange();
    double scale = radius / radarRange;
    
    // Draw concentric circles
    painter.setPen(QPen(QColor(40, 60, 80), 1));
    for (int i = 1; i <= 5; ++i) {
        int r = static_cast<int>(radius * i / 5.0);
        painter.drawEllipse(centerX - r, centerY - r, 2 * r, 2 * r);
    }
    
    // Draw cross lines
    painter.drawLine(centerX - radius, centerY, centerX + radius, centerY);
    painter.drawLine(centerX, centerY - radius, centerX, centerY + radius);
}

void RadarWidget::drawSweepLine(QPainter& painter) {
    int centerX = width() / 2;
    int centerY = height() / 2;
    int radius = std::min(centerX, centerY) - 20;
    
    double angleRad = sweepAngle_ * M_PI / 180.0;
    int endX = centerX + static_cast<int>(radius * std::cos(angleRad));
    int endY = centerY + static_cast<int>(radius * std::sin(angleRad));
    
    // Draw sweep line with gradient
    QLinearGradient gradient(centerX, centerY, endX, endY);
    gradient.setColorAt(0, QColor(100, 255, 100, 200));
    gradient.setColorAt(1, QColor(100, 255, 100, 0));
    
    painter.setPen(QPen(QBrush(gradient), 2));
    painter.drawLine(centerX, centerY, endX, endY);
}

void RadarWidget::drawDefensePoint(QPainter& painter) {
    int centerX = width() / 2;
    int centerY = height() / 2;
    
    painter.setPen(QPen(Qt::white, 2));
    painter.setBrush(Qt::white);
    painter.drawEllipse(centerX - 5, centerY - 5, 10, 10);
    
    // Draw cross
    painter.drawLine(centerX - 10, centerY, centerX + 10, centerY);
    painter.drawLine(centerX, centerY - 10, centerX, centerY + 10);
}

void RadarWidget::drawMissiles(QPainter& painter) {
    if (!simulation_) {
        return;
    }
    
    int centerX = width() / 2;
    int centerY = height() / 2;
    int radius = std::min(centerX, centerY) - 20;
    
    double radarRange = SimulationConfig::getInstance().getRadarRange();
    double scale = radius / radarRange;
    
    for (const auto& missile : simulation_->getMissiles()) {
        if (!missile) continue;
        
        int x = centerX + static_cast<int>(missile->getX() * scale);
        int y = centerY + static_cast<int>(missile->getY() * scale);
        
        // Get threat level for color
        double threat = simulation_->getTracker().evaluateMissileThreat(*missile);
        QColor color = getThreatColor(threat);
        
        painter.setPen(QPen(color, 2));
        painter.setBrush(color);
        
        // Draw missile blip
        int size = 6 + static_cast<int>(threat * 4);
        painter.drawEllipse(x - size/2, y - size/2, size, size);
        
        // Draw direction indicator
        double headingRad = missile->getHeading() * M_PI / 180.0;
        int dirX = x + static_cast<int>(15 * std::cos(headingRad));
        int dirY = y + static_cast<int>(15 * std::sin(headingRad));
        painter.drawLine(x, y, dirX, dirY);
    }
}

QColor RadarWidget::getThreatColor(double threatLevel) const {
    if (threatLevel >= 0.7) {
        return QColor(255, 50, 50);
    } else if (threatLevel >= 0.4) {
        return QColor(255, 200, 50);
    } else {
        return QColor(50, 255, 50);
    }
}

void RadarWidget::updateSweep() {
    sweepAngle_ += 2.0;
    if (sweepAngle_ >= 360.0) {
        sweepAngle_ -= 360.0;
    }
    update();
}

void RadarWidget::mouseMoveEvent(QMouseEvent* event) {
    if (!simulation_) {
        return;
    }
    
    int centerX = width() / 2;
    int centerY = height() / 2;
    int radius = std::min(centerX, centerY) - 20;
    
    double radarRange = SimulationConfig::getInstance().getRadarRange();
    double scale = radius / radarRange;
    
    // Find missile under cursor
    for (const auto& missile : simulation_->getMissiles()) {
        if (!missile) continue;
        
        int x = centerX + static_cast<int>(missile->getX() * scale);
        int y = centerY + static_cast<int>(missile->getY() * scale);
        
        int dx = event->pos().x() - x;
        int dy = event->pos().y() - y;
        
        if (dx * dx + dy * dy < 100) {
            double threat = simulation_->getTracker().evaluateMissileThreat(*missile);
            QString tooltip = QString("ID: %1\nType: %2\nAlt: %3\nSpeed: %4\nThreat: %5%")
                .arg(missile->getId())
                .arg(QString::fromStdString(missile->getTypeName()))
                .arg(missile->getAltitude(), 0, 'f', 0)
                .arg(missile->getSpeed(), 0, 'f', 1)
                .arg(threat * 100.0, 0, 'f', 0);
            QToolTip::showText(event->globalPosition().toPoint(), tooltip, this);
            return;
        }
    }
    
    QToolTip::hideText();
}
