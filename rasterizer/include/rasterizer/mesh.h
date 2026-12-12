#pragma once
#include "context.h"
#include "utility.h"

typedef struct {
    ras_array vertexBuffer;
    ras_array indexBuffer;
} ras_mesh;

void mesh_init(ras_mesh* out_m);
void mesh_load(ras_mesh* out_m, const char* path);
void mesh_draw(context* ctx, const ras_mesh* mesh);
void mesh_destroy(ras_mesh* out_m);