#include <raylib.h>

#include <cmath>
#include <iostream>
#include <vector>

#include "object.h"
#include "vec2.h"

class PhysicsEngine {
   public:
    virtual ~PhysicsEngine()                                = default;
    virtual void compute( std::vector<Object>&, double dt ) = 0;
};

class NewtonianEngine : public PhysicsEngine {
   public:
    void compute( std::vector<Object>&, double dt );
};

class Simulation {
    std::vector<Object*> bodies;
    float                dt;

   public:
    void addBody( Object* obj ) { bodies.push_back( obj ); };
    void setDt( float dt ) { this->dt = dt; }

    void updateSim() {
        for ( unsigned long i = 0; i < bodies.size(); i++ ) {
            auto p1 = bodies[i]->getPosition();
            for ( unsigned long j = 0; j < bodies.size(); j++ ) {
                if ( j != i ) {
                    Vec2   p2 = bodies[j]->getPosition();
                    double m2 = bodies[j]->getMass();

                    Vec2   r      = p2 - p1;
                    double mag_sq = r.getX() * r.getX() + r.getY() * r.getY();
                    double mag    = std::sqrt( mag_sq );
                    Vec2   a1     = r * ( m2 / ( mag_sq * mag ) );

                    bodies[i]->setAcceleration( bodies[i]->getAcceleration() + a1 );
                }
            }
        }

        for ( Object* obj : bodies ) {
            updateObject( obj, dt );
        }
    }

   private:
    void updateObject( Object* obj, float dt ) {
        Vec2 d_pos = obj->getVelocity() * dt;
        Vec2 d_vel = obj->getAcceleration() * dt;

        obj->setVelocity( obj->getVelocity() + d_vel );
        obj->setPosition( obj->getPosition() + d_pos );

        obj->setAcceleration( Vec2( 0, 0 ) );
    }
};

int main() {
    Object obj1( 10.0, Vec2( 10.0, 10.0 ), Vec2(), Vec2() );
    Object obj2( 20.0, Vec2( 20.0, 50.0 ), Vec2(), Vec2() );

    Simulation sim;
    sim.addBody( &obj1 );
    sim.addBody( &obj2 );
    sim.setDt( 0.001 );

    while ( true ) {
        sim.updateSim();
        std::cout << obj1.getPosition().getX() << ' ' << obj1.getPosition().getY() << '\n';
        std::cout << obj2.getPosition().getX() << ' ' << obj2.getPosition().getY() << '\n';
        std::cin.ignore();
    }

    return 0;
}
