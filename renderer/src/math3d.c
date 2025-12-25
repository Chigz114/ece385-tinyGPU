#include "math3d.h"
#include <math.h>

// Matrix Operations

void mat4_identity(Mat4 *m) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            m->m[i][j] = (i == j) ? 1.0f : 0.0f;
        }
    }
}

void mat4_multiply(Mat4 *result, const Mat4 *a, const Mat4 *b) {
    Mat4 temp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            temp.m[i][j] = 0.0f;
            for (int k = 0; k < 4; k++) {
                temp.m[i][j] += a->m[i][k] * b->m[k][j];
            }
        }
    }
    *result = temp;
}

void mat4_rotation_x(Mat4 *m, float angle) {
    mat4_identity(m);
    float c = cosf(angle);
    float s = sinf(angle);
    m->m[1][1] =  c;
    m->m[1][2] = -s;
    m->m[2][1] =  s;
    m->m[2][2] =  c;
}

void mat4_rotation_y(Mat4 *m, float angle) {
    mat4_identity(m);
    float c = cosf(angle);
    float s = sinf(angle);
    m->m[0][0] =  c;
    m->m[0][2] =  s;
    m->m[2][0] = -s;
    m->m[2][2] =  c;
}

void mat4_rotation_z(Mat4 *m, float angle) {
    mat4_identity(m);
    float c = cosf(angle);
    float s = sinf(angle);
    m->m[0][0] =  c;
    m->m[0][1] = -s;
    m->m[1][0] =  s;
    m->m[1][1] =  c;
}

void mat4_translate(Mat4 *m, float x, float y, float z) {
    mat4_identity(m);
    m->m[0][3] = x;
    m->m[1][3] = y;
    m->m[2][3] = z;
}

void mat4_scale(Mat4 *m, float x, float y, float z) {
    mat4_identity(m);
    m->m[0][0] = x;
    m->m[1][1] = y;
    m->m[2][2] = z;
}

void mat4_perspective(Mat4 *m, float fov, float aspect, float near, float far) {
    mat4_identity(m);
    float f = 1.0f / tanf(fov / 2.0f);
    m->m[0][0] = f / aspect;
    m->m[1][1] = f;
    m->m[2][2] = (far + near) / (near - far);
    m->m[2][3] = (2.0f * far * near) / (near - far);
    m->m[3][2] = 1.0f;
    m->m[3][3] = 0.0f;
}

// Vector Operations

void vec3_transform(Vec3 *result, const Vec3 *v, const Mat4 *m) {
    float x = v->x * m->m[0][0] + v->y * m->m[0][1] + v->z * m->m[0][2] + m->m[0][3];
    float y = v->x * m->m[1][0] + v->y * m->m[1][1] + v->z * m->m[1][2] + m->m[1][3];
    float z = v->x * m->m[2][0] + v->y * m->m[2][1] + v->z * m->m[2][2] + m->m[2][3];
    float w = v->x * m->m[3][0] + v->y * m->m[3][1] + v->z * m->m[3][2] + m->m[3][3];
    
    if (w != 0.0f) {
        result->x = x / w;
        result->y = y / w;
        result->z = z / w;
    } else {
        result->x = x;
        result->y = y;
        result->z = z;
    }
}

float vec3_get_view_z(const Vec3 *v, const Mat4 *m) {
    return v->x * m->m[2][0] + v->y * m->m[2][1] + v->z * m->m[2][2] + m->m[2][3];
}

void vec3_add(Vec3 *result, const Vec3 *a, const Vec3 *b) {
    result->x = a->x + b->x;
    result->y = a->y + b->y;
    result->z = a->z + b->z;
}

void vec3_sub(Vec3 *result, const Vec3 *a, const Vec3 *b) {
    result->x = a->x - b->x;
    result->y = a->y - b->y;
    result->z = a->z - b->z;
}

void vec3_cross(Vec3 *result, const Vec3 *a, const Vec3 *b) {
    result->x = a->y * b->z - a->z * b->y;
    result->y = a->z * b->x - a->x * b->z;
    result->z = a->x * b->y - a->y * b->x;
}

float vec3_dot(const Vec3 *a, const Vec3 *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}
