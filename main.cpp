#include <raylib.h>

#include <cmath>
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
    std::vector<Object> bodies;

   public:
    void addBody( const Object& obj ) { bodies.push_back( obj ); };

    void updateSim() {
        for ( unsigned long i = 0; i < bodies.size(); i++ ) {
            auto p1 = bodies[i].getPosition();
            for ( unsigned long j = 0; j < bodies.size(); j++ ) {
                if ( j != i ) {
                    auto p2 = bodies[j].getPosition();
                    auto m2 = bodies[i].getMass();

                    auto r      = p2 - p1;
                    auto mag_sq = r.getX() * r.getX() + r.getY() * r.getY();
                    auto mag    = std::sqrt( mag_sq );
                    auto a1     = ( m2 / ( mag_sq * mag ) ) * r;

                    bodies[i].set
                }
            }
        }
    }
};

int main() {
    Object obj1( 10.0, Vec2( 10.0, 10.0 ), Vec2(), Vec2() );
    Object obj2( 20.0, Vec2( 20.0, 50.0 ), Vec2(), Vec2() );

    return 0;
}
