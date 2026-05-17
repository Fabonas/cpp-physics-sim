#include "vec2.h"

Vec2::Vec2( double x, double y ) : x( x ), y( y ) {}

double Vec2::getX() const { return x; }
double Vec2::getY() const { return y; }

void Vec2::set( double x, double y ) {
    this->x = x;
    this->y = y;
}

Vec2 Vec2::operator+( const Vec2& other ) const { return Vec2( x + other.x, y + other.y ); }

Vec2 Vec2::operator-( const Vec2& other ) const { return Vec2( x - other.x, y - other.y ); }

Vec2 Vec2::operator/( double scalar ) const { return Vec2( x / scalar, y / scalar ); }

inline Vec2 operator*( double scalar, const Vec2& vec ) { return vec * scalar; };

inline Vec2 Vec2::operator*( double scalar ) const { return Vec2( x * scalar, y * scalar ); }
