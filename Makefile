CFLAGS = -std=c11 -Iinclude -Llib

default:
	gcc $(CFLAGS) -o main.exe main.c -lraylib -lgdi32 -lwinmm && ./main
