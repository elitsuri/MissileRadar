#include "MissileListModel.h"
#include "Missile.h"
#include "Simulation.h"
#include <QBrush>
#include <QColor>

MissileListModel::MissileListModel(Simulation* simulation, QObject* parent)
    : QAbstractTableModel(parent), simulation_(simulation) {
}

int MissileListModel::rowCount(const QModelIndex& parent) const {
    if (parent.isValid() || !simulation_) {
        return 0;
    }
    return static_cast<int>(simulation_->getMissiles().size());
}

int MissileListModel::columnCount(const QModelIndex& parent) const {
    if (parent.isValid()) {
        return 0;
    }
    return ColumnCount;
}

QVariant MissileListModel::data(const QModelIndex& index, int role) const {
    if (!index.isValid() || !simulation_) {
        return QVariant();
    }
    
    const auto& missiles = simulation_->getMissiles();
    if (index.row() >= static_cast<int>(missiles.size())) {
        return QVariant();
    }
    
    const Missile* missile = missiles[index.row()].get();
    if (!missile) {
        return QVariant();
    }
    
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
            case ID:
                return missile->getId();
            case Type:
                return QString::fromStdString(missile->getTypeName());
            case X:
                return QString::number(missile->getX(), 'f', 1);
            case Y:
                return QString::number(missile->getY(), 'f', 1);
            case Altitude:
                return QString::number(missile->getAltitude(), 'f', 0);
            case Speed:
                return QString::number(missile->getSpeed(), 'f', 1);
            case Status:
                return getStatusString(*missile);
            case ThreatLevel: {
                double threat = simulation_->getTracker().evaluateMissileThreat(*missile);
                return QString::number(threat * 100.0, 'f', 0) + "%";
            }
        }
    } else if (role == Qt::BackgroundRole && index.column() == ThreatLevel) {
        double threat = simulation_->getTracker().evaluateMissileThreat(*missile);
        if (threat >= 0.7) {
            return QBrush(QColor(255, 100, 100));
        } else if (threat >= 0.4) {
            return QBrush(QColor(255, 200, 100));
        } else {
            return QBrush(QColor(100, 255, 100));
        }
    }
    
    return QVariant();
}

QVariant MissileListModel::headerData(int section, Qt::Orientation orientation, int role) const {
    if (role != Qt::DisplayRole) {
        return QVariant();
    }
    
    if (orientation == Qt::Horizontal) {
        switch (section) {
            case ID: return "ID";
            case Type: return "Type";
            case X: return "X";
            case Y: return "Y";
            case Altitude: return "Altitude";
            case Speed: return "Speed";
            case Status: return "Status";
            case ThreatLevel: return "Threat";
        }
    }
    
    return QVariant();
}

void MissileListModel::refresh() {
    beginResetModel();
    endResetModel();
}

QString MissileListModel::getStatusString(const Missile& missile) const {
    switch (missile.getStatus()) {
        case MissileStatus::Launched: return "Launched";
        case MissileStatus::Tracking: return "Tracking";
        case MissileStatus::Intercepted: return "Intercepted";
        case MissileStatus::Lost: return "Lost";
        default: return "Unknown";
    }
}
