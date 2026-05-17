#pragma once

#include <vector>

#include "object.h"
class PhysicsEngine {
   public:
    virtual ~PhysicsEngine()                                = default;
    virtual void compute( std::vector<Object>&, double dt ) = 0;
};

class NewtonianEngine : public PhysicsEngine {
   public:
    void compute( std::vector<Object>&, double dt );
};
