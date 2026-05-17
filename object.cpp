#include <cmath>
#include <memory>

#include "object.h"

// Member initializer list syntax: mass(mass) means "initialise the member
// variable 'mass' with the parameter 'mass'". This is faster than assigning
// inside the {} body and is required for some types (references, const
// members, types without default constructors).
Object::Object() : mass( 10.0 ), position(), velocity(), acceleration() {}

Object::Object( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration )
    : mass( mass ), position( position ), velocity( velocity ), acceleration( acceleration ) {}

void Object::setValues( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration ) {
    this->mass         = mass;
    this->position     = position;
    this->velocity     = velocity;
    this->acceleration = acceleration;
}

double Object::getMass() const { return mass; }
Vec2   Object::getPosition() const { return position; }
Vec2   Object::getVelocity() const { return velocity; }
Vec2   Object::getAcceleration() const { return acceleration; }

void Object::setMass( double mass ) { this->mass = mass; }
void Object::setPosition( Vec2 pos ) { this->position = pos; }
void Object::setVelocity( Vec2 vel ) { this->velocity = vel; }
void Object::setAcceleration( Vec2 acc ) { this->acceleration = acc; }

double Object::distanceTo( const Object& other ) const {
    Vec2 d = displacementTo( other );

    return std::hypot( d.getX(), d.getY() );
}

Vec2 Object::displacementTo( const Object& other ) const { return other.getPosition() - this->position; }
