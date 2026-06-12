#ifndef OBJ_PARSER 
#define OBJ_PARSER

#include <stdlib.h>
#include <string.h> // memcpy
#include <stdio.h> // fopen fgets sscanf
#include <assert.h>
#include "sv.h"

typedef struct {
	uint8_t r;
	uint8_t g;
	uint8_t b;
	uint8_t a;
} color_t;

typedef struct {
	size_t id0, id1, id2;
} tris_t;
typedef struct {
	size_t id0, id1, id2;
} uv_idx_t;

typedef struct {
	mat4_t T, R, S;

	vec4_t *vertices;
	tris_t *tris;

	vec2_t *uv;
	uv_idx_t *uv_idx;

	uint32_t *depth;
	vec2_t *ss_vertices; 

	color_t *texture; //unused as of now

	int num_vertices;
	int num_tris;
	int num_uvs;
	int num_uv_idxs;
} Mesh;

typedef struct{
 	mat4_t T, R, S;
	const char *obj_name;
	const char *texture_name;
} asset_disc_t;

void initialize_resources(void);
void parse_obj(asset_disc_t disc, Mesh* mesh);

#define ASSET_COUNT 2
Mesh assets[ASSET_COUNT] = {0};
const asset_disc_t asset_paths[] = {
	{
		.obj_name = "models/teapot.obj", 
		.texture_name = NULL,
		.T = {{1,0,0,0},
    	      {0,1,0,1},
    	      {0,0,1,4.5},
    	      {0,0,0,1}},
		.R = {{1,0,0,0},
    	      {0,1,0,0},
    	      {0,0,1,0},
    	      {0,0,0,1}},
		.S = {{-0.7,0,0,0},
    	      {0,-0.7,0,0},
    	      {0,0,-0.7,0},
    	      {0,0,0,1}},
	},
	{
		.obj_name = "models/triangle.obj", 
		.texture_name = NULL,
		.T = {{1,0,0,0},
    	      {0,1,0,0.2},
    	      {0,0,1,4.5},
    	      {0,0,0,1}},
		.R = {{1,0,0,0},
    	      {0,1,0,0},
    	      {0,0,1,0},
    	      {0,0,0,1}},
		.S = {{1,0,0,0},
    	      {0,1,0,0},
    	      {0,0,1,0},
    	      {0,0,0,1}},
	},
};

#ifdef OBJ_PARSER_IMPLEMENTATION
typedef struct {
	int count;
	int capacity;
} Header;

#define arr_len(array) GET_HDR(array)->count
// tiny dynamic array macro library
#define DEFAULT_SIZE 2
#define GET_HDR(arr) ((Header*)(arr) - 1)
#define FREE_ARR(arr) free(((Header*)(arr) - 1))

#define append(arr, ...) void_append((void**)&(arr), &(__VA_ARGS__), sizeof(__VA_ARGS__));
void void_append(void** arr, void* num, size_t type_size) { // assume both are same size
	if (*arr == NULL) {
		Header* header = malloc(DEFAULT_SIZE * type_size + sizeof(Header));
		header->capacity = DEFAULT_SIZE;
		header->count = 0;
		*arr = (void*)(header+1);
	}
	Header* header = GET_HDR(*arr);
	if (header->count >= header->capacity){
		header->capacity *= 1.5;
		header = realloc(header, header->capacity * type_size + sizeof(Header));
		*arr = (void*)(header+1);
	}
	*arr = (void*)(header+1);
	size_t index = header->count;
	memcpy(*arr+index*type_size, num, type_size);
	header->count+=1;
}

#define arr_len(array) GET_HDR(array)->count

// maybe statically expand arr size by asset size at compile time later
//
// V: Vertex (x, y, z, [w])
// VT: UV coordinate (u, [v, w]) 0 to 1
// VN: Vertex normals. Don't care
// Polygonal face element (see below)
// f 1 2 3              vertex_index
// f 3/1 4/2 5/3        vertex_index/texture_index
// f 6/4/1 3/5/3 7/6/5  vertex_index/texture_index/normal_index
// f 7//1 8//2 9//3     vertex_index/texture_index/normal_index
typedef enum {V_T, VT_T, VN_T, F_T, UNKNOWN_T} field_type;
typedef enum {FV, FVT, FVTN, FVN, F_UNKNOWN} FC_T;

field_type parse_word(SV word)
{
	if (strncmp(word.data, "v", 1) == 0) return V_T;
	if (strncmp(word.data, "vt", 2) == 0) return VT_T;
	if (strncmp(word.data, "vn", 2) == 0) return VN_T;
	if (strncmp(word.data, "f", 1) == 0) return F_T;
	return UNKNOWN_T;
}

// if called with word (SV(NULL, -1)), deallocates the string
char* sv_cstr_toggle(SV word){ 
	static char* cstr;
	if (word.data == NULL) {free(cstr); return NULL;}
	if (!cstr) cstr = (char*)calloc(512,1);
	memcpy(cstr, word.data, word.len);
	return cstr;
}

FC_T find_face_type(SV line){// line already after 'f' field
	int a, b, c;
	if (strstr(sv_cstr_toggle(line), "//")) return FVN;

	switch (sscanf(line.data, "%d/%d/%d", &a, &b, &c)){
		case(1): return FV;
		case(2): return FVT;
		case(3): return FVTN;
		default:{} return F_UNKNOWN;
	}
}

void append_quad(Mesh *mesh, int d1, int d2, int d3, int d4){
	d1--; d2--; d3--; d4--;
	append(mesh->tris, (tris_t){d1, d2, d3});
	append(mesh->tris, (tris_t){d1, d3, d4});
	mesh->num_tris+=2;
}
void append_tris(Mesh *mesh, int d1, int d2, int d3){
	d1--; d2--; d3--;
	append(mesh->tris, (tris_t){d1, d2, d3});
	mesh->num_tris+=1;
}

