#ifndef TRACKER_H
#define TRACKER_H

#include "ITrackingStrategy.h"
#include <memory>
#include <vector>

class Missile;

class Tracker {
public:
    Tracker();
    
    // Set tracking strategy
    void setStrategy(std::unique_ptr<ITrackingStrategy> strategy);
    
    // Get current strategy
    ITrackingStrategy* getStrategy() const { return strategy_.get(); }
    
    // Evaluate threat for a single missile
    double evaluateMissileThreat(const Missile& missile) const;
    
    // Check if missile is in threat zone
    bool isInThreatZone(const Missile& missile, double threshold = 0.5) const;
    
    // Classify missiles by threat level
    void classifyMissiles(const std::vector<std::unique_ptr<Missile>>& missiles,
                         std::vector<const Missile*>& highThreat,
                         std::vector<const Missile*>& mediumThreat,
                         std::vector<const Missile*>& lowThreat) const;

private:
    std::unique_ptr<ITrackingStrategy> strategy_;
};

#endif // TRACKER_H
