#ifndef VEC2
#define VEC2

#include <math.h>

typedef struct{
	float x, y;
} vec2_t;

vec2_t new_vec(float x, float y);
vec2_t add_vec(vec2_t a, vec2_t b);
vec2_t sub_vec(vec2_t a, vec2_t b);
vec2_t mul_vec(vec2_t a, float c);
vec2_t div_vec(vec2_t a, float c);
float dot(vec2_t a, vec2_t b);
float cross(vec2_t a, vec2_t b);
float length(vec2_t a);
void norm(vec2_t* a);
vec2_t rot_vec(vec2_t v0, vec2_t origin, float angle);

#ifdef VEC2_IMPLEMENTATION
vec2_t new_vec(float x, float y)
{
	vec2_t v0 = { x, y };
	return v0;
}

vec2_t add_vec(vec2_t a, vec2_t b)
{
	vec2_t v0 = { a.x + b.x, a.y + b.y };
	return v0;
}

vec2_t sub_vec(vec2_t a, vec2_t b)
{
	vec2_t v0 = { a.x - b.x, a.y - b.y };
	return v0;
}

vec2_t mul_vec(vec2_t a, float c)
{
	vec2_t v0 = { c*a.x, c*a.y };	
	return v0;
}

vec2_t div_vec(vec2_t a, float c)
{
	vec2_t v0 = { a.x/c, a.y/c };	
	return v0;
}

float dot(vec2_t a, vec2_t b)
{
	return a.x * b.x + a.y * b.y;
}

float cross(vec2_t a, vec2_t b)
{
	return a.x * b.y - a.y * b.x;
}

float length(vec2_t a)
{
	return sqrt(a.x * a.x + a.y * a.y);
}

void norm(vec2_t* a)
{
	float len = sqrt(a->x*a->x + a->y*a->y);
	a->x /= len;
	a->y /= len;
}

vec2_t rot_vec(vec2_t v0, vec2_t origin, float angle)
{
	vec2_t rot = sub_vec(v0, origin);
	float x = rot.x*cos(angle) - rot.y*sin(angle);
	float y = rot.x*sin(angle) + rot.y*cos(angle);
#ifdef ROUND_PIXELS
	rot.x = round(x + origin.x); rot.y = round(y + origin.y);
#else
	rot.x = x + origin.x; rot.y = y + origin.y;
#endif
	return rot;
}
#endif //VEC2_IMPLEMENTATION

#endif //VEC2
