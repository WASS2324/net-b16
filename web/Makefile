ALL: game.js game.wasm

LIBSRC  := $(wildcard src/*.c)
LIBOBJ  := $(LIBSRC:.c=.o)

game.js game.wasm: wrapper.o libgame.a
	emcc $^ -o game.js \
	    -s ALLOW_MEMORY_GROWTH=1 \
	    -s EXPORTED_RUNTIME_METHODS=ccall,cwrap \
	    -s EXPORTED_FUNCTIONS='["_new_default", "_nb_rows", "_nb_cols", "_get_piece_shape", "_get_piece_orientation", "_delete", "_play_move", "_restart", "_won", "_check_edge", "_undo", "_redo", "_solve", "_new_random"]'

%.o: %.c
	emcc -I src -c $< -o $@

libgame.a: $(LIBOBJ)
	emar rcs libgame.a $^

clean:
	rm -f *.o src/*.o game.wasm game.js libgame.a