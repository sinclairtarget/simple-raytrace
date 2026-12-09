#ifndef __VEC3_H__
#define __VEC3_H__

struct vec3 {
    float x;
    float y;
    float z;
};

// Unary negation.
struct vec3 vec3_neg(struct vec3 v);

// Vector normalization.
struct vec3 vec3_norm(struct vec3 v);

// Vector addition.
struct vec3 vec3_add(struct vec3 a, struct vec3 b);

// Vector subtraction.
struct vec3 vec3_sub(struct vec3 a, struct vec3 b);

// Scalar multiplication.
struct vec3 vec3_scale(struct vec3 v, float scalar);

// Dot product.
float vec3_dot(struct vec3 a, struct vec3 b);

// Cross product.
struct vec3 vec3_cross(struct vec3 a, struct vec3 b);

// Returns a string representation of the vector for debugging.
//
// Caller is responsible for freeing the returned string.
char* vec3_to_string(struct vec3 v);

#endif
