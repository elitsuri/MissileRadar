#include "Missile.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Missile::Missile(int id, double x, double y, double altitude, double speed, double heading)
    : id_(id), x_(x), y_(y), altitude_(altitude), speed_(speed),
    heading_(heading), status_(MissileStatus::Launched) {
}

void Missile::update(double deltaTime) {
    if (status_ != MissileStatus::Tracking && status_ != MissileStatus::Launched) {
        return;
    }

    // Convert heading to radians
    double headingRad = heading_ * M_PI / 180.0;

    // Update position based on velocity
    x_ += speed_ * std::cos(headingRad) * deltaTime;
    y_ += speed_ * std::sin(headingRad) * deltaTime;

    // Update status
    if (status_ == MissileStatus::Launched) {
        status_ = MissileStatus::Tracking;
    }
}

double Missile::distanceFrom(double targetX, double targetY) const {
    double dx = x_ - targetX;
    double dy = y_ - targetY;
    return std::sqrt(dx * dx + dy * dy);
}

// ShortRangeMissile
ShortRangeMissile::ShortRangeMissile(int id, double x, double y, double altitude, double speed, double heading)
    : Missile(id, x, y, altitude, speed, heading) {
}

// LongRangeMissile
LongRangeMissile::LongRangeMissile(int id, double x, double y, double altitude, double speed, double heading)
    : Missile(id, x, y, altitude, speed, heading) {
}

// BallisticMissile
BallisticMissile::BallisticMissile(int id, double x, double y, double altitude, double speed, double heading)
    : Missile(id, x, y, altitude, speed, heading) {
}