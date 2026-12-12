#ifndef VERTEX_H
#define VERTEX_H

#include "math/rasmath.h"
// Base vertex with its attributes
typedef struct {
    vec4 pos;
    vec3 colour;
    vec3 normal;
    vec2 uv_0;
    vec2 uv_1;

    struct {
        vec3 world_pos;
    } varyings;
} vertex;

static void vertex_init(vertex* vert) {
    vert->pos = (vec4){0.0f, 0.0f, 0.0f, 1.0f};
    vert->colour = (vec3){1.0f, 1.0f, 1.0f};
    vert->normal = (vec3){0.0f, 0.0f, 1.0f};
    vert->uv_0 = (vec2){0.0f, 0.0f};
    vert->uv_1 = (vec2){0.0f, 0.0f};
}

#endif