#include "renderer_3d_shapes.h"
#include <stdbool.h>
#include "renderer_3d_hw.h"
#include "math3d.h"
#include <math.h>
#include <stdlib.h>

// Internal 3D Vector
typedef struct {
    float x, y, z;
} Vec3f;

// Global triangle counter for the current frame
static uint16_t g_tri_idx = 0;
static const uint16_t MAX_TRIANGLES = 256;

#define SCREEN_W 640.0f
#define SCREEN_H 480.0f
#define FOV 1.57f
#define Z_NEAR 10.0f
#define Z_FAR 2000.0f

static void rotate_vertex(float *x, float *y, float *z, Vec3f rot) {
    float tx, ty, tz;
    float sx = sinf(rot.x), cx = cosf(rot.x);
    float sy = sinf(rot.y), cy = cosf(rot.y);
    float sz = sinf(rot.z), cz = cosf(rot.z);

    // Rotate X
    ty = *y * cx - *z * sx;
    tz = *y * sx + *z * cx;
    *y = ty; *z = tz;

    // Rotate Y
    tx = *x * cy + *z * sy;
    tz = -*x * sy + *z * cy;
    *x = tx; *z = tz;

    // Rotate Z
    tx = *x * cz - *y * sz;
    ty = *x * sz + *y * cz;
    *x = tx; *y = ty;
}

// Project 3D to 2D screen space
static int project_vertex(float x, float y, float z, int16_t *sx, int16_t *sy, uint16_t *sz) {
    if (z < Z_NEAR) return 0;
    
    float cam_h = 150.0f;
    float view_y = y - cam_h;
    
    float scale = (SCREEN_W / 2.0f) / tanf(FOV / 2.0f);
    float px = (x / z) * scale + (SCREEN_W / 2.0f);
    float py = (-view_y / z) * scale + (SCREEN_H / 2.0f); 

    if (px < -2000) px = -2000; 
    if (px > 2000) px = 2000;
    if (py < -2000) py = -2000; 
    if (py > 2000) py = 2000;

    // Map Z to 0-65535
    float z_norm = (z - Z_NEAR) / (Z_FAR - Z_NEAR);
    if (z_norm > 1.0f) z_norm = 1.0f;
    if (z_norm < 0.0f) z_norm = 0.0f;
    
    *sx = (int16_t)px;
    *sy = (int16_t)py;
    *sz = (uint16_t)(z_norm * 65535.0f);
    
    return 1;
}

void shape_renderer_begin_frame(void) {
    g_tri_idx = 0;
}

void shape_renderer_end_frame(void) {
    tri_hw_start_frame(g_tri_idx);
}

#define TEX_SIZE 256.0f
#define TEX_TILE   16
#define P2UV_CENTER(px) (((float)(px) + 0.5f) / TEX_SIZE)

typedef struct {
    float u_min;
    float v_min;
    float u_max;
    float v_max;
} RectUV;

static RectUV tex_rect_from_tile(int tile_x, int tile_y) {
    RectUV r;
    int px0 = tile_x * TEX_TILE;
    int py0 = tile_y * TEX_TILE;
    r.u_min = P2UV_CENTER(px0);
    r.u_max = P2UV_CENTER(px0 + TEX_TILE - 1);
    r.v_min = P2UV_CENTER(py0);
    r.v_max = P2UV_CENTER(py0 + TEX_TILE - 1);
    return r;
}

typedef struct {
    uint8_t tile_x;
    uint8_t tile_y;
} TileCoord;

static const TileCoord ground_block_choices[] = {
    // Row 0
    {0,0}, {1,0}, {2,0}, {4,0}, {7,0},
    // Row 1
    {0,1}, {1,1}, {2,1}, {3,1}, {4,1}, {5,1}, {6,1}, {7,1}, {8,1}, {9,1}, {10,1},
    // Row 2
    {0,2}, {1,2}, {2,2}, {4,2}, {5,2},
    // Row 3
    {2,3}, {3,3}, {4,3}, {5,3}, {6,3},
    // Row 6
    {4,6}, {5,6}, {6,6}, {7,6}, {8,6}, {9,6}
};
static const int ground_block_choice_count = sizeof(ground_block_choices)/sizeof(ground_block_choices[0]);

