//////////////////////////////////////////////////////////////////
//
// Test for the state.h module
//
//////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <math.h>
#include "acutest.h"			// Simple library for unit testing

#include "state.h"
#include "test_functions.h"


///// Helpful fuctions ////////////////////////////////////////
//
// Checks the (approximate) equality of two double
// (due to errors, a == b is not exact when comparing double).
static bool double_equal(double a, double b) {
	return fabs(a-b) < 1e-6;
}

// Checks the equality of two vectors Vector2
static bool vec2_equal(Vector2 a, Vector2 b) {
	return double_equal(a.x, b.x) && double_equal(a.y, b.y);
}

// Returns the position of the snake head
static Vector2 snake_head_pos(State state) {
	List snake = state_info(state)->snake;
	return *(Vector2*)list_node_value(snake, list_last(snake));
}


/////////////////////////////////////////////////////////////////////

// Checks the basic function which creates the initial state of the game
void test_state_create() {
	State state = state_create();
	TEST_ASSERT(state != NULL);

	StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	TEST_ASSERT(info->playing);
	TEST_ASSERT(!info->paused);
	TEST_ASSERT(info->score == 0);

	// Initial position of the snake
	TEST_ASSERT( vec2_equal( snake_head_pos(state), (Vector2){0,0}) );
	TEST_ASSERT(info->snake_direction == RIGHT);

	// First check

	// Check if there are objects in the state between the range of the screen
	// top_left = (800,800) , bottom_right = (1600,1600)
	List list_obj = state_objects(state, (Vector2){SCREEN_WIDTH,SCREEN_HEIGHT}, (Vector2){1600,1600});
	TEST_ASSERT(list_obj != NULL);
	int num_of_apples = 0 , num_of_eagles = 0;
	for (ListNode node = list_first(list_obj); node != LIST_EOF; node = list_next(list_obj, node)) {
		Object obj = list_node_value(list_obj, node);
		TEST_ASSERT(obj != NULL);
		if (obj->type == APPLE) {

			// Count the number of apples
			num_of_apples++;
		}	
		else if (obj->type == EAGLE) {

			// Count the number of eagles
			num_of_eagles++;
		}

		// Check the type of object
		TEST_ASSERT(obj->type == APPLE || obj->type == EAGLE);

		// Check the size of object
		TEST_ASSERT(obj->size > 0);

		// Check the position of object, to be in the range of the screen
		TEST_ASSERT(obj->position.x >= SCREEN_WIDTH && obj->position.x <= 1600);
		TEST_ASSERT(obj->position.y >= SCREEN_HEIGHT && obj->position.y <= 1600);
	}

	// List is empty
	// There are no objects in the specific range of the screen
	TEST_ASSERT(num_of_apples == 0);
	TEST_ASSERT(num_of_eagles == 0);

	// Second check

	// top_left = (0,0) , bottom_right = (800,800)
	list_obj = state_objects(state, (Vector2){0,0}, (Vector2){SCREEN_WIDTH,SCREEN_HEIGHT});
	TEST_ASSERT(list_size(list_obj) > 0);
	num_of_apples = 0;
	num_of_eagles = 0;
	for (ListNode node = list_first(list_obj); node != LIST_EOF; node = list_next(list_obj, node)) {
		Object obj = list_node_value(list_obj, node);
		TEST_ASSERT(obj != NULL);
		if (obj->type == APPLE) {
			num_of_apples++;
		}	
		else if (obj->type == EAGLE) {
			num_of_eagles++;
		}		
		TEST_ASSERT(obj->type == APPLE || obj->type == EAGLE);
		TEST_ASSERT(obj->size > 0);
		TEST_ASSERT(obj->position.x >= 0 && obj->position.x <= SCREEN_WIDTH);
		TEST_ASSERT(obj->position.y >= 0 && obj->position.y <= SCREEN_HEIGHT);
	}

	// There are objects in the specific range of the screen
	// but less than the expected number
	// Since we have not yet entered the update_state function
	TEST_ASSERT(num_of_apples > 0 && num_of_apples < MIN_APPLES_NUM);
	TEST_ASSERT(num_of_eagles > 0 && num_of_eagles < MIN_EAGLES_NUM);


	list_destroy(list_obj);
	state_destroy(state);
	
    
}

