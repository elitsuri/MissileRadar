#ifndef RADARWIDGET_H
#define RADARWIDGET_H

#include <QWidget>
#include <QTimer>
#include <memory>

class Simulation;

class RadarWidget : public QWidget {
    Q_OBJECT

public:
    explicit RadarWidget(QWidget* parent = nullptr);
    
    void setSimulation(Simulation* simulation);
    void setShowGrid(bool show) { showGrid_ = show; update(); }
    void setShowTrails(bool show) { showTrails_ = show; update(); }

protected:
    void paintEvent(QPaintEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;

private slots:
    void updateSweep();

private:
    void drawRadarBackground(QPainter& painter);
    void drawRadarGrid(QPainter& painter);
    void drawSweepLine(QPainter& painter);
    void drawMissiles(QPainter& painter);
    void drawDefensePoint(QPainter& painter);
    QColor getThreatColor(double threatLevel) const;
    
    Simulation* simulation_;
    QTimer* sweepTimer_;
    double sweepAngle_;
    bool showGrid_;
    bool showTrails_;
};

#endif // RADARWIDGET_H
