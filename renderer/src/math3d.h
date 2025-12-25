#ifndef MATH3D_H
#define MATH3D_H

// 3D Math Library - Shared by all renderers

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[4][4];
} Mat4;

// Matrix operations
void mat4_identity(Mat4 *m);
void mat4_multiply(Mat4 *result, const Mat4 *a, const Mat4 *b);
void mat4_rotation_x(Mat4 *m, float angle);
void mat4_rotation_y(Mat4 *m, float angle);
void mat4_rotation_z(Mat4 *m, float angle);
void mat4_translate(Mat4 *m, float x, float y, float z);
void mat4_scale(Mat4 *m, float x, float y, float z);
void mat4_perspective(Mat4 *m, float fov, float aspect, float near, float far);

// Vector operations
void vec3_transform(Vec3 *result, const Vec3 *v, const Mat4 *m);
float vec3_get_view_z(const Vec3 *v, const Mat4 *m);
void vec3_add(Vec3 *result, const Vec3 *a, const Vec3 *b);
void vec3_sub(Vec3 *result, const Vec3 *a, const Vec3 *b);
void vec3_cross(Vec3 *result, const Vec3 *a, const Vec3 *b);
float vec3_dot(const Vec3 *a, const Vec3 *b);

#endif // MATH3D_H
