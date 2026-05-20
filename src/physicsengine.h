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
    double min_dist = 5;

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

    // Simulation( const Simulation& )            = delete;
    // Simulation& operator=( const Simulation& ) = delete;

    // Simulation( Simulation&& )            = default;
    // Simulation& operator=( Simulation&& ) = default;

    const std::vector<Object>& getBodies() const;

    void addBody( const Object& obj );

    void setEngine( std::unique_ptr<PhysicsEngine> engine );

    void  setDt( float dt );
    float getDt() const;

    void runSim();
};