// Checks if the state is updated correctly
void test_state_update() {
	State state = state_create();
	TEST_ASSERT(state != NULL);
	StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	// Information about the buttons (initially none is pressed)
	struct key_state keys = { false, false, false, false, false, false, false };
	
	// Without any key, the snake moves to the right
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
		state_update(state, &keys);	// lots of updates are needed for the move of the snake
	}
	
	// Initial position of the snake	
	TEST_ASSERT( vec2_equal( snake_head_pos(state), (Vector2){SNAKE_SIZE,0}) );
	TEST_ASSERT( info->snake_direction == RIGHT );

	// Change the direction

    // Snake moves UP
    keys.up = true;	
	keys.down = false;
	keys.left = false;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

	// Update the state 
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

	// Verify the movement of the snake
    TEST_ASSERT(info->snake_direction == UP);
	// Verify the position of the snake
    TEST_ASSERT(vec2_equal(snake_head_pos(state), (Vector2){SNAKE_SIZE, -SNAKE_SIZE})); 
    

    // Snake moves LEFT
    keys.up = false;	
	keys.down = false;
	keys.left = true;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }
	
    TEST_ASSERT(info->snake_direction == LEFT); 
    TEST_ASSERT(vec2_equal(snake_head_pos(state), (Vector2){0, -SNAKE_SIZE})); 
    

    // Snake moves RIGHT
	keys.up = false;	
	keys.down = false;
	keys.left = false;
	keys.right = true;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

	for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }
	// Is not possible to move right, since the snake is moving left
    TEST_ASSERT(info->snake_direction == LEFT);
	// Snake continues moving left	
    TEST_ASSERT(vec2_equal(snake_head_pos(state), (Vector2){-SNAKE_SIZE, -SNAKE_SIZE})); 
    

    // Snake moves DOWN
    keys.up = false;	
	keys.down = true;
	keys.left = false;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

    TEST_ASSERT(info->snake_direction == DOWN);
    TEST_ASSERT(vec2_equal(snake_head_pos(state), (Vector2){-SNAKE_SIZE, 0})); 
    

	// Pause the game

	keys.up = false;	
	keys.down = false;
	keys.left = false;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = true;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

	TEST_ASSERT(info->paused == true); 
	

	// Update the game for 1 frame

	keys.up = false;	
	keys.down = false;
	keys.left = false;
	keys.right = false;
	keys.enter = false;
	keys.n = true;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }
	// Keep the last direction of the snake	
	TEST_ASSERT(info->snake_direction == DOWN);

	// Update the state once again
	for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

	List snake = info->snake;

	// Reference point is the head of the snake
	Vector2* snake_head = list_node_value(snake, list_first(snake));
 
	// Culculate the offset for the visible area, that is the camera of the game
	// which is the center of the screen
	Vector2 offset = {
		snake_head->x - SCREEN_WIDTH / 2,
		snake_head->y - SCREEN_HEIGHT / 2
	};
 
	Vector2 top_left = { offset.x - SCREEN_WIDTH, offset.y - SCREEN_HEIGHT };
	Vector2 bottom_right = { offset.x + SCREEN_WIDTH, offset.y + SCREEN_HEIGHT };

	// Check the objetcs that are in the visible area
	List list_obj = state_objects(state, top_left, bottom_right);
	int num_of_apples = 0;
	int num_of_eagles = 0;
	for (ListNode node = list_first(list_obj); node != LIST_EOF; node = list_next(list_obj, node)) {
		Object obj = list_node_value(list_obj, node);
		TEST_ASSERT(obj != NULL);
		if (obj->type == APPLE) {
			num_of_apples++;
		}	
		else if (obj->type == EAGLE) {
			num_of_eagles++;
		}		
		TEST_ASSERT(obj->type == APPLE || obj->type == EAGLE);
		TEST_ASSERT(obj->size > 0);
		TEST_ASSERT(obj->position.x >= top_left.x && obj->position.x <= bottom_right.x);
		TEST_ASSERT(obj->position.y >= top_left.y && obj->position.y <= bottom_right.y);
	}
	
	// Objects that are in the visible area
	// are less than MIN_APPLES_NUM and MIN_EAGLES_NUM respectively
	// because the MΑΧ_DIST, that is the distance of the objects from the head of the snake,
	// exceeds the range of the visible area
	TEST_ASSERT(num_of_apples < MIN_APPLES_NUM);
	TEST_ASSERT(num_of_eagles < MIN_EAGLES_NUM);

	// Check movement of the eagle
	List eagle_list = state_objects(state, (Vector2){0, 0}, (Vector2){SCREEN_WIDTH, SCREEN_HEIGHT});
	for (ListNode node = list_first(eagle_list); node != LIST_EOF; node = list_next(eagle_list, node)) {
		Object obj = list_node_value(eagle_list, node);
		if (obj->type == EAGLE){

			// Keep the initial position of the eagle			
			Vector2 old_pos = obj->position;

			// Keep the initial direction of the eagle
			Direction old_direction = obj->direction;

			// Update the state for 1 frame
			for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
				state_update(state, &keys);
			}

			// Find the new position and the new directions of the eagle
			Vector2 new_pos = obj->position;
			Direction new_direction = obj->direction;

			// Different positions, so the eagle has moved
			TEST_ASSERT(!vec2_equal(old_pos, new_pos));

			// Verify that the eagle has moved by EAGLE_SPEED
			// either on the x axis or on the y axis			
			float x_dif = fabs(old_pos.x - new_pos.x);
        	float y_dif = fabs(old_pos.y - new_pos.y);
        	TEST_ASSERT((x_dif == EAGLE_SPEED && y_dif == 0) || (y_dif == EAGLE_SPEED && x_dif == 0));

			// The direction of the eagle must remain the same			
			TEST_ASSERT(old_direction == new_direction); 
			TEST_ASSERT(new_pos.x >= 0 && new_pos.x <= SCREEN_WIDTH);
			TEST_ASSERT(new_pos.y >= 0 && new_pos.y <= SCREEN_HEIGHT);
			
		}
	}

	// Find a state where the game ends
	while(1) {
		for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
			state_update(state, &keys);
		}
		if (info->playing == false) {
			TEST_ASSERT(info->playing == false);
			break;
		}
		
	}

	// When we find it, we restart the game by pressing the enter key
	TEST_ASSERT(info->playing == false);
	keys.up = false;	
	keys.down = false;
	keys.left = false;
	keys.right = false;
	keys.enter = true;
	keys.n = false;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
       	state_update(state, &keys);
    }

	// Verify that the game has restarted
	TEST_ASSERT(info->playing == true); 
		
		
	// Check the head position and the direction of the snake
	TEST_ASSERT( vec2_equal( snake_head_pos(state), (Vector2){0,0}) );
	TEST_ASSERT( info->snake_direction == RIGHT );



	// Free the memory
	list_destroy(list_obj);
	list_destroy(eagle_list);
    state_destroy(state);


}