void append_quad_uv(Mesh *mesh, int d1, int d2, int d3, int d4){
	d1--; d2--; d3--; d4--;
	append(mesh->uv_idx, (uv_idx_t){d1, d2, d3});
	append(mesh->uv_idx, (uv_idx_t){d1, d3, d4});
	mesh->num_uv_idxs+=2;
}
void append_tris_uv(Mesh *mesh, int d1, int d2, int d3){
	d1--; d2--; d3--;
	append(mesh->uv_idx, (uv_idx_t){d1, d2, d3});
	mesh->num_uv_idxs+=1;
}

void append_quad_norm(Mesh *mesh, int d1, int d2, int d3, int d4)
	{(void)mesh; (void)d1; (void) d2; (void)d3; (void) d4;}
void append_tris_norm(Mesh *mesh, int d1, int d2, int d3)
	{(void)mesh; (void)d1; (void) d2; (void)d3;}

void parse_obj(asset_disc_t disc, Mesh* mesh)
{
	// preserve the very first file_string SV length
	SV file_str = file_to_sv(disc.obj_name);
	SV file = file_str;

	int parsed;
	float v1, v2, v3;
	int d1, d2, d3, d4;
	int t1, t2, t3, t4;
	int n1, n2, n3, n4;

	while (file.len > 0) {
		SV line = chop_by_delim(&file, '\n');
		if (line.len > 0){
			SV word = chop_by_delim(&line, ' ');
			switch (parse_word(word)) {
				case V_T: {
					sscanf(line.data, "%f %f %f", &v1, &v2, &v3);
					append(mesh->vertices, (vec4_t){v1, v2, v3, 1.0});
					mesh->num_vertices++;
				}
				break;
				case VT_T: {
					sscanf(line.data, "%f %f", &v1, &v2);
					append(mesh->uv, (vec2_t){v1, v2});
					mesh->num_uvs++;
				}
				break;
				case F_T: {
					FC_T face_type = find_face_type(line);
					switch (face_type){
						case(FVTN):{
							parsed = sscanf(line.data, "%d/%d/%d %d/%d/%d %d/%d/%d %d/%d/%d", 
										     &d1, &t1, &n1, &d2, &t2, &n2, &d3, &t3, &n3, &d4, &t4, &n4);
							switch(parsed){
								case(12):append_quad(mesh, d1, d2, d3, d4); 
										 append_quad_uv(mesh, t1, t2, t3, t4);
										 append_quad_norm(mesh, n1, n2, n3, n4);
										 break;
								case(9): append_tris(mesh, d1, d2, d3); 
										 append_tris_uv(mesh, t1, t2, t3);
										 append_tris_norm(mesh, n1, n2, n3);
										 break;
							}
						}
						break;
						case(FVN):{
							parsed = sscanf(line.data, "%d//%d %d//%d %d//%d %d//%d", 
										     &d1, &n1, &d2, &n2, &d3, &n3, &d4, &n4);
							switch(parsed){
								case(8): append_quad(mesh, d1, d2, d3, d4); 
										 append_quad_norm(mesh, n1, n2, n3, n4);
										 break;
								case(6): append_tris(mesh, d1, d2, d3); 
										 append_tris_norm(mesh, n1, n2, n3);
										 break;
							}
						}
						break;
						case(FVT):{
							parsed = sscanf(line.data, "%d/%d %d/%d %d/%d %d/%d", 
										     &d1, &t1, &d2, &t2, &d3, &t3, &d4, &t4);
							switch(parsed){
								case(8): append_quad(mesh, d1, d2, d3, d4); 
										 append_quad_uv(mesh, t1, t2, t3, t4);
										 break;
								case(6): append_tris(mesh, d1, d2, d3); 
										 append_tris_uv(mesh, t1, t2, t3);
										 break;
							}
						}
						break;
						case(FV):{
							parsed = sscanf(line.data, "%d %d %d %d", &d1, &d2, &d3, &d4);
							switch (parsed){
							    case(4): append_quad(mesh, d1, d2, d3, d4); break;
							    case(3): append_tris(mesh, d1, d2, d3); break;
							}
						}
						case(F_UNKNOWN):
						default:
						break;
					}
				}
				case VN_T: // later implement vertex normal parsing
				case UNKNOWN_T:
				default: 
				break;
			}
		}
	}
	memcpy(mesh->T, disc.T, sizeof(mat4_t));
	memcpy(mesh->R, disc.R, sizeof(mat4_t));
	memcpy(mesh->S, disc.S, sizeof(mat4_t));

	// this is hacky but suffices for now. this is freed in renderer
	mesh->ss_vertices = malloc(mesh->num_vertices * sizeof(vec2_t));
	mesh->depth = malloc(mesh->num_vertices * sizeof(uint32_t));
	munmap(file_str.data, file_str.len);
}

void initialize_resources(){
	for (int i = 0; i < ASSET_COUNT; i++)
		parse_obj(asset_paths[i], &assets[i]);
}

void free_resources(){
	sv_cstr_toggle((SV){NULL, -1});
	for (int i = 0; i < ASSET_COUNT; i++){
		free(assets[i].ss_vertices);
		if (assets[i].depth)    free(assets[i].depth);
		if (assets[i].vertices) FREE_ARR(assets[i].vertices);
		if (assets[i].tris)     FREE_ARR(assets[i].tris);
		if (assets[i].uv)       FREE_ARR(assets[i].uv);
	}
}
#endif // OBJ_PARSER_IMPLEMENTATION

#endif // OBJ_PARSER
