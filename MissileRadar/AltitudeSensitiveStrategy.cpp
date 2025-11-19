#include "AltitudeSensitiveStrategy.h"
#include "Missile.h"
#include <algorithm>
#include <cmath>

AltitudeSensitiveStrategy::AltitudeSensitiveStrategy(double defenseX, double defenseY, 
                                                     double maxRange, double optimalAltitude)
    : defenseX_(defenseX), defenseY_(defenseY), maxRange_(maxRange), 
      optimalAltitude_(optimalAltitude) {
}

double AltitudeSensitiveStrategy::evaluateThreat(const Missile& missile) const {
    double distance = missile.distanceFrom(defenseX_, defenseY_);
    
    if (distance >= maxRange_) {
        return 0.0;
    }
    
    // Distance component
    double distanceThreat = 1.0 - (distance / maxRange_);
    
    // Altitude component (missiles at optimal altitude are more threatening)
    double altitudeDiff = std::abs(missile.getAltitude() - optimalAltitude_);
    double altitudeFactor = 1.0 - std::min(altitudeDiff / optimalAltitude_, 1.0);
    
    // Combined threat (weighted average)
    double threatLevel = 0.7 * distanceThreat + 0.3 * altitudeFactor;
    
    return std::clamp(threatLevel, 0.0, 1.0);
}
