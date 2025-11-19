#include "SimpleDistanceStrategy.h"
#include "Missile.h"
#include <algorithm>

SimpleDistanceStrategy::SimpleDistanceStrategy(double defenseX, double defenseY, double maxRange)
    : defenseX_(defenseX), defenseY_(defenseY), maxRange_(maxRange) {
}

double SimpleDistanceStrategy::evaluateThreat(const Missile& missile) const {
    double distance = missile.distanceFrom(defenseX_, defenseY_);
    
    if (distance >= maxRange_) {
        return 0.0;
    }
    
    // Closer missiles are more threatening
    double threatLevel = 1.0 - (distance / maxRange_);
    return std::clamp(threatLevel, 0.0, 1.0);
}
