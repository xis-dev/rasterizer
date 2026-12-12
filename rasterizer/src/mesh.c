#include "mesh.h"


#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "polygon.h"
#include "renderer.h"
#include "vertex.h"
#include "fast_obj/fast_obj.h"

inline static void process_vert(vertex* vert, fastObjMesh* f_mesh, size_t f_vert) {
   vertex_init(vert);

    fastObjIndex idx = f_mesh->indices[f_vert];
    // Somehow null pos? could instead keep track of these indices then remove after but for now just add null
    if (idx.p == 0) return;

    memcpy(vert->pos.e, &f_mesh->positions[3 * idx.p], 3 * sizeof(float));
    // Normals
    if (idx.n != 0) {
        memcpy(&vert->normal, &f_mesh->normals[3 * idx.n], 3 * sizeof(float));
    }
    // UV coords
    if (idx.t != 0) {
        memcpy(&vert->uv_0, &f_mesh->texcoords[2 * idx.t], 2 * sizeof(float));
    }
}

void mesh_init(ras_mesh *out_m) {
    out_m->vertexBuffer.data = NULL;
    out_m->vertexBuffer.count = 0;

    out_m->indexBuffer.data = NULL;
    out_m->indexBuffer.count = 0;
}

void mesh_load(ras_mesh *out_m, const char *path) {
    fastObjMesh* mesh = fast_obj_read(path);
    if (mesh == NULL) {
        printf("RASTERIZER::MESH: Failed to load mesh from:'%s'", path);
        return;
    }

    // Want mesh to only be in an "init" state to mitigate leaks
    if (out_m->vertexBuffer.data != NULL ||
        out_m->indexBuffer.data  != NULL) return;

    size_t tri_count = 0;
    for (uint32_t f = 0; f < mesh->face_count; ++f) {
        const uint32_t n = mesh->face_vertices[f];
        if (n >= 3) tri_count += n - 2;
    }
    ras_array_create(&out_m->vertexBuffer, sizeof(vertex) * 3 * tri_count, tri_count * 3, NULL);

    vertex* vert_array = (vertex*)out_m->vertexBuffer.data;
    size_t vert = 0;
    size_t offset = 0;
    for (size_t f = 0; f < mesh->face_count; ++f) {
        const uint32_t n = mesh->face_vertices[f];
        // Triangulate vertices
        for (uint32_t k = 1; k + 1 < n; ++k) {
            // obj typically stores verts ccw so order is swapped
            process_vert(&vert_array[vert++], mesh, offset);
            process_vert(&vert_array[vert++], mesh, offset + k + 1);
            process_vert(&vert_array[vert++], mesh, offset + k);
        }
        offset += n;
    }
    assert(vert == tri_count * 3);
    out_m->vertexBuffer.count = vert;

    fast_obj_destroy(mesh);
}

void mesh_draw(context* ctx, const ras_mesh *mesh) {
    ctx->vertex_buffer = (vertex*)mesh->vertexBuffer.data;
    draw_listed_triangles(ctx, mesh->vertexBuffer.count);
}

void mesh_destroy(ras_mesh *out_m) {
    free(out_m->vertexBuffer.data);
    out_m->vertexBuffer.count = 0;
    free(out_m->indexBuffer.data);
    out_m->indexBuffer.count = 0;
}
