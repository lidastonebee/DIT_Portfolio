
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include "ADTVector.h"
#include "ADTList.h"
#include "state.h"

// The comlete information of the game state.
// The type State is a pointer to this struct, but the struct itself
// is not visible to the user.

struct state {
	Vector objects;			// include elements Object (apples, eagles)
	struct state_info info;	// General information for the state of the game
	int frame_counter;      // Counter of frames
};


// Helpful functions /////////////////////////////////////////////////////////////////////////////////
//
// Creates and returns a new object
static Object create_object(ObjectType type, Vector2 position, double size, Direction direction) {
	Object obj = malloc(sizeof(*obj));
	obj->type = type;
	obj->position = position;
	obj->size = size;
	obj->direction = direction;
	return obj;
}

// Creates and returns a new vector
static Vector2* create_vector(Vector2 value) {
	Vector2* res = malloc(sizeof(*res));
	*res = value;
	return res;
}

// Returns a vector displaced by distance in direction dir as it concerns vec
static Vector2 move_in_direction(Vector2 vec, Direction dir, float distance) {
	Vector2 res = vec;
	switch (dir) {
	    case UP:    res.y -= distance; break;
	    case DOWN:  res.y += distance; break;
	    case RIGHT: res.x += distance; break;
	    case LEFT:  res.x -= distance; break;
	}
	return res;
}

// Returns the distance between two vectors
static double vec2_distance(Vector2 vec1, Vector2 vec2) {
	double xd = vec1.x - vec2.x;
	double yd = vec1.y - vec2.y;
	return sqrt(xd*xd + yd*yd);
}

// Returns the position of the snake head
static Vector2 snake_head_pos(List snake) {
	return *(Vector2*)list_node_value(snake, list_last(snake));
}

// Returns a real random number in the range [min,max]
static double randf(double min, double max) {
	return min + (double)rand() / RAND_MAX * (max - min);
}

// Returns an integer random number in the range [min,max
static int randi(int min, int max) {
	return min + rand() % (max - min + 1);
}

// Create num objects in random distance from the snake, and with random direction
// of movement
static void add_random_objects(State state, ObjectType type, int num) {
	Vector2 head_pos = snake_head_pos(state->info.snake);
   
	for (int i = 0; i < num; i++) {
	    // Random position and direction
	    Vector2 position = move_in_direction(head_pos, randi(0, 3), randf(MIN_DIST, MAX_DIST));
	    Direction dir = randi(0, 3);
	    int size = type == APPLE ? APPLE_SIZE : EAGLE_SIZE;
	    Object obj = create_object(type, position, size, dir);
	    vector_insert_last(state->objects, obj);
	}
}

// It adds a new object to the list of objects.
void add_object(State state, ObjectType type, Vector2 position, double size) {

	// Initial direction of object is RIGHT
    Object obj = create_object(type, position, size, RIGHT);
    vector_insert_last(state->objects, obj);
}
/////////////////////////////////////////////////////////////////////////////////////////////////////

// Its creates and returns the initial state of the game

State state_create() {

	// Creation of the state
	State state = malloc(sizeof(*state));

	// General information 
	state->info.playing = true;			// The game starts immediately
	state->info.paused = false;			// Witout being paused
	state->info.score = 0;				// Initial score 0
	state->frame_counter = 0;			// Initial frame 0

	// Create the snake
	state->info.snake = list_create(free);													// automatically free the memory
	list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){0, 0}));			// head
	list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){-SNAKE_SIZE, 0}));// tail

	state->info.snake_direction = RIGHT;	// Initial move to the right

	// create the vector of objects
	// and add objects
	
	state->objects = vector_create(0, NULL);

	add_random_objects(state, APPLE, MIN_APPLES_NUM);
	add_random_objects(state, EAGLE, MIN_EAGLES_NUM);

	return state;
}

// Returns the basic information of the game in the state

StateInfo state_info(State state) {

	// state->info haves all the needed information
	return &state->info;
}

