#ifndef MISSILELISTMODEL_H
#define MISSILELISTMODEL_H

#include <QAbstractTableModel>
#include <vector>
#include <memory>

class Missile;
class Simulation;

// MVC Pattern - Model
class MissileListModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Column {
        ID = 0,
        Type,
        X,
        Y,
        Altitude,
        Speed,
        Status,
        ThreatLevel,
        ColumnCount
    };

    explicit MissileListModel(Simulation* simulation, QObject* parent = nullptr);
    
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

public slots:
    void refresh();

private:
    Simulation* simulation_;
    QString getStatusString(const Missile& missile) const;
};

#endif // MISSILELISTMODEL_H
