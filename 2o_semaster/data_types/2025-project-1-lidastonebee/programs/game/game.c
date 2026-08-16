//////////////////////////////////////////////////////////////////////////////
//
// The actual snake game with the help of raylib
//
//////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "raylib.h"

#include "interface.h"
#include "state.h"

State state;


// In order to draw one frame, a key should be pressed
void update_and_draw() {
    struct key_state keys;

	// Ready function that automatically detects which key is pressed
	keys.up = IsKeyDown(KEY_UP);
	keys.down = IsKeyDown(KEY_DOWN);
	keys.left = IsKeyDown(KEY_LEFT);
	keys.right = IsKeyDown(KEY_RIGHT);
	keys.enter = IsKeyDown(KEY_ENTER);
	keys.p = IsKeyDown(KEY_P);
	keys.n = IsKeyDown(KEY_N);
	state_update(state, &keys);
	interface_draw_frame(state);
}

int main() {
	state = state_create();
	interface_init();

	// This call call continuously the update_and_draw function until the user closes the window
	start_main_loop(update_and_draw);

	interface_close();

	return 0;
}



