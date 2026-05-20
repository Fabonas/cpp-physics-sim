#pragma once

class Vec2 {
    double x = 0.0;
    double y = 0.0;

   public:
    Vec2() = default;

    Vec2( double x, double y );

    double getX() const;
    double getY() const;

    void        set( double x, double y );
    static Vec2 zero();

    Vec2 operator+( const Vec2& other ) const;
    Vec2 operator-( const Vec2& other ) const;
    Vec2 operator*( double scalar ) const;
    Vec2 operator/( double scalar ) const;
};

inline Vec2 operator*( double scalar, const Vec2& vec ) { return vec * scalar; }
