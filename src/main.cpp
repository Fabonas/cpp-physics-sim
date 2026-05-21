#include <raylib.h>

#include <memory>
#include <random>

#include "object.h"
#include "physicsengine.h"
#include "vec2.h"

int main() {
    const int width  = 1920;
    const int height = 1080;

    Simulation sim;
    sim.setDt( 0.01f );

    sim.setEngine( std::make_unique<NewtonianEngine>() );

    std::random_device              rd;
    std::mt19937                    gen( rd() );
    std::uniform_int_distribution<> dist_x( 0, width - 1 );
    std::uniform_int_distribution<> dist_y( 0, height - 1 );

    for ( int i = 0; i < 100; ++i ) {
        sim.addBody( Object( 35, Vec2( dist_x( gen ), dist_y( gen ) ), Vec2::zero(), Vec2::zero() ) );
    }

    InitWindow( width, height, "Simulation" );
    SetTargetFPS( 60 );

    while ( !WindowShouldClose() ) {
        sim.runSim();

        BeginDrawing();
        ClearBackground( BLACK );

        for ( const auto& body : sim.getBodies() ) {
            DrawCircle( (int)( body.getPosition().getX() ), (int)( body.getPosition().getY() ), 10.0f, WHITE );
        }

        EndDrawing();
    }

    return 0;
}
