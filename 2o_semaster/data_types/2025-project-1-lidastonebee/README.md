![run-tests](../../workflows/run-tests/badge.svg)

## 2025 Project 1

Assignment: https://k08.chatzi.org/projects/project1/


### Personal Information

In the `AUTHORS` file, add a line in the following format:

```
sdi2400999,my-github-username,FirstName LastName
```

The correctness of the file format is automatically checked when you push to GitHub.  
If there is an error, you will receive an email notification and will need to correct it  
for your submission to be accepted.

### Submitted Exercises

List here the exercises (and any bonus ones) that you are submitting.  
If an exercise is located in unexpected files, also mention those files here.

- Exercise 1
- Exercise 2
- Exercise 3
- Exercise 4
- Exercise 6

### Documentation

A small description of each exercise I have implemented, some difficulties that I faced and some general comments.

#### Exercise 1

In the implementation of `StateInfo state_info(State state)`, I did not face any difficulty. The key point was to return everything that `state->info` contains. Because `StateInfo` is a pointer, the function returns the dereference from `state->info` or in other words `&state->info`. We could have the same result if we have created new variables that contains information from the `state`, like the following:
```c
StateInfo state_info(State state) {

    StateInfo info = malloc(sizeof(*info));
	info->snake = state->info.snake;
	info->snake_direction = state->info.snake_direction;
	info->playing = state->info.playing;
	info->paused = state->info.paused;
	info->score = state->info.score;
    return info;

}
```
In the `List state_objects(State state, Vector2 top_left, Vector2 bottom_right)` function we should traverse the vector with all the objects of the `state` and then add to the list only the objects that have the proper coordinates and are placed between the range of the  rectangle. The most important part is this condition:
```c
if (x >= top_left.x && x <= bottom_right.x &&
            y >= top_left.y && y <= bottom_right.y)
```
As it concerns the unit test, we simply create a new state, checking that is not `NULL`, we get the necessary information from  `state_info` function and after we check the initial information of the game. After, we check if there is any object between the range of the screen. We do this check twice, one for  `top_left = (800,800) , bottom_right = (1600,1600)` and the other for `top_left = (0,0) , bottom_right = (800,800)`. To be more specific, we count each object we found, and then we check other information like the type of the object, the size and the position. 

#### Exercise 2

In order to update the `state`, we have to use the `state->frame_counter`, because we want to update the `state` every 4 frames (UPDATE_STATE_FRAMES) and not 1. So, we constantly add 1 in the counter and we check if the counter reach the number 4. If not, the `state` is not updating and we return. When we reach the 4th frame, we zero the counter and we start updating the `state`.
Then, we check which button is pressed, in order to change the direction of the snake, restart the game or even pause it. For teh movement of the snake we should also check the previous direction of movement in order to avoid self-collision. In addition, in order to restart the game, we should check two conditions at the same time:
```c
if (keys->enter == true && state->info.playing == false) {
```
And we should not forget to return, when the game is over. Otherwise, the game will never end.
```c
if (state->info.playing == false) {
		return; 
}
```
For the initial movement of the snake with complexity O(n), we use the following method:
```c
    // Starting from the tail (the beginning of the list),
    // ending at the head (the finish of the list)
    // Move every part of the snake in the position of the next one
	ListNode prev_node = list_first(state->info.snake);
	Vector2* prev_value = list_node_value(state->info.snake, prev_node);

	for (ListNode node = list_next(state->info.snake, prev_node);
	node != LIST_EOF;
	node = list_next(state->info.snake, node)) {

		Vector2* value = list_node_value(state->info.snake, node);

		// Get the value from the current node 
        // And insert it to the previous node 
		*prev_value = *value;

		// Move the pointer to the next node
		prev_value = value;
	}

	// create the new head using the previous head, the last node
	Vector2 new_head_pos = move_in_direction(*prev_value, state->info.snake_direction, SNAKE_SIZE);
    *prev_value = new_head_pos;
```
The snake body is made from two or many parts that are stored in the `snake` list. Each element of the list is a vector (type `Vector2`) which contains the position of the snake part.
The snake is moving as it is described:


Every part of the snake moves in the position that the next one was situated, while the head moves by `SNAKE_SIZE` in direction of the movement.

Now, about the unit test, in the `test_state_update()`, we check the initial movement of the snake, without pressing any button, and the position of the head, in order to check if the snake moves correctly. Then, we change the pressed button, we update the state and we check what the snake have done. 
```c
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
    

```
For now, we ignore the `enter` button because we haven't made the conditions for ending of the game (collisions).

#### Exercise 3

