CFLAGS = -std=c++17 -Iinclude -Llib -g

default:
	g++ $(CFLAGS) -o main main.cpp -lraylib -lgdi32 -lwinmm && ./main