static RectUV pick_ground_tile(int gx, int gz) {
    uint32_t hash = (uint32_t)(gx * 73856093u) ^ (uint32_t)(gz * 19349663u);
    const TileCoord *choice = &ground_block_choices[hash % ground_block_choice_count];
    return tex_rect_from_tile(choice->tile_x, choice->tile_y);
}

static void draw_ground_plane(float time) {
    const float tile_size = 128.0f;
    const int tiles_x = 10;
    const int tiles_z = 5;
    const float ground_y = 20.0f;
    const float base_z = 256.0f;
    const float travel_speed = 120.0f;
    
    float travel = time * travel_speed;
    float row_frac = fmodf(travel, tile_size);
    int row_offset = (int)floorf(travel / tile_size);
    
    float start_x = -0.5f * tiles_x * tile_size;
    
    for (int z = 0; z < tiles_z; z++) {
        float z0 = base_z + z * tile_size + row_frac;
        float z1 = z0 + tile_size;
            int global_z = row_offset + (tiles_z - 1 - z);
        
        for (int x = 0; x < tiles_x; x++) {
            if (g_tri_idx + 2 > MAX_TRIANGLES) return;
            
            float x0 = start_x + x * tile_size;
            float x1 = x0 + tile_size;
            int global_x = x - tiles_x / 2;
            
            RectUV uv = pick_ground_tile(global_x, global_z);
            float u_left = uv.u_min;
            float u_right = uv.u_max;
            float v_top = uv.v_min;
            float v_bottom = uv.v_max;
            
            float wx[4] = { x0, x1, x0, x1 };
            float wz[4] = { z0, z0, z1, z1 };
            int16_t sx[4];
            int16_t sy[4];
            uint16_t sz[4];
            int valid[4];
            
            for (int i = 0; i < 4; i++) {
                valid[i] = project_vertex(wx[i], ground_y, wz[i], &sx[i], &sy[i], &sz[i]);
            }
            if (!valid[0] || !valid[1] || !valid[2] || !valid[3])
                continue;
            
            Triangle_HW tri;
            // First triangle (0,1,2): TL, TR, BL
            tri_hw_create_triangle_textured(&tri,
                sx[0], sy[0], sz[0], u_left, v_top,
                sx[1], sy[1], sz[1], u_right, v_top,
                sx[2], sy[2], sz[2], u_left, v_bottom,
                255, 255, 255
            );
            tri_hw_write_triangle(g_tri_idx++, &tri);
            if (g_tri_idx >= MAX_TRIANGLES) return;
            
            // Second triangle (1,3,2): TR, BR, BL
            tri_hw_create_triangle_textured(&tri,
                sx[1], sy[1], sz[1], u_right, v_top,
                sx[3], sy[3], sz[3], u_right, v_bottom,
                sx[2], sy[2], sz[2], u_left, v_bottom,
                255, 255, 255
            );
            tri_hw_write_triangle(g_tri_idx++, &tri);
            if (g_tri_idx >= MAX_TRIANGLES) return;
        }
    }
}

typedef struct {
    struct { int u, v, w, h; } front;
    struct { int u, v, w, h; } back;
    struct { int u, v, w, h; } left;
    struct { int u, v, w, h; } right;
    struct { int u, v, w, h; } top;
    struct { int u, v, w, h; } bottom;
} BoxUV;

