#ifndef VEC3_H
#define VEC3_H

#include <iostream>

#include <cmath>

class vec3{
    public:
        double e[3];

        // take references so we can access vec3.x, vec3.y, vec3.z
        double &x = e[0];
        double &y = e[1];
        double &z = e[2];

        //-------------------------- constructors --------------------------
        // constructors via initializer list
        vec3() : e{0,0,0}{}
        vec3(double x, double y, double z) : e{x,y,z} {}
        // copy constructor for .x, .y, .z
        vec3(const vec3 &other) : e{other.e[0], other.e[1], other.e[2]} {}


        // ------------------------- fundamental operators -------------------------
        // assignment operator for .x, .y, .z
        vec3& operator=(const vec3 &other){
            this->e[0] = other.e[0];
            this->e[1] = other.e[1];
            this->e[2] = other.e[2];

            return *this;
        }

        vec3 operator-() const{
            return vec3(-x,-y,-z);
        }
        
        double operator[](int i) const {
            return e[i];
        }

        double& operator[](int i) {
            return e[i];
        }

        vec3& operator+=(const vec3 &other){
            x += other.x;
            y += other.y; 
            z += other.z;
            return *this;
        }

        vec3& operator-=(const vec3 &other){
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }

        vec3& operator *=(const double t){
            x *= t;
            y *= t;
            z *= t;
            return *this;
        }

        vec3& operator /=(const double t){
            return *this *= 1/t;
        }

        double length() const{
            return std::sqrt(x*x + y*y + z*z);
        }
        
        double length_squared() const{
            return x*x + y*y + z*z;
        }
};

using point3 = vec3;

inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.x << ' ' << v.y << ' ' << v.z;
}

inline vec3 operator+(const vec3& u, const vec3& v) {
    return vec3(u.x + v.x, u.y + v.y, u.z + v.z);
}

inline vec3 operator-(const vec3& u, const vec3& v) {
    return vec3(u.x - v.x, u.y - v.y, u.z - v.z);
}

inline vec3 operator*(const vec3& u, const vec3& v) {
    return vec3(u.x * v.x, u.y * v.y, u.z * v.z);
}

inline vec3 operator*(double t, const vec3& v) {
    return vec3(t*v.x, t*v.y, t*v.z);
}

inline vec3 operator*(const vec3& v, double t) {
    return t * v;
}

inline vec3 operator/(const vec3& v, double t) {
    return (1/t) * v;
}

inline double dot(const vec3& u, const vec3& v) {
    return u.x * v.x
         + u.y * v.y
         + u.z * v.z;
}

inline vec3 cross(const vec3& u, const vec3& v) {
    return vec3(u.y * v.z - u.z * v.y,
                u.z * v.x - u.x * v.z,
                u.x * v.y - u.y * v.x);
}

inline vec3 unit_vector(const vec3& v) {
    return v / v.length();
}

#endif