#include "raylib.h"

#include "state.h"
#include "interface.h"


void interface_init() {

    // Initialize the game window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake Game");
    SetTargetFPS(60);
    InitAudioDevice();
}

void interface_close() {
    CloseAudioDevice();
    CloseWindow();
}

// Draw the visible objects of the game (one frame)
void interface_draw_frame(State state) {

    BeginDrawing();

    // Black background screen
    ClearBackground(BLACK);

    StateInfo info = state_info(state);

    List snake = info->snake;
    Vector2* snake_head = list_node_value(snake, list_last(snake));

     // Calculate the offset for the visible area
     // using the snake head position
     Vector2 offset = {
        snake_head->x - SCREEN_WIDTH / 2,
        snake_head->y - SCREEN_HEIGHT / 2
    };

    // Screen moving area
    Vector2 top_left = { offset.x - SCREEN_WIDTH, offset.y - SCREEN_HEIGHT };
    Vector2 bottom_right = { offset.x + SCREEN_WIDTH, offset.y + SCREEN_HEIGHT };      

    // Draw the snake
    for (ListNode node = list_first(snake); node != LIST_EOF; node = list_next(snake, node)) {
        Vector2* snake_part = list_node_value(snake, node);
        // Adjust the position of the snake part by subtracting the offset
        Vector2 changed_position = {
            snake_part->x - offset.x,
            snake_part->y - offset.y
        };

        // Draw the outline of the snake part
        DrawCircleV(changed_position, SNAKE_SIZE / 1.2, DARKGREEN);

        // Draw the snake part
        DrawCircleV(changed_position, SNAKE_SIZE / 1.4, LIME);
    }

    // Find visible objects
    List objects = state_objects(state, top_left, bottom_right);

    // Draw the objects (apples and eagles)
    for (ListNode node = list_first(objects); node != LIST_EOF; node = list_next(objects, node)) {
        Object obj = list_node_value(objects, node);

        // Adjust the position of the object by subtracting the offset
        Vector2 changed_position = {
            obj->position.x - offset.x,
            obj->position.y - offset.y
        };
        if (obj->type == APPLE) {

            // Draw the outline of the apple
            DrawCircleV(changed_position, APPLE_SIZE / 1.8, MAROON);

            // Draw the apple
            DrawCircleV(changed_position, APPLE_SIZE / 2, RED);
        } else if (obj->type == EAGLE) {

            // Draw the outline of the eagle
            DrawCircleV(changed_position, EAGLE_SIZE / 1.1, DARKBROWN);

            // Draw the eagle
            DrawCircleV(changed_position, EAGLE_SIZE / 1.2, BROWN);
        }
    }

    // Draw score and FPS
    DrawText(TextFormat("Score: %04i", info->score), 20, 20, 30, WHITE);
    DrawFPS(SCREEN_WIDTH - 100, 20);

      
    if (info->paused == true) {

        // Draw pause message
        DrawText("PAUSED", SCREEN_WIDTH / 2 - MeasureText("PAUSED", 40) / 2, SCREEN_HEIGHT / 2 - 20, 40, YELLOW);
        DrawText("PRESS [P] TO CONTINUE" , SCREEN_WIDTH / 2 - MeasureText("PRESS [P] TO CONTINUE", 20) / 2, SCREEN_HEIGHT / 2 + 30, 20, YELLOW);
        EndDrawing();
        return;
    }

    if (info->playing == false) {

        // Draw game over message
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.5));
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - MeasureText("GAME OVER", 50) / 2, SCREEN_HEIGHT / 2 - 100, 50, RED);
        DrawText(TextFormat("Final Score: %04i", info->score), SCREEN_WIDTH / 2 - MeasureText("Final Score: 0000", 30) / 2, SCREEN_HEIGHT / 2, 30, WHITE);
        DrawText("PRESS [ENTER] TO RESTART", SCREEN_WIDTH / 2 - MeasureText("PRESS [ENTER] TO RESTART", 20) / 2, SCREEN_HEIGHT / 2 + 50, 20, WHITE);
    }

    EndDrawing();
}
