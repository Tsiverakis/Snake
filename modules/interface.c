#include "../include/interface.h"
#include "../include/raylib.h"
#include <stdio.h>

#define OBJECT_SIZE 20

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

    Vector2 offset;
    Vector2 *snake_head;
    ListNode node;
    node = list_last(state_info(state)->snake);
    snake_head = list_node_value(state_info(state)->snake,node);

    offset.x = SCREEN_WIDTH / 2 - snake_head->x;//ypologizei to offset gia na kentraristei h kamera
    offset.y = SCREEN_HEIGHT / 2 - snake_head->y;
    List snake = state_info(state)->snake;
    node = list_first(snake);
    while (node != LIST_EOF) {//ftiaxnei ena fidi apo mple kykloys
        Vector2* snake_part = list_node_value(snake, node);
        DrawCircle(snake_part->x + offset.x, snake_part->y + offset.y, SNAKE_SIZE / 2, BLUE);
        node = list_next(snake, node);
    }

    Vector2 top_left,bottom_right;//ypologizei kapoia oria gia na ektipwnontai ta objects stis swstes theseis
    top_left.x = snake_head->x - SCREEN_WIDTH * 200;
    top_left.y = snake_head->y - SCREEN_HEIGHT * 200;

    bottom_right.x =  snake_head->x + SCREEN_WIDTH * 200;
    bottom_right.y = snake_head->y + SCREEN_HEIGHT * 200;

    List objects = state_objects(state, top_left, bottom_right);//ftiaxnei mia lista apo objects se sigkekrimena oria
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
        DrawCircle(obj->position.x + offset.x, obj->position.y + offset.y, OBJECT_SIZE / 2, color);//zwgrafizei enan kyklo me to antistoixo xrwma
        node = list_next(objects, node);
    }
    list_destroy(objects);
    
    DrawText(TextFormat("%04i", state_info(state)->score), 20, 20, 40, WHITE);//grafei to score
	DrawFPS(SCREEN_WIDTH - 80, 0);//grafei ta fps

    if (!state_info(state)->playing) {//otan xasei
        DrawText(//emfanizei to parakatw minima
            "GAME OVER! PRESS [ENTER] TO RESTART",
            GetScreenWidth() / 2 - MeasureText("GAME OVER! PRESS [ENTER] TO RESTART", 20) / 2,
            GetScreenHeight() / 2 - 50, 20, BLACK
        );
    }

    EndDrawing();
}