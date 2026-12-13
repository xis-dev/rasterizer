#include "shaders.h"

#include "rasterizer/renderer.h"
#include "rasterizer/texture.h"
#include "rasterizer/framebuffer.h"
#include "rasterizer/light.h"
#include "rasterizer/material.h"
#include "rasterizer/shader_value.h"
#include "rasterizer/mesh.h"

#include <float.h>
#include <stdint.h>
#include <stdlib.h>

#define WIDTH 1600
#define HEIGHT 900

static vertex vertices[24] = {
    // Front Face
    (vertex){.pos = (vec4){-1.0f, -1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f,  1.0f}, .uv_0 = (vec2){0.0f, 0.0f}},
    (vertex){.pos = (vec4){-1.0f,  1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f,  1.0f}, .uv_0 = (vec2){0.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f,  1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f,  1.0f}, .uv_0 = (vec2){1.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f, -1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f,  1.0f}, .uv_0 = (vec2){1.0f, 0.0f}},

    // Back Face
    (vertex){.pos = (vec4){ 1.0f, -1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f, -1.0f}, .uv_0 = (vec2){0.0f, 0.0f}},
    (vertex){.pos = (vec4){ 1.0f,  1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f, -1.0f}, .uv_0 = (vec2){0.0f, 1.0f}},
    (vertex){.pos = (vec4){-1.0f,  1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f, -1.0f}, .uv_0 = (vec2){1.0f, 1.0f}},
    (vertex){.pos = (vec4){-1.0f, -1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f,  0.0f, -1.0f}, .uv_0 = (vec2){1.0f, 0.0f}},

    // Right Face
    (vertex){.pos = (vec4){ 1.0f, -1.0f,  1.0f, 1.0f}, .normal = (vec3){ 1.0f,  0.0f,  0.0f}, .uv_0 = (vec2){0.0f, 0.0f}},
    (vertex){.pos = (vec4){ 1.0f,  1.0f,  1.0f, 1.0f}, .normal = (vec3){ 1.0f,  0.0f,  0.0f}, .uv_0 = (vec2){0.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f,  1.0f, -1.0f, 1.0f}, .normal = (vec3){ 1.0f,  0.0f,  0.0f}, .uv_0 = (vec2){1.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f, -1.0f, -1.0f, 1.0f}, .normal = (vec3){ 1.0f,  0.0f,  0.0f}, .uv_0 = (vec2){1.0f, 0.0f}},

    // Left Face
    (vertex){.pos = (vec4){-1.0f, -1.0f, -1.0f, 1.0f}, .normal = (vec3){-1.0f,  0.0f,  0.0f}, .uv_0 = (vec2){0.0f, 0.0f}},
    (vertex){.pos = (vec4){-1.0f,  1.0f, -1.0f, 1.0f}, .normal = (vec3){-1.0f,  0.0f, 0.0f}, .uv_0 = (vec2){0.0f, 1.0f}},
    (vertex){.pos = (vec4){-1.0f,  1.0f,  1.0f, 1.0f}, .normal = (vec3){-1.0f,  0.0f, 0.0f}, .uv_0 = (vec2){1.0f, 1.0f}},
    (vertex){.pos = (vec4){-1.0f, -1.0f,  1.0f, 1.0f}, .normal = (vec3){-1.0f,  0.0f, 0.0f}, .uv_0 = (vec2){1.0f, 0.0f}},

    // Top Face
    (vertex){.pos = (vec4){-1.0f,  1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f,  1.0f,  0.0f}, .uv_0 = (vec2){0.0f, 0.0f}},
    (vertex){.pos = (vec4){-1.0f,  1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f,  1.0f,  0.0f}, .uv_0 = (vec2){0.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f,  1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f,  1.0f,  0.0f}, .uv_0 = (vec2){1.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f,  1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f,  1.0f, 0.0f}, .uv_0 = (vec2){1.0f, 0.0f}},

    // Bottom Face
    (vertex){.pos = (vec4){-1.0f, -1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f, -1.0f,  0.0f}, .uv_0 = (vec2){0.0f, 0.0f}},
    (vertex){.pos = (vec4){-1.0f, -1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f, -1.0f,  0.0f}, .uv_0 = (vec2){0.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f, -1.0f,  1.0f, 1.0f}, .normal = (vec3){ 0.0f, -1.0f,  0.0f}, .uv_0 = (vec2){1.0f, 1.0f}},
    (vertex){.pos = (vec4){ 1.0f, -1.0f, -1.0f, 1.0f}, .normal = (vec3){ 0.0f, -1.0f,  0.0f}, .uv_0 = (vec2){1.0f, 0.0f}}
};

static uint32_t indices[36] = {
    // Front Face
    0, 1, 2,   0, 2, 3,
    // Back Face
    4, 5, 6,   4, 6, 7,
    // Right Face
    8, 9,10,   8,10,11,
    // Left Face
    12,13,14,  12,14,15,
    // Top Face
    16,17,18,  16,18,19,
    // Bottom Face
    20,21,22,  20,22,23
};

