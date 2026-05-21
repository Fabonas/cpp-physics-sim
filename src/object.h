#pragma once

#include "vec2.h"

// Physical body with mass, position, velocity and acceleration.
class Object {
    double mass = 10.0;

    Vec2 position;
    Vec2 velocity;
    Vec2 acceleration;

public:
    Object() = default;

    Object( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration );

    double getMass() const;

    const Vec2& getPosition() const;
    const Vec2& getVelocity() const;
    const Vec2& getAcceleration() const;

    void setMass( double );
    void setPosition( const Vec2& );
    void setVelocity( const Vec2& );
    void setAcceleration( const Vec2& );

    Vec2 displacementTo( const Object& other ) const;
};
