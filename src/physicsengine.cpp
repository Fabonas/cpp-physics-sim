#include <cmath>

#include "object.h"
#include "physicsengine.h"

void Simulation::setEngine( std::unique_ptr<PhysicsEngine> engine ) { this->engine = std::move( engine ); }

void Simulation::addBody( const Object& obj ) { bodies.push_back( obj ); }

void  Simulation::setDt( float dt ) { this->dt = dt; }
float Simulation::getDt() const { return dt; }

const std::vector<Object>& Simulation::getBodies() const { return bodies; }

void Simulation::runSim() {
    if ( engine ) {
        engine->compute( bodies, dt );
    }
}

void NewtonianEngine::compute( std::vector<Object>& bodies, float dt ) {
    for ( std::size_t i = 0; i < bodies.size(); ++i ) {
        const Vec2& p1 = bodies[i].getPosition();
        double      m1 = bodies[i].getMass();

        for ( std::size_t j = i + 1; j < bodies.size(); ++j ) {
            const Vec2& p2 = bodies[j].getPosition();
            double      m2 = bodies[j].getMass();

            Vec2   r      = p2 - p1;
            double mag_sq = r.getX() * r.getX() + r.getY() * r.getY();
            double mag    = std::sqrt( mag_sq );

            if ( mag < min_dist ) {
                continue;
            }

            constexpr double gravity_constant = 1000.0;
            double           scale            = gravity_constant / ( mag_sq * mag );

            bodies[i].setAcceleration( bodies[i].getAcceleration() + r * ( m2 * scale ) );

            bodies[j].setAcceleration( bodies[j].getAcceleration() - r * ( m1 * scale ) );
        }
    }

    for ( auto& obj : bodies ) {
        updateObject( obj, dt );
    }
}

void NewtonianEngine::updateObject( Object& obj, float dt ) {
    obj.setVelocity( obj.getVelocity() + obj.getAcceleration() * dt );
    obj.setPosition( obj.getPosition() + obj.getVelocity() * dt );
    obj.setAcceleration( Vec2::zero() );
}
