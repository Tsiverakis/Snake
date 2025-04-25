#include "../../include/interface.h"
#include "../../include/state.h"
#include <stdio.h>
#include <stdlib.h>
#include "../../include/raylib.h"

State state;

int main() {

    interface_init();//anoigei to parathiro toy paixnidioy

    state = state_create();//ftiaxnei thn state

    KeyState keys = malloc(sizeof(*keys));

    //ListNode node;
    //Vector2* snake_head;

    while (!WindowShouldClose()) {

        keys->up = IsKeyDown(KEY_UP);
        keys->down = IsKeyDown(KEY_DOWN);
        keys->left = IsKeyDown(KEY_LEFT);
        keys->right = IsKeyDown(KEY_RIGHT);
        keys->enter = IsKeyDown(KEY_ENTER);
        keys->p = IsKeyDown(KEY_P);
        keys->n = IsKeyDown(KEY_N);

        state_update(state, keys);//kanei ta updates sthn state
        
        interface_draw_frame(state);//emfanizei ta grafika

    }

    free(keys);//
    state_destroy(state);//apeleytherwnei ton xwro poy katalmbanei h state
    interface_close();//kleinei ta grafika

    return 0;
}