static void draw_box_transformed(float px, float py, float pz, 
                                 float w, float h, float d, 
                                 float rx, 
                                 float off_x, float off_y, float off_z,
                                 BoxUV uv) 
{
    float hw = w/2.0f;
    float hh = h/2.0f;
    float hd = d/2.0f;
    
    float cx = off_x;
    float cy = off_y;
    float cz = off_z;
    
    Vec3f v[8] = {
        {cx-hw, cy+hh, cz+hd}, {cx+hw, cy+hh, cz+hd}, {cx-hw, cy-hh, cz+hd}, {cx+hw, cy-hh, cz+hd}, // Front
        {cx-hw, cy+hh, cz-hd}, {cx+hw, cy+hh, cz-hd}, {cx-hw, cy-hh, cz-hd}, {cx+hw, cy-hh, cz-hd}  // Back
    };
    
    // 1. Local Swing Rotation (Animation) around X
    float sx = sinf(rx);
    float cx_rot = cosf(rx);
    
    for(int i=0; i<8; i++) {
        float y = v[i].y;
        float z = v[i].z;
        v[i].y = y * cx_rot - z * sx;
        v[i].z = y * sx + z * cx_rot;
        
        // 2. Move to Pivot Position

        v[i].x += px;
        v[i].y += py;
        v[i].z += pz;

        // 3. Global Rotation around Y
        // Character is roughly at Z=700.
        float char_center_z = 700.0f;
        float z_rel = v[i].z - char_center_z;
        float x_rel = v[i].x; 
        
        // Rotate 180 degrees to face forward (away from camera)
        float ang = 3.14159f; 
        float s_g = sinf(ang);
        float c_g = cosf(ang);
        
        v[i].x = x_rel * c_g - z_rel * s_g;
        v[i].z = char_center_z + (x_rel * s_g + z_rel * c_g);
    }
    
    static const int idx[36] = {
        0,2,1, 1,2,3, // Front
        5,7,4, 4,7,6, // Back
        4,6,0, 0,6,2, // Left
        1,3,5, 5,3,7, // Right
        4,0,5, 5,0,1, // Top
        2,6,3, 3,6,7  // Bottom
    };
    
    int face_u[6], face_v[6], face_w[6], face_h[6];
    
    face_u[0] = uv.front.u;  face_v[0] = uv.front.v;  face_w[0] = uv.front.w;  face_h[0] = uv.front.h;
    face_u[1] = uv.back.u;   face_v[1] = uv.back.v;   face_w[1] = uv.back.w;   face_h[1] = uv.back.h;
    face_u[2] = uv.left.u;   face_v[2] = uv.left.v;   face_w[2] = uv.left.w;   face_h[2] = uv.left.h;
    face_u[3] = uv.right.u;  face_v[3] = uv.right.v;  face_w[3] = uv.right.w;  face_h[3] = uv.right.h;
    face_u[4] = uv.top.u;    face_v[4] = uv.top.v;    face_w[4] = uv.top.w;    face_h[4] = uv.top.h;
    face_u[5] = uv.bottom.u; face_v[5] = uv.bottom.v; face_w[5] = uv.bottom.w; face_h[5] = uv.bottom.h;

    int16_t sc_x[8], sc_y[8];
    uint16_t sc_z[8];
    int valid[8];
    
    for(int i=0; i<8; i++) {
        valid[i] = project_vertex(v[i].x, v[i].y, v[i].z, &sc_x[i], &sc_y[i], &sc_z[i]);
    }
    
    for(int i=0; i<12; i++) {
        if (g_tri_idx >= MAX_TRIANGLES) return;
        
        int i0 = idx[i*3+0];
        int i1 = idx[i*3+1];
        int i2 = idx[i*3+2];
        
        if (!valid[i0] || !valid[i1] || !valid[i2]) continue;
        
        int face_idx = i / 2;
        int tri_in_face = i % 2;
        
        float u0, v0, u1, v1, u2, v2;
        
        float fu0 = P2UV_CENTER(face_u[face_idx]);
        float fv0 = P2UV_CENTER(face_v[face_idx]);
        float fu1 = P2UV_CENTER(face_u[face_idx] + face_w[face_idx] - 1);
        float fv1 = P2UV_CENTER(face_v[face_idx] + face_h[face_idx] - 1);
        
        if (tri_in_face == 0) {
            u0 = fu0; v0 = fv0;
            u1 = fu0; v1 = fv1;
            u2 = fu1; v2 = fv0;
        } else {
            u0 = fu1; v0 = fv0;
            u1 = fu0; v1 = fv1;
            u2 = fu1; v2 = fv1;
        }
        
        Triangle_HW tri;
        tri_hw_create_triangle_textured(&tri,
            sc_x[i0], sc_y[i0], sc_z[i0], u0, v0,
            sc_x[i1], sc_y[i1], sc_z[i1], u1, v1,
            sc_x[i2], sc_y[i2], sc_z[i2], u2, v2,
            255, 255, 255
        );
        tri_hw_write_triangle(g_tri_idx++, &tri);
    }
}

