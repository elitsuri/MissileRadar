#ifndef SIMPLEDISTANCESTRATEGY_H
#define SIMPLEDISTANCESTRATEGY_H

#include "ITrackingStrategy.h"

class SimpleDistanceStrategy : public ITrackingStrategy {
public:
    SimpleDistanceStrategy(double defenseX = 0.0, double defenseY = 0.0, double maxRange = 600.0);
    
    double evaluateThreat(const Missile& missile) const override;
    const char* getStrategyName() const override { return "Simple Distance"; }

private:
    double defenseX_;
    double defenseY_;
    double maxRange_;
};

#endif // SIMPLEDISTANCESTRATEGY_H
