#include "triangle.h"

struct vec3 triangle_normal(struct triangle triangle) {
    struct vec3 ab = vec3_sub(triangle.b, triangle.a);
    struct vec3 ac = vec3_sub(triangle.c, triangle.a);
    return vec3_norm(vec3_cross(ab, ac));
}

struct ray_result triangle_intersect(const void* surface, struct ray ray) {
    const struct triangle* tri = (const struct triangle*) surface;

    struct ray_result result = { .did_hit = false };

    // Solve linear system using cramer's rule to find intersection between
    // ray and triangle defined in barycentric form.
    float a = tri->a.x - tri->b.x;
    float b = tri->a.y - tri->b.y;
    float c = tri->a.z - tri->b.z;
    float d = tri->a.x - tri->c.x;
    float e = tri->a.y - tri->c.y;
    float f = tri->a.z - tri->c.z;
    float g = ray.direction.x;
    float h = ray.direction.y;
    float i = ray.direction.z;

    float j = tri->a.x - ray.origin.x;
    float k = tri->a.y - ray.origin.y;
    float l = tri->a.z - ray.origin.z;

    float eihf = e * i - h * f;
    float gfdi = g * f - d * i;
    float dheg = d * h - e * g;

    float M = a * eihf + b * gfdi + c * dheg;

    float akjb = a * k - j * b;
    float jcal = j * c - a * l;
    float blkc = b * l - k * c;

    float t = -(f * akjb + e * jcal + d * blkc) / M;
    if (t < 0)
        return result;

    float gamma = (i * akjb + h * jcal + g * blkc) / M;
    if (gamma < 0 || gamma > 1)
        return result;

    float beta = (j * eihf + k * gfdi + l * dheg) / M;
    if (beta < 0 || beta > 1 - gamma)
        return result;

    result.did_hit = true;

    // prepare ray hit result
    struct vec3 point = ray_evaluate_point(ray, t);
    struct vec3 normal = triangle_normal(*tri);

    result.hit.surface_color = tri->color;
    result.hit.surface_specular_color = tri->specular_color;
    result.hit.surface_phong_exponent = tri->phong_exponent;
    result.hit.reflective_color = tri->reflective_color;
    result.hit.point = point;
    result.hit.normal = normal;
    result.hit.t = t;

    return result;
}
