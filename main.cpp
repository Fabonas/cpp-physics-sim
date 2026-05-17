#include <raylib.h>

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
    void addBody( const Object& obj ) { bodies.push_back( obj ); }

    void updateSim() {}
};

int main() {
    Object obj1( 10.0, Vec2( 10.0, 10.0 ), Vec2(), Vec2() );
    Object obj2( 20.0, Vec2( 20.0, 50.0 ), Vec2(), Vec2() );

    return 0;
}
