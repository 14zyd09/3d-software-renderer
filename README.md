# Software Renderer (WIP)
 
A rudimentary barebones software rasterizer written in C, using SDL2 only for window creation and displaying the framebuffer. All the underlying math (transformation, projection, rasterization) is done manually.
 
## Demo

https://github.com/user-attachments/assets/cd44bb24-cca3-4626-8424-de69ed86aead

## Features

- Simple `.obj` parser (vertices, UVs(not used yet), triangle/quad faces in `v`, `v/vt`, `v//vn`, `v/vt/vn` formats)
- Manual MVP pipeline (model transform, perspective projection)
- Triangle rasterization with barycentric triangle filling
- Z-Buffer depth testing
- Rudimentary mesh rotation (demonstration purposes)
- WASD controls (for debugging purposes)
## Status
 
Early work in progress. Known issues / TODO:
 
- Gaps between triangles due to floating point precision. (Need to switch to fixed point floating point or integer)
- UV-mapped textures parsed but not used yet
- No culling frustum for clipping out of sight triangles
- No multithreading. Everything on single core
## Dependencies
 
- SDL2
## Building
 
no build script yet. compile with your C compiler of choice, linking against SDL2.
