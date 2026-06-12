#define VEC2_IMPLEMENTATION
#include "math/vec2.h"
#define MATRIX_IMPLEMENTATION
#include "math/mat4.h" 
#define TRANS_IMPLEMENTATION
#include "math/trans.h"
#define OBJ_PARSER_IMPLEMENTATION
#include "obj_parser.h"
#define RASTERIZER_IMPLEMENTATION
#include "rasterizer.h"

#define THETA 70
#define Z_NEAR 0.1 
#define Z_FAR 1000

int i;

int process_input(void)
{
	int j;
	SDL_PumpEvents();
	const Uint8* keystroke = SDL_GetKeyboardState(NULL);
	if (keystroke[SDL_SCANCODE_W]){
		for (j = 0; j < ASSET_COUNT; j++)
			inc_t_z(-0.05, assets[j].T);
	}
	if (keystroke[SDL_SCANCODE_S]){
		for (j = 0; j < ASSET_COUNT; j++)
			inc_t_z(0.05, assets[j].T);
	}
	if (keystroke[SDL_SCANCODE_A]){
		for (j = 0; j < ASSET_COUNT; j++)
			inc_t_x(-0.05, assets[j].T);
	}
	if (keystroke[SDL_SCANCODE_D]){
		for (j = 0; j < ASSET_COUNT; j++)
			inc_t_x(0.05, assets[j].T);
	}
	if (keystroke[SDL_SCANCODE_E]){
		for (j = 0; j < ASSET_COUNT; j++)
			inc_t_y(0.05, assets[j].T);
	}
	if (keystroke[SDL_SCANCODE_Q]){
		for (j = 0; j < ASSET_COUNT; j++)
			inc_t_y(-0.05, assets[j].T);
	}

	SDL_Event e;
	while(SDL_PollEvent(&e)){
		switch(e.type){
			case(SDL_QUIT):  return false;
			case(SDL_KEYDOWN):
				if (e.key.keysym.sym == SDLK_ESCAPE)
					return false;
		}
	}
	return true;
}

void calculate_mvp(Mesh mesh, mat4_t *MVP){
	//// COMPUTE MVP ////
	////  P x V x M  ////

	// 1. (model to world space) calculate M from T*R*S
	mat4_t identity = {{1,0,0,0},
				  	   {0,1,0,0},
				  	   {0,0,1,0},
				  	   {0,0,0,1}};
	mul_mat(mesh.S, identity); // scale
	mul_mat(mesh.R, identity); // rotate
	mul_mat(mesh.T, identity); // translate

	// 2. (world to view space) V computation:
	// (for now assume camera is at origin and pointing down negative z)
	mat4_t V = {{1,0,0,0},
			    {0,1,0,0},
			    {0,0,1,0},
			    {0,0,0,1}};

	// 3. (view to clip space) P projection matrix:
	float a = SCREEN_HEIGHT/SCREEN_WIDTH;
	float f = 1 / tan((THETA * M_PI / 180.0f) / 2);

	// OLD APPROACH
	float lam = (float)Z_FAR/(Z_FAR-Z_NEAR); 
	mat4_t P = {{a*f, 0,  0,   0},
				{0,   f,  0,   0},
				{0,   0, -lam, -lam*Z_NEAR},
				{0,   0, -1,   0}};
	
//	float lam_z = -(Z_FAR+Z_NEAR)/(Z_FAR-Z_NEAR);
//	float lam_w = -(2.0f *Z_FAR*Z_NEAR)/(Z_FAR-Z_NEAR);
//	mat4_t P = {{a*f, 0,  0,   0},
//				{0,   f,  0,   0},
//				{0,   0, lam_z, lam_w},
//				{0,   0, -1,   0}};
	
	//mul_mat(M,identity); // identity already is M
	mul_mat(V,identity);
	mul_mat(P,identity);
	copy_mat(identity, *MVP);
}

