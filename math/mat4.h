#ifndef MATRIX
#define MATRIX
#include <stdint.h>
typedef float mat4_t[4][4];
typedef struct {
	float x;
	float y;
	float z;
	float w;
} vec4_t;
void add_mat(const mat4_t a, mat4_t b);
void sub_mat(mat4_t a, const mat4_t b);
void scale_mat(mat4_t a, float c);

void mul_mat(const mat4_t a, mat4_t b);
vec4_t mul_mat_vec(const mat4_t m, vec4_t v);
void copy_mat(const mat4_t a, mat4_t b);

#ifdef MATRIX_IMPLEMENTATION
void add_mat(const mat4_t a, mat4_t b){
	for (uint8_t i = 0; i < 4; i++)
	for (uint8_t j = 0; j < 4; j++){
		b[i][j] += a[i][j];
	}
}
void sub_mat(mat4_t a, const mat4_t b){
	for (uint8_t i = 0; i < 4; i++)
	for (uint8_t j = 0; j < 4; j++){
		a[i][j] -= b[i][j];
	}
}
void scale_mat(mat4_t a, float c){
	for (uint8_t i = 0; i < 4; i++)
	for (uint8_t j = 0; j < 4; j++){
		a[i][j] *= c;
	}
}
void mul_mat(const mat4_t a, mat4_t b){
	mat4_t temp;
	for (uint8_t i = 0; i < 4; i++)
	for (uint8_t j = 0; j < 4; j++){
		temp[i][j] = a[i][0]*b[0][j]
					+a[i][1]*b[1][j]
					+a[i][2]*b[2][j]
					+a[i][3]*b[3][j];
	}
	for (uint8_t i = 0; i < 4; i++)
	for (uint8_t j = 0; j < 4; j++){
		b[i][j] = temp[i][j];
	}
}
vec4_t mul_mat_vec(const mat4_t m, vec4_t v){
	vec4_t temp;
	temp.x = m[0][0]*v.x
			+m[0][1]*v.y
			+m[0][2]*v.z
			+m[0][3]*v.w;
	temp.y = m[1][0]*v.x
			+m[1][1]*v.y
			+m[1][2]*v.z
			+m[1][3]*v.w;
	temp.z = m[2][0]*v.x 
			+m[2][1]*v.y
			+m[2][2]*v.z
			+m[2][3]*v.w;
	temp.w = m[3][0]*v.x 
			+m[3][1]*v.y
			+m[3][2]*v.z
			+m[3][3]*v.w;
	return temp;
}

void copy_mat(const mat4_t a, mat4_t b){
	for (int i = 0; i < 4; i++)
	for (int j = 0; j < 4; j++){
		b[i][j] = a[i][j];
	}
}
#endif //MATRIX_IMPLEMENTATION
#endif //MATRIX