// Recentre loaded mesh on the origin and scale it so its largest extent is "size"
static void mesh_fit_to_size(ras_mesh* m, float size) {
    vertex* v = (vertex*)m->vertexBuffer.data;
    size_t  n = m->vertexBuffer.count;
    if (v == NULL || n == 0) return;

    float lo[3] = { FLT_MAX,  FLT_MAX,  FLT_MAX};
    float hi[3] = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
    for (size_t i = 0; i < n; ++i) {
        for (int a = 0; a < 3; ++a) {
            if (v[i].pos.e[a] < lo[a]) lo[a] = v[i].pos.e[a];
            if (v[i].pos.e[a] > hi[a]) hi[a] = v[i].pos.e[a];
        }
    }

    float extent = 0.0f;
    for (int a = 0; a < 3; ++a) {
        if (hi[a] - lo[a] > extent) extent = hi[a] - lo[a];
    }
    if (extent <= 0.0f) return;

    const float s = size / extent;
    for (size_t i = 0; i < n; ++i) {
        for (int a = 0; a < 3; ++a) {
            v[i].pos.e[a] = (v[i].pos.e[a] - (lo[a] + hi[a]) * 0.5f) * s;
        }
    }
}

// Per-object transform uniforms: model (slot 1), view*model (slot 4), proj*view*model (slot 5)
static void set_model(context* ctx, mat4 model, mat4 view, mat4 proj) {
    mat4 mv  = mat4_mult_multiple(2, view, model);
    mat4 mvp = mat4_mult_multiple(3, proj, view, model);
    sv_change_value(&ctx->uniform_buffer[UNIFORM_SLOT_1], model);
    sv_change_value(&ctx->uniform_buffer[UNIFORM_SLOT_4], mv);
    sv_change_value(&ctx->uniform_buffer[UNIFORM_SLOT_5], mvp);
}

int main(int argc, char* argv[]) {

    vec3 camera_pos = (vec3){4.0f, 3.0f, 6.0f};
    mat4 view       = mat4_lookat(camera_pos, (vec3){0.0f, 0.0f, 0.0f});
    mat4 projection = mat4_projection(0.1f, 1000.0f, 45.0f, (float)WIDTH/HEIGHT);

    ras_mesh bunny;
    mesh_init(&bunny);
    mesh_load(&bunny, "models/bunny/bunny.obj");
    mesh_fit_to_size(&bunny, 2.0f);

    context ctx;
    context_default_initialize(&ctx);

    // Create shader values for uniform buffer slots (transform slots get overwritten per object)
    mat4 identity = mat4_construct_diagonal(1.0f);
    sv_create(identity, mat4,   &ctx.uniform_buffer[UNIFORM_SLOT_1]);
    sv_create(view, mat4,       &ctx.uniform_buffer[UNIFORM_SLOT_2]);
    sv_create(projection, mat4, &ctx.uniform_buffer[UNIFORM_SLOT_3]);
    sv_create(mat4_mult_multiple(2, view, identity), mat4, &ctx.uniform_buffer[UNIFORM_SLOT_4]);
    sv_create(mat4_mult_multiple(3, projection, view, identity), mat4, &ctx.uniform_buffer[UNIFORM_SLOT_5]);
    sv_create(camera_pos, vec3, &ctx.uniform_buffer[UNIFORM_SLOT_6]);

    context_set_viewport_size(&ctx, WIDTH, HEIGHT);

    texture container_tex;
    texture_load_texture(&container_tex, "container.jpg", true);

    framebuffer basic;
    framebuffer_construct(&basic, WIDTH, HEIGHT);
    ctx.out_buffer = &basic;

    ctx.shader = (shader_program){.vertex_shader = &default_vert_shader, .fragment_shader = &blinn_phong_frag_shader};

    point_light light;
    p_light_default_construct(&light);
    light.position  = (vec3){3.0f, 4.0f, 4.0f};
    light.intensity = 1.5f;
    p_light_atten_from_radius(&light, 25.0f);
    ctx.point_lights[0] = light;

    material mat;
    material_default_initialize(&mat);
    mat.specular  = 1.0f;
    mat.shininess = 16.0f;
    ctx.material  = mat;

    context_clear_colour(&ctx, (vec4){0.0f, 0.0f, 0.0f});
    context_clear_depth(&ctx);

    const vec3 bunny_pos = (vec3){-1.5f, 0.0f,  1.0f};
    const vec3 cube_pos  = (vec3){ 1.5f, 0.0f, -1.0f};

    // Bunny has no texture, just explicit setting
    ctx.textures[TEXTURE_SLOT_1] = NULL;
    set_model(&ctx, mat4_translate(mat4_construct_diagonal(1.0f), bunny_pos), view, projection);
    mesh_draw(&ctx, &bunny);

    // Cube
    ctx.textures[TEXTURE_SLOT_1] = &container_tex;
    set_model(&ctx, mat4_translate(mat4_construct_diagonal(1.0f), cube_pos), view, projection);
    ctx.vertex_buffer = vertices;
    ctx.index_buffer  = indices;
    draw_indexed_triangles(&ctx, 36);

    context_output_image_ppm(&ctx, "image.ppm");

    // Cleanup context and destroy objects
    context_cleanup(&ctx);
    framebuffer_destroy(&basic);
    texture_destroy(&container_tex);
    mesh_destroy(&bunny);

    return 0;
}
