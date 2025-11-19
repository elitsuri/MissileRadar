#ifndef ALTITUDESENSITIVESTRATEGY_H
#define ALTITUDESENSITIVESTRATEGY_H

#include "ITrackingStrategy.h"

class AltitudeSensitiveStrategy : public ITrackingStrategy {
public:
    AltitudeSensitiveStrategy(double defenseX = 0.0, double defenseY = 0.0, 
                             double maxRange = 600.0, double optimalAltitude = 5000.0);
    
    double evaluateThreat(const Missile& missile) const override;
    const char* getStrategyName() const override { return "Altitude Sensitive"; }

private:
    double defenseX_;
    double defenseY_;
    double maxRange_;
    double optimalAltitude_;
};

#endif // ALTITUDESENSITIVESTRATEGY_H