void demo_minecraft_steve(float time) {
    shape_renderer_begin_frame();
    draw_ground_plane(time);
    
    float walk_speed = 5.0f;
    float swing_angle = sinf(time * walk_speed) * 0.8f;
    
    float bob = fabs(sinf(time * walk_speed)) * 5.0f;
    
    // Scale Factor
    float scale = 10.0f;
    float hw = 8.0f * scale, hh = 8.0f * scale, hd = 8.0f * scale;
    float bw = 8.0f * scale, bh = 12.0f * scale, bd = 4.0f * scale;
    float aw = 4.0f * scale, ah = 12.0f * scale, ad = 4.0f * scale;
    float lw = 4.0f * scale, lh = 12.0f * scale, ld = 4.0f * scale;
    float gap = 2.0f;

    float ground_y = 20.0f + bob; 
    float base_z = 700.0f;
    
    float hip_y = ground_y + lh;
    float leg_dist_x = 2.0f * scale; 

    // 1. Right Leg
    BoxUV leg_uv;
    // Front Face: (u, v, w, h) - Steve offset: (192, 192)
    leg_uv.front.u = 192+4;  leg_uv.front.v = 192+20; leg_uv.front.w = 4;  leg_uv.front.h = 12;
    // Back Face
    leg_uv.back.u  = 192+12; leg_uv.back.v = 192+20;  leg_uv.back.w = 4;   leg_uv.back.h = 12;
    // Left Face (Outer side for Right Leg?)
    leg_uv.left.u  = 192+8;  leg_uv.left.v = 192+20;  leg_uv.left.w = 4;   leg_uv.left.h = 12;
    // Right Face
    leg_uv.right.u = 192+0;  leg_uv.right.v = 192+20; leg_uv.right.w = 4;  leg_uv.right.h = 12;
    // Top Face
    leg_uv.top.u   = 192+4;  leg_uv.top.v = 192+16;   leg_uv.top.w = 4;    leg_uv.top.h = 4;
    // Bottom Face
    leg_uv.bottom.u= 192+8;  leg_uv.bottom.v = 192+16; leg_uv.bottom.w = 4; leg_uv.bottom.h = 4;

    draw_box_transformed(leg_dist_x, hip_y, base_z,
                         lw, lh, ld,
                         swing_angle,
                         0.0f, -lh/2.0f, 0.0f,
                         leg_uv);
                         
    // 2. Left Leg
    BoxUV left_leg_uv;
    left_leg_uv.front.u = 192+20; left_leg_uv.front.v = 192+52; left_leg_uv.front.w = 4; left_leg_uv.front.h = 12;
    left_leg_uv.back.u  = 192+28; left_leg_uv.back.v = 192+52;  left_leg_uv.back.w = 4;  left_leg_uv.back.h = 12;
    left_leg_uv.left.u  = 192+24; left_leg_uv.left.v = 192+52;  left_leg_uv.left.w = 4;  left_leg_uv.left.h = 12;
    left_leg_uv.right.u = 192+16; left_leg_uv.right.v = 192+52; left_leg_uv.right.w = 4; left_leg_uv.right.h = 12;
    left_leg_uv.top.u   = 192+20; left_leg_uv.top.v = 192+48;   left_leg_uv.top.w = 4;   left_leg_uv.top.h = 4;
    left_leg_uv.bottom.u= 192+24; left_leg_uv.bottom.v = 192+48; left_leg_uv.bottom.w = 4; left_leg_uv.bottom.h = 4;

    draw_box_transformed(-leg_dist_x, hip_y, base_z,
                         lw, lh, ld,
                         -swing_angle,
                         0.0f, -lh/2.0f, 0.0f,
                         left_leg_uv);
    
    // 3. Body
    BoxUV body_uv;
    body_uv.front.u = 192+20; body_uv.front.v = 192+20; body_uv.front.w = 8; body_uv.front.h = 12;
    body_uv.back.u  = 192+32; body_uv.back.v = 192+20;  body_uv.back.w = 8;  body_uv.back.h = 12;
    body_uv.left.u  = 192+28; body_uv.left.v = 192+20;  body_uv.left.w = 4;  body_uv.left.h = 12;
    body_uv.right.u = 192+16; body_uv.right.v = 192+20; body_uv.right.w = 4; body_uv.right.h = 12;
    body_uv.top.u   = 192+20; body_uv.top.v = 192+16;   body_uv.top.w = 8;   body_uv.top.h = 4;
    body_uv.bottom.u= 192+28; body_uv.bottom.v = 192+16; body_uv.bottom.w = 8; body_uv.bottom.h = 4;

    float body_cy = hip_y + gap + bh/2.0f;
    draw_box_transformed(0.0f, body_cy, base_z,
                         bw, bh, bd,
                         0.0f, 
                         0.0f, 0.0f, 0.0f, 
                         body_uv);
                         
    // 4. Head
    BoxUV head_uv;
    head_uv.front.u = 192+8;  head_uv.front.v = 192+8;  head_uv.front.w = 8; head_uv.front.h = 8;
    head_uv.back.u  = 192+24; head_uv.back.v = 192+8;   head_uv.back.w = 8;  head_uv.back.h = 8;
    head_uv.left.u  = 192+16; head_uv.left.v = 192+8;   head_uv.left.w = 8;  head_uv.left.h = 8;
    head_uv.right.u = 192+0;  head_uv.right.v = 192+8;  head_uv.right.w = 8; head_uv.right.h = 8;
    head_uv.top.u   = 192+8;  head_uv.top.v = 192+0;    head_uv.top.w = 8;   head_uv.top.h = 8;
    head_uv.bottom.u= 192+16; head_uv.bottom.v = 192+0; head_uv.bottom.w = 8; head_uv.bottom.h = 8;

    float head_cy = (hip_y + gap + bh) + gap + hh/2.0f;
    draw_box_transformed(0.0f, head_cy, base_z,
                         hw, hh, hd,
                         sinf(time*2.0f)*0.1f, 
                         0.0f, 0.0f, 0.0f,
                         head_uv);
                         
    // 5. Right Arm
    BoxUV arm_uv;
    arm_uv.front.u = 192+44; arm_uv.front.v = 192+20; arm_uv.front.w = 4; arm_uv.front.h = 12;
    arm_uv.back.u  = 192+52; arm_uv.back.v = 192+20;  arm_uv.back.w = 4;  arm_uv.back.h = 12;
    arm_uv.left.u  = 192+48; arm_uv.left.v = 192+20;  arm_uv.left.w = 4;  arm_uv.left.h = 12;
    arm_uv.right.u = 192+40; arm_uv.right.v = 192+20; arm_uv.right.w = 4; arm_uv.right.h = 12;
    arm_uv.top.u   = 192+44; arm_uv.top.v = 192+16;   arm_uv.top.w = 4;   arm_uv.top.h = 4;
    arm_uv.bottom.u= 192+48; arm_uv.bottom.v = 192+16; arm_uv.bottom.w = 4; arm_uv.bottom.h = 4;

    float shoulder_y = (hip_y + gap + bh); 
    float arm_dist_x = bw/2.0f + gap + aw/2.0f;
    
    draw_box_transformed(arm_dist_x, shoulder_y, base_z,
                         aw, ah, ad,
                         -swing_angle,
                         0.0f, -ah/2.0f, 0.0f,
                         arm_uv);
                         
    // 6. Left Arm
    BoxUV left_arm_uv;
    left_arm_uv.front.u = 192+36; left_arm_uv.front.v = 192+52; left_arm_uv.front.w = 4; left_arm_uv.front.h = 12;
    left_arm_uv.back.u  = 192+44; left_arm_uv.back.v = 192+52;  left_arm_uv.back.w = 4;  left_arm_uv.back.h = 12;
    left_arm_uv.left.u  = 192+40; left_arm_uv.left.v = 192+52;  left_arm_uv.left.w = 4;  left_arm_uv.left.h = 12;
    left_arm_uv.right.u = 192+32; left_arm_uv.right.v = 192+52; left_arm_uv.right.w = 4; left_arm_uv.right.h = 12;
    left_arm_uv.top.u   = 192+36; left_arm_uv.top.v = 192+48;   left_arm_uv.top.w = 4;   left_arm_uv.top.h = 4;
    left_arm_uv.bottom.u= 192+40; left_arm_uv.bottom.v = 192+48; left_arm_uv.bottom.w = 4; left_arm_uv.bottom.h = 4;

    draw_box_transformed(-arm_dist_x, shoulder_y, base_z,
                         aw, ah, ad,
                         swing_angle,
                         0.0f, -ah/2.0f, 0.0f,
                         left_arm_uv);

    shape_renderer_end_frame();
}