Continue adding new futurns in `state_update` function. Starting with the creation of new objects, apples and eagles. Before creating new objects, we check how many objects are in the perimeter of the snake head (with the word perimater we mean MAX_DIST from snake head). In order to find the object distance from snake head we use the helpful function `vec2_distance` to calculate the distance from two vectors (`Vector2`). Then, we add as many objects as needed, with the help of the function `add_random_objects`, in order to reach the `MIN_<OBJECT>_NUM`, if we found out that the total number of objects between the perimeter of the snake head are less than expected.


For the movement of the eagles, we traverse the `object` vector, and when we found an eagle, we move the eagle by `EAGLE_SPEED` moving in the previous direction, so we change the eagle's new position and then, we randomly but evenly change the new direction. We use this condition:
```c
if (randf(0, 1) < EAGLE_TURN_PROB) {

	// Choose randomly but evenly the new direction
    obj->direction = (Direction)randi(0, 3); 
}
```
because the functions `randf` and `randi` return random numbers between a specific range. Especially, with this `randf(0, 1) < EAGLE_TURN_PROB` we change the direction with probability `EAGLE_TURN_PROB`. Moreover, for the `(randf(0, 1) < EAGLE_TURN_PROB)` we choose the range (0,1) because `EAGLE_TURN_PROB = 0.07` and the range (0,3) because `Direction` is numbered from 0 until 3.

Last but not least, let's analyze the collisions.

So as to check the collisions, we use the `CheckCollisionCircles` function for `raylib`.

We traverse the whole list of the snake, getting the value of each node, the position of each part of the snake. If the node is not the head of the snake, then we check if the head is collise with the body part of the snake. In this point we should pay attention at the part of the radius that the `CheckCollisionCircles` function use. If we use the normal `SNAKE_SIZE`, the tail collise with head immediately and the game is over at first sight. Exactly because the initial parts of the snake are so close to each other, we should avoid the self-collition. That's why we devide the snake radius by 3 `(SNAKE_SIZE / 3)` and the game is continuing normaly.
Inside the loop that traverse the snake, we add a new loop that traverse the vector objects, searching for eagles and when we found them, we check if the current part of the snake collise with an eagle. With these conditions the game is over. 


Now, inside the loop that traverse the vector objects, if the object is not a eagle but is an apple, we check for a collision with the apple and the snake head. We have to remind that the snake is growing by only adding a new head moved by `SNAKE_SIZE` in the direction of the movement of the snake, without moving the other parts of the snake. If this is true, we create a new pointer to vector (`Vector2*`) with the position of the new head, we add the new head in the end of the list, we increase the score by 1 and then we have to remove the apple that is eaten. In order to success this one, we have to find the index of the last object in the vector. If the apple is not the last object, we have to move the apple in the end of the list with the help of the functions `vector_get_at` and `vector_set_at` because we firstly find the last object of the vector and then we move the apple in the position of the last object. After that, we remove the last object and decreasing the index, because we have removed one object. 

At this moment, we should explain a little bit more the unit test. 

For the objects that are between the range of the screen, we create a list that contains the snake and a pointer to  vector (`Vector2*`) with the position of the snake head. Then, we calculate the offset that will always be in the center of the screen taking into consideration the head of the snake as landmark, and after the `top_left` and `bottom_right`. We made the same checkings for the visible objects, the objects that will be in the screen. As we continue, we check the movement of the eagles, comparing the old position and direction with the new one.
We use these variables
```c
float x_dif = fabs(old_pos.x - new_pos.x);
float y_dif = fabs(old_pos.y - new_pos.y);
TEST_ASSERT((x_dif == EAGLE_SPEED && y_dif == 0) || (y_dif == EAGLE_SPEED && x_dif == 0));
```
because the eagle can move in one direction at a time, every `UPDATE_STATE_FRAMES`, either horizontally  or vertically. 

After, we check the `enter` button. Firstly, we have a `while` loop that is always true, updating the game continuesly, until the game is over. When the game is over we check the `enter` button, and the if the game is restarting again with the initial information.

Before finishing each `test` function we should not forget to free the memory.

Next, I have created some new functions in order to check each collision separately.

To be more specific, in the `test_snake_eagle_collision` we create a new state, taking the needed info, findig the position of the snake head and then place a new eagle directly after snake's head. We add the new eagle with the function `add_object` that I created. I have created a separately header file `test_functions.h` which contains this extra function:
```c
// The function add_object adds objects to the list of objects of the state
// accepting the type of the object, its position and its size as parameters.
// It is made only for the purpose of the state_test, 
// to test the collisions from the state_update function of state.c.
// It is not necessary for the implementation of the game.
void add_object(State state, ObjectType type, Vector2 position, double size);
```
From `state.c`:
```c
// It adds a new object to the list of objects.
void add_object(State state, ObjectType type, Vector2 position, double size) {

    // Initial direction of object is RIGHT
    Object obj = create_object(type, position, size, RIGHT);
    vector_insert_last(state->objects, obj);
}
```
So, this function is made only in order to check the collisions between the objects and the snake.


