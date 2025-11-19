#ifndef MISSILE_H
#define MISSILE_H

#include <string>

enum class MissileStatus {
    Launched,
    Tracking,
    Intercepted,
    Lost
};

enum class MissileType {
    ShortRange,
    LongRange,
    Ballistic
};

class Missile {
public:
    Missile(int id, double x, double y, double altitude, double speed, double heading);
    virtual ~Missile() = default;

    // Update missile position based on time
    void update(double deltaTime);

    // Getters
    int getId() const { return id_; }
    double getX() const { return x_; }
    double getY() const { return y_; }
    double getAltitude() const { return altitude_; }
    double getSpeed() const { return speed_; }
    double getHeading() const { return heading_; }
    MissileStatus getStatus() const { return status_; }
    virtual MissileType getType() const = 0;
    virtual std::string getTypeName() const = 0;

    // Setters
    void setStatus(MissileStatus status) { status_ = status; }
    void setPosition(double x, double y) { x_ = x; y_ = y; }

    // Calculate distance from a point
    double distanceFrom(double targetX, double targetY) const;

protected:
    int id_;
    double x_;
    double y_;
    double altitude_;
    double speed_;
    double heading_; // angle in degrees
    MissileStatus status_;
};

// Concrete missile types
class ShortRangeMissile : public Missile {
public:
    ShortRangeMissile(int id, double x, double y, double altitude, double speed, double heading);
    MissileType getType() const override { return MissileType::ShortRange; }
    std::string getTypeName() const override { return "Short Range"; }
};

class LongRangeMissile : public Missile {
public:
    LongRangeMissile(int id, double x, double y, double altitude, double speed, double heading);
    MissileType getType() const override { return MissileType::LongRange; }
    std::string getTypeName() const override { return "Long Range"; }
};

class BallisticMissile : public Missile {
public:
    BallisticMissile(int id, double x, double y, double altitude, double speed, double heading);
    MissileType getType() const override { return MissileType::Ballistic; }
    std::string getTypeName() const override { return "Ballistic"; }
};

#endif // MISSILE_H
