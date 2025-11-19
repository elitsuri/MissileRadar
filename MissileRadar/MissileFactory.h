#ifndef MISSILEFACTORY_H
#define MISSILEFACTORY_H

#include "Missile.h"
#include <memory>
#include <random>

// Factory Method Pattern
class MissileFactory {
public:
    MissileFactory();
    
    // Create missile of specific type
    std::unique_ptr<Missile> createMissile(MissileType type, int id);
    
    // Create random missile
    std::unique_ptr<Missile> createRandomMissile(int id);

private:
    std::mt19937 rng_;
    std::uniform_real_distribution<double> posDist_;
    std::uniform_real_distribution<double> altitudeDist_;
    std::uniform_real_distribution<double> speedDist_;
    std::uniform_real_distribution<double> headingDist_;
};

#endif // MISSILEFACTORY_H