void render_mesh(Mesh *mesh){

	mat4_t MVP;
	color_t red = (color_t){.r=255, .a=255};
	color_t green = (color_t){.g=255, .a=255};
	color_t blue = (color_t){.b=255, .a=255};
	calculate_mvp(*mesh, &MVP); 

	for (int i = 0; i < mesh->num_vertices; i++){
		vec4_t clip = mul_mat_vec(MVP, mesh->vertices[i]);	

		clip.x /= clip.w; clip.y /= clip.w; clip.z /= clip.w; 
		clip.w = 1;
		if (clip.z <= 0)
			return;

		// todo: if triangle outside -1 to 1 range we should skip it

		mesh->ss_vertices[i].x = ( (SCREEN_WIDTH-1)*(clip.x + 1))/2;
		mesh->ss_vertices[i].y = (SCREEN_HEIGHT-1) - ((SCREEN_HEIGHT-1) * (clip.y + 1))/2; 
		//mesh->depth[i] = 255*clip.z;
		mesh->depth[i] = (255*(clip.z-1));
	}

	for (int i = 0; i < mesh->num_tris; i++){
		point2_t a = { mesh->ss_vertices[mesh->tris[i].id0], 
					   red,
					   mesh->depth[mesh->tris[i].id0]};
		point2_t b = { mesh->ss_vertices[mesh->tris[i].id1], 
					   green,
					   mesh->depth[mesh->tris[i].id1]};
		point2_t c = { mesh->ss_vertices[mesh->tris[i].id2], 
					   blue,
					   mesh->depth[mesh->tris[i].id2]};
		fill_triangle_framebuffer_color(a, b, c);
	}
}

#define ROT_MOD ((double)2*M_PI)
float tot_angle;
void scene_animations(){
	const mat4_t I = {{1,0,0,0},
					  {0,1,0,0},
					  {0,0,1,0},
					  {0,0,0,1}};
	//mat4_t B = {{1,0,0,0},
	//				  {0,1,0,0},
	//				  {0,0,1,0},
	//				  {0,0,0,1}};
	tot_angle = fmod((SDL_GetTicks() / 1000.0 * 1.5), ROT_MOD); 
	float angle_y = tot_angle;
	//float angle_z = ROT_MOD - tot_angle;
	copy_mat(I, assets[0].R);
	set_rot_y(angle_y, assets[0].R);
	//set_rot_z(angle_z, B);
	//mul_mat(B,assets[0].R);
}

void draw_assets(){
	clear_framebuffer(0xFF000000);
	clear_zbuffer(0xFF000000);
	for (i=0;i<ASSET_COUNT;i++)
		render_mesh(&assets[i]);
	render_framebuffer();                       
	//render_zbuffer();                       
}

////////////////////////////////////////////////////
// TODO:
// Understand the code structure: 
// 		fix line flickering
// 		uv mapped textures
// 		use clip space to clip unseen triangles
//		render on a separate thread(vm) and use messaging

int main(void)
{
	// build an engine and feed scene description
	create_window();
	initialize_resources();

	while(process_input()){
		scene_animations(); 
		limit_framerate();
		draw_assets();
	}

	free_resources();
	destroy_window();
}


// ZBUFFER RENDERING EXAMPLE:
//clear_zbuffer(0xFF000000);
//for (int i = 0; i < assets[0].num_tris; i++){
//	point2_t a = { .vec = screen_vertices[assets[0].indexes[i].id0], 
//				   .depth = assets[0].vertices[assets[0].indexes[i].id0].depth };
//	point2_t b = { .vec = screen_vertices[assets[0].indexes[i].id1], 
//				   .depth = assets[0].vertices[assets[0].indexes[i].id1].depth };
//	point2_t c = { .vec = screen_vertices[assets[0].indexes[i].id2], 
//				   .depth = assets[0].vertices[assets[0].indexes[i].id2].depth };
//	fill_triangle_zbuffer(c, b, a);
//}
//render_zbuffer();                       
//
//
//point2_t a = { mesh->ss_vertices[mesh->tris[i].id0], 
//			   mesh->color[mesh->tris[i].id0], 
//			   mesh->depth[mesh->tris[i].id0]};
//point2_t b = { mesh->ss_vertices[mesh->tris[i].id1], 
//			   mesh->color[mesh->tris[i].id1], 
//			   mesh->depth[mesh->tris[i].id1]};
//point2_t c = { mesh->ss_vertices[mesh->tris[i].id2], 
//			   mesh->color[mesh->tris[i].id2], 
//			   mesh->depth[mesh->tris[i].id2]};
//fill_triangle_framebuffer_color(c, b, a);