// Check snake collision with eagle
void test_snake_eagle_collision() {
    State state = state_create();
	TEST_ASSERT(state != NULL);
    StateInfo info = state_info(state);    
	TEST_ASSERT(info != NULL);


    Vector2 head_pos = snake_head_pos(state);

	// Place an eagle exactly in front of the snake's head
    Vector2 eagle_pos = { head_pos.x + SNAKE_SIZE, head_pos.y }; 

	// Add the eagle in the direction of the snake, 
	// with the help of the add_object function
    add_object(state, EAGLE, eagle_pos, EAGLE_SIZE);

    
    struct key_state keys = { false, false, false, false, false, false, false };
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys); 
    }

	// The game has ended due to collision with the eagle
    TEST_ASSERT(info->playing == false);

    
    state_destroy(state);
}

// Check snake collision with apple
void test_snake_apple_collision() {
    State state = state_create();
	TEST_ASSERT(state != NULL);
    StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	// Check the initialiazation of the game
    TEST_ASSERT(info->playing == true); 
    TEST_ASSERT(info->score == 0);      
    TEST_ASSERT(vec2_equal(snake_head_pos(state), (Vector2){0, 0})); 

	// Collision with apple
	// Place an apple exactly in front of the snake's head    
    Vector2 head_pos = snake_head_pos(state);
    Vector2 apple_pos = { head_pos.x + SNAKE_SIZE, head_pos.y };

	
    // Add the apple in the state of the game, 
	// with the help of the add_object function
    add_object(state, APPLE, apple_pos, APPLE_SIZE);

    struct key_state keys = { false, false, false, false, false, false, false };
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys); 
    }

	List snake = info->snake;

	Vector2* snake_head = list_node_value(snake, list_first(snake));
 
	Vector2 offset = {
		snake_head->x - SCREEN_WIDTH / 2,
		snake_head->y - SCREEN_HEIGHT / 2
	};
 
	Vector2 top_left = { offset.x - 1500, offset.y - 1500 };
	Vector2 bottom_right = { offset.x + 1500, offset.y + 1500 };

	// Check the number of apples in the range of the snake's head
    List objects = state_objects(state, top_left, bottom_right);
    int apple_count = 0;
    for (ListNode node = list_first(objects); node != LIST_EOF; node = list_next(objects, node)) {
        Object obj = list_node_value(objects, node);
        if (obj->type == APPLE) {
            apple_count++;
        }
    }

	// The number of apples must be equal to the minimum required
	TEST_ASSERT(apple_count == MIN_APPLES_NUM); 
	
	// Check the size of the snake
	// Check that the snake has grown by SNAKE_SIZE,
	// placing a new head position at the end of the snake's list

	// The snake has now 3 parts, the head and 2 body parts
    TEST_ASSERT(list_size(snake) == 3); 
	
	// Check the movement of the snake after eating the apple

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

	// Check that the snake has moved right by SNAKE_SIZE
    TEST_ASSERT(vec2_equal(snake_head_pos(state), (Vector2){head_pos.x + 2 * SNAKE_SIZE, head_pos.y})); // Head should move forward

	// Check the score
	
	// Check that the score has increased by 1
	TEST_ASSERT(info->score == 1);


	
	list_destroy(objects);
    state_destroy(state); 
}

