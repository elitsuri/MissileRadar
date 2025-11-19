#ifndef ITRACKINGSTRATEGY_H
#define ITRACKINGSTRATEGY_H

class Missile;

// Strategy Pattern Interface
class ITrackingStrategy {
public:
    virtual ~ITrackingStrategy() = default;
    
    // Evaluate threat level (0.0 = no threat, 1.0 = maximum threat)
    virtual double evaluateThreat(const Missile& missile) const = 0;
    
    // Get strategy name
    virtual const char* getStrategyName() const = 0;
};

#endif // ITRACKINGSTRATEGY_H