// Returns a list with all the objects of the game in the state,
// whose position is within the rectangle with top left corner top_left 
// and bottom right bottom_right.

List state_objects(State state, Vector2 top_left, Vector2 bottom_right) {

	
    List result = list_create(free);

	// Traversing the vector of objects
    for (int i = 0; i < vector_size(state->objects); i++) {
        Object obj = vector_get_at(state->objects, i);
		
		
        float x = obj->position.x;
        float y = obj->position.y;
		
		// Add the object only if the coordinate is within the rectangle
        if (x >= top_left.x && x <= bottom_right.x &&
            y >= top_left.y && y <= bottom_right.y) {
            list_insert_next(result, LIST_BOF, obj);
        }
    }

    return result;
}


// Updates the state of the game after 1 frame,
// while a certain key is pressed.

void state_update(State state, KeyState keys) {
	
	state->frame_counter++;

    // The state is updated every UPDATE_STATE_FRAMES
    if (state->frame_counter < UPDATE_STATE_FRAMES) {
        return;
    }

    // Zero the frame counter and counting from the beginning
    state->frame_counter = 0;	

	// Restarting the game when
	// Enter key pressed and the game is over
	if (keys->enter == true && state->info.playing == false) {

		
		state->info.playing = true;
		state->info.paused = false;
		state->info.score = 0;
		state->frame_counter = 0;
	
		// Free previous list of snake
		list_destroy(state->info.snake); 
		state->info.snake = list_create(free);
		list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){0, 0})); 
		list_insert_next(state->info.snake, LIST_BOF, create_vector((Vector2){-SNAKE_SIZE, 0})); 
		state->info.snake_direction = RIGHT;
	
		//Free previous vector of objects
		vector_destroy(state->objects); 
		state->objects = vector_create(0, NULL);
		add_random_objects(state, APPLE, MIN_APPLES_NUM);
		add_random_objects(state, EAGLE, MIN_EAGLES_NUM);
	
		return;
	}

	// State is not updated when the game is over
	if (state->info.playing == false) {
		return; 
	}

	// Pause or unpause the game when the p key is pressed
	if(keys->p == true) {
		state->info.paused = !state->info.paused;
	}

	// Update frame by frame, 
	// helping debbugging
	
	if(state->info.paused == true && keys->n == false) {
		return;
	}
	
	// Update the direction of the snake
	// depending on the pressed key and the previous direction
	if (keys->up == true && state->info.snake_direction != DOWN) {
		state->info.snake_direction = UP;
		
	} else if (keys->down == true && state->info.snake_direction != UP) {
		state->info.snake_direction = DOWN;
	
	} else if (keys->right == true && state->info.snake_direction != LEFT) {
		state->info.snake_direction = RIGHT;
		
	} else if (keys->left == true && state->info.snake_direction != RIGHT) {
		state->info.snake_direction = LEFT;
		
	}

	// Create objects

	// Count total objects in the perimeter of snake head
	int apple_no = 0, eagle_no = 0;
	for(int i = 0; i < vector_size(state->objects); i++){
		Object obj = vector_get_at(state->objects, i);
		if(obj->type == APPLE){

			// Distance apple from the snake head
			double apple_dist_from_snake_head = vec2_distance(obj->position, snake_head_pos(state->info.snake));

			// The apple is added if the distance
			// from the snake head is less than MAX_DIST
			if(apple_dist_from_snake_head <= MAX_DIST){
				apple_no++;
			}
		}
		else if(obj->type == EAGLE){
			double eagle_dist_from_snake_head = vec2_distance(obj->position, snake_head_pos(state->info.snake));
			
			if(eagle_dist_from_snake_head <= MAX_DIST){
				eagle_no++;
			}
		}

	}

	// Objetcs are added if the number of objects is less than the MIN_<OBJECT>_NUM
	if(apple_no < MIN_APPLES_NUM ) {
		add_random_objects(state, APPLE, MIN_APPLES_NUM - apple_no);
	}
	if(eagle_no < MIN_EAGLES_NUM ) {
		add_random_objects(state, EAGLE, MIN_EAGLES_NUM - eagle_no);
	}

	// Eagle movement
	for(int i = 0; i < vector_size(state->objects); i++){
		Object obj = vector_get_at(state->objects, i);
		if(obj->type == EAGLE){

			// Move the eagle by EAGLE_SPEED in the direction of its movement 
			obj->position = move_in_direction(obj->position, obj->direction, EAGLE_SPEED );

			// Change direction condition
			
			// With probability EAGLE_TURN_PROB
			if (randf(0, 1) < EAGLE_TURN_PROB) {

				// Choose randomly but evenly the new direction
                obj->direction = (Direction)randi(0, 3); 
            }
			
		}
	}

	
	// Initial head position
	Vector2 head_pos = snake_head_pos(state->info.snake);
	
	// New head position after moving
	// in the snake direction by SNAKE_SIZE
	Vector2 new_head_pos = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
	
	// Collision with object / snake body

	// Starting from the tail (list_first(state->info.snake)),
	// ending at the head (list_last(state->info.snake))
	for (ListNode node = list_first(state->info.snake); node != LIST_EOF; node = list_next(state->info.snake, node)) {
		Vector2* snake_body = list_node_value(state->info.snake, node);

		// Ignoring the head for self-collision
		if (node != list_last(state->info.snake)) {

			// Collision with snake body
			// Reducing the size of the snake radius 
			// to avoid false collision
			if (CheckCollisionCircles(snake_head_pos(state->info.snake), SNAKE_SIZE / 3, *snake_body, SNAKE_SIZE / 3)) {
				state->info.playing = false;
				return;
			}
		}
 
		for (int i = 0; i < vector_size(state->objects); i++) {
			Object obj = vector_get_at(state->objects, i);
			if (obj->type == EAGLE) {

				// Collision with eagle
				if (CheckCollisionCircles(*snake_body, SNAKE_SIZE, obj->position, EAGLE_SIZE)) {			
					state->info.playing = false;
					
					return;
				}
			}
			else if (obj->type == APPLE) {

				// Collision with apple
				if (CheckCollisionCircles(snake_head_pos(state->info.snake), SNAKE_SIZE, obj->position, APPLE_SIZE)) {
					
					         		
					// Create a vector for the new head position
        			Vector2* new_head = create_vector(new_head_pos);
        			
        
					// Add the new head in the end of the list
            		list_insert_next(state->info.snake, LIST_EOF, new_head);

					
					state->info.score += 1;

					// Find the position of the last object in the vector
        			int last_object_pos = vector_size(state->objects) - 1;

					// The apple is not the last object in the vector
        			if (i != last_object_pos) {

						// Find the object in the last position
            			Object last_obj = vector_get_at(state->objects, last_object_pos);

						// Add in the end of the vector the last eaten apple
						// which was in the position i
						vector_set_at(state->objects, i, last_obj);
        			}

					// Remove the eaten apple from the vector
					// The apple is the last object in the vector
        			vector_remove_last(state->objects);

					// After removing the apple, we decrease the index i
					// which indicates the number of objects
            		i--; 

					
					
				}
			}
		}
	}

	// Create a vector for the new head position
	Vector2* new_head_position = create_vector(new_head_pos);

	// Add the new head to the snake
	list_insert_next(state->info.snake, list_last(state->info.snake), new_head_position);

	// Remove the tail of the snake
	list_remove_next(state->info.snake, LIST_BOF);

	
}

// Destroy the state and free the memory
void state_destroy(State state) {

	// Destroy the snake
	if (state->info.snake != NULL) {
		list_destroy(state->info.snake);
	}
	
	// Destroy the objects
	if (state->objects != NULL) {
		vector_destroy(state->objects);
	}
	
	// Free memory
	free(state);
	
}
