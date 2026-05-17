#pragma once
#include "vec2.h"

class Object {
    double mass = 10.0;

    Vec2 position;
    Vec2 velocity;
    Vec2 acceleration;

   public:
    Object();

    Object( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration );

    void setValues( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration );

    double getMass() const;
    Vec2   getPosition() const;
    Vec2   getVelocity() const;
    Vec2   getAcceleration() const;
    void   setMass( double );
    void   setPosition( Vec2 );
    void   setVelocity( Vec2 );
    void   setAcceleration( Vec2 );

    double distanceTo( const Object& other ) const;
    Vec2   displacementTo( const Object& other ) const;
};
