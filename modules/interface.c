#include "../include/interface.h"
#include "../include/raylib.h"
#include <stdio.h>

#define GRID_SIZE 20

void interface_init() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Snake");//anoigei to parathiro toy snake me tis analoges diastaseis
    SetTargetFPS(60);//ta max fps einai 60
}

void interface_close() {//klhnei to parathiro
    CloseWindow();
}

void interface_draw_frame(State state) {
    BeginDrawing();

    ClearBackground(LIGHTGRAY);

    List snake = state_info(state)->snake;
    ListNode node = list_first(snake);
    while (node != LIST_EOF) {//ftiaxnei ena fidi apo mple kykloys
        Vector2* snake_part = list_node_value(snake, node);
        DrawCircle(snake_part->x * GRID_SIZE + GRID_SIZE / 2, snake_part->y * GRID_SIZE + GRID_SIZE / 2, GRID_SIZE / 2, BLUE);
        node = list_next(snake, node);
    }

    List objects = state_objects(state, (Vector2){0, 0}, (Vector2){SCREEN_WIDTH, SCREEN_HEIGHT});//ftiaxnei mia lista apo objects se sigkekrimena oria
    node = list_first(objects);
    Object obj;
    Color color;
    while(node != LIST_EOF){//prospelash ths listas
        obj = list_node_value(objects, node);
       if(obj->type == APPLE){//dialegei xroma analoga to object type
        color = RED;
       }else if (obj->type == EAGLE){
        color=BROWN;
       }
        DrawCircle(obj->position.x * GRID_SIZE + GRID_SIZE / 2, obj->position.y * GRID_SIZE + GRID_SIZE / 2, GRID_SIZE / 2, color);//zwgrafizei enan kyklo me to antistoixo xrwma
        node = list_next(objects, node);
    }
    list_destroy(objects);

    char score_text[50];
    sprintf(score_text, "Score: %d", state_info(state)->score);//grafei to score
    DrawText(score_text, 20, 20, 30, WHITE);//emfanizei to score

    DrawFPS(SCREEN_WIDTH - 20, 30);//emfanizei ta fps

    if (state_info(state)->game_over) {//otan xasei
        DrawText(//emfanizei to parakatw minima
            "GAME OVER! PRESS [ENTER] TO RESTART",
            GetScreenWidth() / 2 - MeasureText("GAME OVER! PRESS [ENTER] TO RESTART", 20) / 2,
            GetScreenHeight() / 2 - 50, 20, RED
        );
    }

    EndDrawing();
}