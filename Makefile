fast:
	gcc renderer.c -lSDL2 -lm -O3 -Wall -Wextra  && ./a.out
avx:
	gcc renderer.c -lSDL2 -lm -O3 -march=native -Wall -Wextra  && ./a.out
build:
	gcc renderer.c -lSDL2 -lm -g -Wall -Wextra  && ./a.out
expand:
	gcc -E -o renderer.i renderer.c -lSDL2 -lm -g -Wall -Wextra #-DROUND_PIXELS
run:
	./a.out
deb: 
	gdb -q a.out

