// This header file contains function declarations that are used 
// for the implementation of state_test.c.

#pragma once

#include "raylib.h"
#include "ADTList.h"
#include "ADTVector.h"
#include "state.h"


// The function add_object adds objects to the list of objects of the state
// accepting the type of the object, its position and its size as parameters.
// It is made only for the purpose of the state_test, 
// to test the collisions from the state_update function of state.c.
// It is not necessary for the implementation of the game.
void add_object(State state, ObjectType type, Vector2 position, double size);