// Rotating Cube Demo

static const Vec3 cube_vertices[8] = {
    {-0.333f, -0.333f, -0.333f},
    { 0.333f, -0.333f, -0.333f},
    { 0.333f,  0.333f, -0.333f},
    {-0.333f,  0.333f, -0.333f},
    {-0.333f, -0.333f,  0.333f},
    { 0.333f, -0.333f,  0.333f},
    { 0.333f,  0.333f,  0.333f},
    {-0.333f,  0.333f,  0.333f}
};

static const uint8_t cube_faces[12][3] = {
    {6, 5, 4},  {7, 6, 4},
    {3, 0, 1},  {2, 3, 1},
    {2, 1, 5},  {6, 2, 5},
    {7, 4, 0},  {3, 7, 0},
    {2, 6, 7},  {3, 2, 7},
    {5, 1, 0},  {4, 5, 0}
};

typedef enum {
    FACE_POS_Z = 0,
    FACE_NEG_Z = 1,
    FACE_POS_X = 2,
    FACE_NEG_X = 3,
    FACE_POS_Y = 4,
    FACE_NEG_Y = 5
} CubeFace;

static const CubeFace cube_face_map[12] = {
    FACE_POS_Z, FACE_POS_Z, // Front
    FACE_NEG_Z, FACE_NEG_Z, // Back
    FACE_POS_X, FACE_POS_X, // Right
    FACE_NEG_X, FACE_NEG_X, // Left
    FACE_POS_Y, FACE_POS_Y, // Top
    FACE_NEG_Y, FACE_NEG_Y  // Bottom
};

