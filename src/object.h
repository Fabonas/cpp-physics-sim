#pragma once

#include "vec2.h"

// ---------------------------------------------------------------------------
// Object represents a physical body with mass, position, velocity and
// acceleration.
//
// It follows value semantics: it can be copied and moved freely.  Because
// the simulation now stores Objects by value (not by pointer) we do not
// need to worry about manual memory management.
// ---------------------------------------------------------------------------

class Object {
    double mass = 10.0;

    Vec2 position;
    Vec2 velocity;
    Vec2 acceleration;

public:
    Object() = default;

    Object( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration );

    void setValues( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration );

    double getMass() const;

    // Returning const Vec2& avoids copying the 16-byte struct.
    // For tiny types the compiler would probably inline the copy anyway,
    // but const& is the idiomatic pattern for read-only accessors.
    const Vec2& getPosition() const;
    const Vec2& getVelocity() const;
    const Vec2& getAcceleration() const;

    void setMass( double );
    void setPosition( const Vec2& );
    void setVelocity( const Vec2& );
    void setAcceleration( const Vec2& );

    double distanceTo( const Object& other ) const;
    Vec2   displacementTo( const Object& other ) const;
};