// Check snake self collision
void test_snake_self_collision() {

    State state = state_create();
	TEST_ASSERT(state != NULL);
    StateInfo info = state_info(state);
	TEST_ASSERT(info != NULL);

	// Dynamically allocate memory for snake body parts
    Vector2* body_part_3 = malloc(sizeof(Vector2));
    Vector2* body_part_4 = malloc(sizeof(Vector2));
    Vector2* body_part_5 = malloc(sizeof(Vector2));

    *body_part_3 = (Vector2){ -2 * SNAKE_SIZE, 0 };
    *body_part_4 = (Vector2){ -3 * SNAKE_SIZE, 0 };
    *body_part_5 = (Vector2){ -4 * SNAKE_SIZE, 0 };

	// Pleced the new body parts in the snake's list
    list_insert_next(info->snake, list_last(info->snake), body_part_3);
    list_insert_next(info->snake, list_last(info->snake), body_part_4);
    list_insert_next(info->snake, list_last(info->snake), body_part_5);

    struct key_state keys = { false, false, false, false, false, false, false };
    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

    // Move upwards	
    keys.up = true;	
	keys.down = false;
	keys.left = false;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

    // Move left	
    keys.up = false;	
	keys.down = false;
	keys.left = true;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

    // Move downwards
    keys.up = false;	
	keys.down = true;
	keys.left = false;
	keys.right = false;
	keys.enter = false;
	keys.n = false;
	keys.p = false;

    for (int i = 0; i < UPDATE_STATE_FRAMES; i++) {
        state_update(state, &keys);
    }

	// The game eands because the snake's head collides with its body
    TEST_ASSERT(info->playing == false); 

    
    state_destroy(state);
}

// List with all the tests
TEST_LIST = {
	{ "test_state_create", test_state_create },
	{ "test_state_update", test_state_update },
	{ "test_snake_eagle_collision", test_snake_eagle_collision },
	{ "test_snake_apple_collision", test_snake_apple_collision },
	{ "test_snake_self_collision", test_snake_self_collision },

	{ NULL, NULL } // terminate the list with NULL
};

