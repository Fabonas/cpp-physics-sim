#ifndef VEC2_H
#define VEC2_H

// Vec2 is a tiny 2D vector struct. For a type this small returning by value
// is cheap, but we still pass by const reference in function arguments to
// follow C++ best practices (it costs nothing and scales to larger types).
class Vec2 {
    // In-class initialisers: if you call Vec2() (the default constructor)
    // these values are used automatically. This guarantees a vector is never
    // left with garbage memory.
    double x = 0.0;
    double y = 0.0;

   public:
    Vec2() = default;

    Vec2( double x, double y );

    double getX() const;
    double getY() const;

    void set( double x, double y );

    Vec2 operator+( const Vec2& other ) const;
    Vec2 operator-( const Vec2& other ) const;
    Vec2 operator*( double scalar ) const;
    Vec2 operator/( double scalar ) const;
};

inline Vec2 operator*( double scalar, const Vec2& vec );

#endif
