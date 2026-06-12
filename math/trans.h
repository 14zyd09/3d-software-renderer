#ifndef TRANS 
#define TRANS

#include <math.h>

// rotate about x, y, z: (rot functions go to R )
// scale in any direction: (scale functions go to S )
// transform in any direction: (trans functions go to T )

void set_rot_x(float angle, mat4_t m);
void set_rot_y(float angle, mat4_t m);
void set_rot_z(float angle, mat4_t m);
void set_scale_xyz(float x, float y, float z, mat4_t m);
void inc_t_x(float n, mat4_t m); 
void inc_t_y(float n, mat4_t m);
void inc_t_z(float n, mat4_t m);


#ifdef TRANS_IMPLEMENTATION
// TODO:
// rotate about x, y, z: (rot functions go to R )
// scale in any direction: (scale functions go to S )
// transform in any direction: (trans functions go to T )

void set_rot_x(float angle, mat4_t m)
{
	m[1][1] = cos(angle); m[1][2] = -sin(angle); 
	m[2][1] = sin(angle); m[2][2] = cos(angle);
}
void set_rot_y(float angle, mat4_t m)
{
	angle = roundf(angle*1000000)/1000000;
	m[0][0] = cos(angle); m[0][2] = sin(angle); 
	m[2][0] = -sin(angle);m[2][2] = cos(angle);
}
void set_rot_z(float angle, mat4_t m)
{
	m[0][0] = cos(angle); m[0][1] = -sin(angle); 
	m[1][0] = sin(angle); m[1][1] = cos(angle);
}

// not skew
void set_scale_xyz(float x, float y, float z, mat4_t m){
	m[0][0] = x; m[1][1] = y; m[2][2] = z;
}

void inc_t_x(float n, mat4_t m){ m[0][3] += n; }
void inc_t_y(float n, mat4_t m){ m[1][3] += n; }
void inc_t_z(float n, mat4_t m){ m[2][3] += n; }
#endif //TRANS_IMPLEMENTATION

#endif //TRANS
