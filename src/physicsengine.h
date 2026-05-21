#pragma once

#include <memory>
#include <vector>

#include "object.h"

class PhysicsEngine {
   public:
    virtual ~PhysicsEngine() = default;

    virtual void compute( std::vector<Object>& bodies, float dt ) = 0;
};

class NewtonianEngine : public PhysicsEngine {
    static constexpr double min_dist = 5.0;

   public:
    void compute( std::vector<Object>& bodies, float dt ) override;

   private:
    void updateObject( Object& obj, float dt );
};

class Simulation {
    std::vector<Object>            bodies;
    std::unique_ptr<PhysicsEngine> engine;

    float dt = 0.0f;

   public:
    Simulation() = default;

    const std::vector<Object>& getBodies() const;

    void addBody( const Object& obj );

    void setEngine( std::unique_ptr<PhysicsEngine> engine );

    void  setDt( float dt );
    float getDt() const;

    void runSim();
};
