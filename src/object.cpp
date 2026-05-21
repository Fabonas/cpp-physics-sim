#include "object.h"

Object::Object( double mass, const Vec2& position, const Vec2& velocity, const Vec2& acceleration )
    : mass( mass ), position( position ), velocity( velocity ), acceleration( acceleration ) {}

double Object::getMass() const { return mass; }
const Vec2& Object::getPosition() const { return position; }
const Vec2& Object::getVelocity() const { return velocity; }
const Vec2& Object::getAcceleration() const { return acceleration; }

void Object::setMass( double m ) { mass = m; }
void Object::setPosition( const Vec2& pos ) { position = pos; }
void Object::setVelocity( const Vec2& vel ) { velocity = vel; }
void Object::setAcceleration( const Vec2& acc ) { acceleration = acc; }

Vec2 Object::displacementTo( const Object& other ) const { return other.getPosition() - position; }
