#ifndef OBJECT_H
#define OBJECT_H

#include "vec2.h"

// Object = a single physical body (planet, star, particle, etc.).
//
// Design note: this class is deliberately "dumb". It only stores state
// (mass, position, velocity, acceleration). It does NOT calculate forces.
//
// WHY? Because of the STRATEGY pattern. The Strategy pattern says:
//   "Keep the data separate from the algorithm that operates on it."
//
// Object is the DATA. A PhysicsEngine (NewtonianEngine, GR engine, etc.)
// is the ALGORITHM. If you mixed force calculations into Object, then every
// time you swapped from Newton to GR you would have to rewrite Object. By
// keeping Object as pure storage, it becomes a stable foundation that never
// changes. The physics lives in interchangeable strategy classes instead.
//
// In C++ terms: Object has no virtual functions, no inheritance, and no
// pointer members. That makes it cheap to copy into a std::vector and fast
// to iterate over. The physics engine reads Object state, computes forces,
// and writes updated accelerations/velocities/positions back into the same
// objects. Object is the shared vocabulary between different physics systems.
//
// MISSING PIECE: Object currently only has getters and a bulk setter.
// When you implement a PhysicsEngine strategy, you will probably want
// individual setters like setVelocity(), setPosition(), setAcceleration().
// That lets an engine update one property without touching the others.
// Adding them is trivial and does not change the design — it just completes
// the read/write interface that strategies need.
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

    double distanceTo( const Object& other ) const;
    Vec2   displacementTo( const Object& other ) const;
};

#endif
