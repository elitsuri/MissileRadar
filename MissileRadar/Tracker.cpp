#include "Tracker.h"
#include "Missile.h"
#include "SimpleDistanceStrategy.h"

Tracker::Tracker() {
    // Default strategy
    strategy_ = std::make_unique<SimpleDistanceStrategy>();
}

void Tracker::setStrategy(std::unique_ptr<ITrackingStrategy> strategy) {
    if (strategy) {
        strategy_ = std::move(strategy);
    }
}

double Tracker::evaluateMissileThreat(const Missile& missile) const {
    if (!strategy_) {
        return 0.0;
    }
    return strategy_->evaluateThreat(missile);
}

bool Tracker::isInThreatZone(const Missile& missile, double threshold) const {
    return evaluateMissileThreat(missile) >= threshold;
}

void Tracker::classifyMissiles(const std::vector<std::unique_ptr<Missile>>& missiles,
                               std::vector<const Missile*>& highThreat,
                               std::vector<const Missile*>& mediumThreat,
                               std::vector<const Missile*>& lowThreat) const {
    highThreat.clear();
    mediumThreat.clear();
    lowThreat.clear();
    
    for (const auto& missile : missiles) {
        if (!missile) continue;
        
        double threat = evaluateMissileThreat(*missile);
        
        if (threat >= 0.7) {
            highThreat.push_back(missile.get());
        } else if (threat >= 0.4) {
            mediumThreat.push_back(missile.get());
        } else {
            lowThreat.push_back(missile.get());
        }
    }
}