Now, in the `test_snake_apple_collision` function, we do almost the same process but this time we add a new apple in front of snake's head. Additionally, we check the number of apples between the perimetre of snake's head in order to reasure that the eaten apple is being removed and a new one is being added to the list.
We increase the size of the screen, the visible part, in order to reach the `MAX_DIST` from snake's head. Lastly, we check the snake size, the position of the new head and the score.


The last function of the test is the `test_snake_self_collision`. As the name reveals, in this function we check the collisions between the head and the another part of the body. For this purpose, we create new pointers to vectors (`Vector2`) that contains new parts of the snake body. I should clarify that all new pointers to vector are dynamically allocated with `malloc`. Then, we add the new parts at the end of the list. Finally, we move the snake in that way in order to collise with itself (starting from: RIGHT->UP->LEFT->DOWN).

#### Exercise 4

For this implementation, the snake is moving with complexity O(1).
```c
    // Initial head position
	Vector2 head_pos = snake_head_pos(state->info.snake);
	
	// New head position after moving
	// in the snake direction by SNAKE_SIZE
	Vector2 new_head_pos = move_in_direction(head_pos, state->info.snake_direction, SNAKE_SIZE);
	
    // Create a vector for the new head position
	Vector2* new_head_position = create_vector(new_head_pos);

	// Add the new head to the snake
	list_insert_next(state->info.snake, list_last(state->info.snake), new_head_position);

	// Remove the tail of the snake
	list_remove_next(state->info.snake, LIST_BOF);
```
The general idea is that we find the new head position, we add the new head at the end of the list and then we remove the first node of the list, the tail, without moving any other part of the snake. We add this logic, the movement of the snake in the end of the `state_update` in order to avoid doing double checks and extra deductions of the tail if an apple is eaten or not. 


#### Exercise 5

I haven't implemented this exercise. I have very general idea about the implementation although is really general. The main idea is to work with the `ADT Map` in order to find the necessary objects that are situated in a specific area. So, in the `state_objects ` function we will give the coordinates and the function will return a list with all object inside the coordinates but the result will be return much more faster because the `Map` will search for objects that are between a specific range and not the whole list of the objects.

With the same logic, `state_update` will update the objects that are maximum 2 screens away from the snake (the rest objects will remain stable). And with this method we will not check all the objects of the state. The same process will be use for the collisions with the objects.

#### Exercise 6

The basic function we should implement is the `interface_draw_frame`. The `interface_init` and the `interface_close` are already done in the `game.example.c`.

First of all, we should find all the information of the game from the `state_info` function. Then, create the list of the snake, find the offset concerning the snake's head and the middle of the screen and also the coordinates οf the visible screen. With the offset we change the position of each object we want to draw, in order the snake head to be always in the center of the screen.
After, we start drawing the snake, really simple, just drawing circles with the function `DrawCircleV`. I choose to draw two circles when one snake part is drawing in order to create an outline for the snake. The outline is bigger than the actuall snake part. The number that I have choose to divide the radius `SNAKE_SIZE` it wasn't specific althouth because I try a lot of them, I came to the conclusion that this one was the best one for this interface. The colors also was my chose and doesn't affect the functionality of the game. These two notices belong to the aesthetic part. With the same process, I found the visible objects, the objects that are situated between the coordinates of the screen, with the `state_objects` function, I traverse the list, I found their new position with the offset and I draw them. The only difference between the two types of the objects in the drawing was the color and the size.

Before, exit the `interface_draw_frame` function, we draw the score and the FPS with the `DrawText` function which is like the `printf` but for the inteface, the fisrt one in the left corner and the other one in the right one.

When the `state` is paused, we draw the proper messages, also choosing the size the posistion of the letters and their color. We stop the drawing:
```c
EndDrawing();
```
and we return.


Something simular is happening when the game is over with the difference that we add an invisible rectangle in the outline of the writen message on the screen, so as the message to be centered.

The general grafics of the games are really simple. Just using the basic functions from `raylib` in order to draw circles. In the future new images for the snake (texture) and the objects as well as music can be added while playing, eating apples or when the game is over. 

And the connection between the interface and the actual game, is the `game.c`, in which inside the `main`
 function, the functions from `interface.c` are called one by one in order, with the help of the next line:
 ```c
// This call call continuously the update_and_draw function until the user closes the window
start_main_loop(update_and_draw);

 ```
 In this function, the `state_update` and  the `interface_draw_frame` is being called the one after the other. A key is pressed first, then the state is being updated and lastly the frame is being drawn. 

