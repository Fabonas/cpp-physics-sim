#include <cmath>

#include "object.h"

Object::Object( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration )
    : mass( mass ), position( position ), velocity( velocity ), acceleration( acceleration ) {}

void Object::setValues( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration ) {
    this->mass         = mass;
    this->position     = position;
    this->velocity     = velocity;
    this->acceleration = acceleration;
}

double Object::getMass() const { return mass; }
const Vec2& Object::getPosition() const { return position; }
const Vec2& Object::getVelocity() const { return velocity; }
const Vec2& Object::getAcceleration() const { return acceleration; }

void Object::setMass( double mass ) { this->mass = mass; }
void Object::setPosition( const Vec2& pos ) { this->position = pos; }
void Object::setVelocity( const Vec2& vel ) { this->velocity = vel; }
void Object::setAcceleration( const Vec2& acc ) { this->acceleration = acc; }

double Object::distanceTo( const Object& other ) const {
    Vec2 d = displacementTo( other );

    return std::hypot( d.getX(), d.getY() );
}

Vec2 Object::displacementTo( const Object& other ) const { return other.getPosition() - this->position; }