static RectUV cube_face_uvs[6];

static void init_tnt_uvs(void) {
    static int initialized = 0;
    if (initialized) return;

    // Terrain layout: 16x16 tiles. TNT columns: 8,9,10.
    cube_face_uvs[FACE_POS_X] = tex_rect_from_tile(8, 0);
    cube_face_uvs[FACE_NEG_X] = tex_rect_from_tile(8, 0);
    cube_face_uvs[FACE_POS_Z] = tex_rect_from_tile(8, 0);
    cube_face_uvs[FACE_NEG_Z] = tex_rect_from_tile(8, 0);
    cube_face_uvs[FACE_POS_Y] = tex_rect_from_tile(9, 0);
    cube_face_uvs[FACE_NEG_Y] = tex_rect_from_tile(10, 0);

    initialized = 1;
}

void demo_rotating_cube(float angle_x, float angle_y, float angle_z, float scale) {
    shape_renderer_begin_frame();
    init_tnt_uvs();
    
    Mat4 rot_x, rot_y, rot_z, scale_mat, translate_mat, model, temp, temp2;
    
    mat4_rotation_x(&rot_x, angle_x);
    mat4_rotation_y(&rot_y, angle_y);
    mat4_rotation_z(&rot_z, angle_z);
    mat4_scale(&scale_mat, scale, scale, scale);
    mat4_translate(&translate_mat, 0.0f, 0.0f, -10.0f);
    
    mat4_multiply(&temp, &rot_z, &scale_mat);
    mat4_multiply(&temp2, &rot_y, &temp);
    mat4_multiply(&temp, &rot_x, &temp2);
    mat4_multiply(&model, &translate_mat, &temp);
    
    Mat4 view;
    mat4_identity(&view);
    
    Mat4 projection;
    float fov = 30.0f * 3.14159265f / 180.0f;
    float aspect = 640.0f / 480.0f;
    float near_z = 1.0f;
    float far_z  = 100.0f;
    mat4_perspective(&projection, fov, aspect, near_z, far_z);
    
    Mat4 view_model, mvp;
    mat4_multiply(&view_model, &view, &model);
    mat4_multiply(&mvp, &projection, &view_model);
    
    Vec3 transformed_verts[8];
    for (int i = 0; i < 8; i++) {
        vec3_transform(&transformed_verts[i], &cube_vertices[i], &mvp);
    }
    
    int16_t proj_x[8], proj_y[8];
    for (int i = 0; i < 8; i++) {
        float fx = 320.0f + transformed_verts[i].x * 320.0f;
        float fy = 240.0f - transformed_verts[i].y * 240.0f;
        proj_x[i] = (int16_t)(fx >= 0.0f ? (fx + 0.5f) : (fx - 0.5f));
        proj_y[i] = (int16_t)(fy >= 0.0f ? (fy + 0.5f) : (fy - 0.5f));
        if (proj_x[i] < 0) proj_x[i] = 0;
        if (proj_x[i] > 639) proj_x[i] = 639;
        if (proj_y[i] < 0) proj_y[i] = 0;
        if (proj_y[i] > 479) proj_y[i] = 479;
    }
    
    Triangle_HW triangles[12];
    uint8_t visible_count = 0;
    
    for (int i = 0; i < 12; i++) {
        if (g_tri_idx >= MAX_TRIANGLES) break;
        
        int v0_idx = cube_faces[i][0];
        int v1_idx = cube_faces[i][1];
        int v2_idx = cube_faces[i][2];
        
        int16_t x0 = proj_x[v0_idx];
        int16_t y0 = proj_y[v0_idx];
        int16_t x1 = proj_x[v1_idx];
        int16_t y1 = proj_y[v1_idx];
        int16_t x2 = proj_x[v2_idx];
        int16_t y2 = proj_y[v2_idx];
        
        float vz0 = vec3_get_view_z(&cube_vertices[v0_idx], &view_model);
        float vz1 = vec3_get_view_z(&cube_vertices[v1_idx], &view_model);
        float vz2 = vec3_get_view_z(&cube_vertices[v2_idx], &view_model);
        
        float d0_f = (-vz0 - near_z) * (65535.0f / (far_z - near_z));
        float d1_f = (-vz1 - near_z) * (65535.0f / (far_z - near_z));
        float d2_f = (-vz2 - near_z) * (65535.0f / (far_z - near_z));
        
        if (d0_f < 0.0f) d0_f = 0.0f;
        if (d0_f > 65535.0f) d0_f = 65535.0f;
        if (d1_f < 0.0f) d1_f = 0.0f;
        if (d1_f > 65535.0f) d1_f = 65535.0f;
        if (d2_f < 0.0f) d2_f = 0.0f;
        if (d2_f > 65535.0f) d2_f = 65535.0f;
        
        uint16_t depth0 = (uint16_t)(d0_f + 0.5f);
        uint16_t depth1 = (uint16_t)(d1_f + 0.5f);
        uint16_t depth2 = (uint16_t)(d2_f + 0.5f);
        
        // UV Mapping hardcoded for the cube faces
        CubeFace face = cube_face_map[i];
        RectUV rect = cube_face_uvs[face];
        float u_left = rect.u_min;
        float u_right = rect.u_max;
        float v_top = rect.v_min;
        float v_bottom = rect.v_max;

        bool flip_u = (face == FACE_POS_Z) || (face == FACE_NEG_Z);
        float u0, v0, u1c, v1c, u2, v2;
        float left_u = flip_u ? u_right : u_left;
        float right_u = flip_u ? u_left : u_right;
        
        if (i % 2 == 0) {
            u0 = right_u; v0 = v_bottom;
            u1c = right_u; v1c = v_top;
            u2 = left_u;  v2 = v_top;
        } else {
            u0 = left_u;  v0 = v_bottom;
            u1c = right_u; v1c = v_bottom;
            u2 = left_u;  v2 = v_top;
        }
        float u1 = u1c;
        float v1 = v1c;
        
        tri_hw_create_triangle_textured(&triangles[visible_count],
                                        x0, y0, depth0, u0, v0,
                                        x1, y1, depth1, u1, v1,
                                        x2, y2, depth2, u2, v2,
                                        255, 255, 255);
        
        visible_count++;
    }
    
    // Sort by depth
    for (int i = 0; i < visible_count - 1; i++) {
        for (int j = 0; j < visible_count - i - 1; j++) {
            if (triangles[j].depth < triangles[j+1].depth) {
                Triangle_HW temp = triangles[j];
                triangles[j] = triangles[j+1];
                triangles[j+1] = temp;
            }
        }
    }
    
    for (uint8_t i = 0; i < visible_count; i++) {
        tri_hw_write_triangle(g_tri_idx++, &triangles[i]);
    }
    
    shape_renderer_end_frame();
}
