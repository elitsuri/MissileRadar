#include "MissileFactory.h"
#include <random>
#include <chrono>

MissileFactory::MissileFactory() 
    : rng_(std::chrono::steady_clock::now().time_since_epoch().count()),
      posDist_(-500.0, 500.0),
      altitudeDist_(1000.0, 15000.0),
      speedDist_(50.0, 200.0),
      headingDist_(0.0, 360.0) {
}

std::unique_ptr<Missile> MissileFactory::createMissile(MissileType type, int id) {
    double x = posDist_(rng_);
    double y = posDist_(rng_);
    double altitude = altitudeDist_(rng_);
    double speed = speedDist_(rng_);
    double heading = headingDist_(rng_);

    switch (type) {
        case MissileType::ShortRange:
            return std::make_unique<ShortRangeMissile>(id, x, y, altitude * 0.5, speed * 0.7, heading);
        case MissileType::LongRange:
            return std::make_unique<LongRangeMissile>(id, x, y, altitude, speed, heading);
        case MissileType::Ballistic:
            return std::make_unique<BallisticMissile>(id, x, y, altitude * 1.5, speed * 1.3, heading);
        default:
            return std::make_unique<ShortRangeMissile>(id, x, y, altitude, speed, heading);
    }
}

std::unique_ptr<Missile> MissileFactory::createRandomMissile(int id) {
    std::uniform_int_distribution<int> typeDist(0, 2);
    MissileType type = static_cast<MissileType>(typeDist(rng_));
    return createMissile(type, id);
}
