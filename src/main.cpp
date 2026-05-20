#include <raylib.h>

#include <iostream>
#include <memory>
#include <random>

#include "object.h"
#include "physicsengine.h"
#include "vec2.h"

int main() {
    int width  = 1920;
    int height = 1080;

    Simulation sim;
    sim.setDt( 0.01f );

    sim.setEngine( std::make_unique<NewtonianEngine>() );

    std::random_device              rd;
    std::mt19937                    gen( rd() );
    std::uniform_int_distribution<> dist_x( 0, width - 1 );
    std::uniform_int_distribution<> dist_y( 0, height - 1 );

    for ( int i = 0; i < 100; ++i ) {
        double rand_x = dist_x( gen );
        double rand_y = dist_y( gen );

        std::cout << rand_x << '\n';
        std::cout << rand_y << '\n';

        sim.addBody( Object( 35, Vec2( rand_x, rand_y ), Vec2::zero(), Vec2::zero() ) );
    }

    InitWindow( width, height, "Simulation" );
    SetTargetFPS( 60 );

    while ( !WindowShouldClose() ) {
        sim.runSim();

        BeginDrawing();
        ClearBackground( BLACK );

        for ( const auto& body : sim.getBodies() ) {
            DrawCircle( int( body.getPosition().getX() ), static_cast<int>( body.getPosition().getY() ), 10.0f, WHITE );
        }

        EndDrawing();
    }

    return 0;
}
