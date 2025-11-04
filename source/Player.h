#pragma once
#include <emscripten/emscripten.h>
#include <emscripten/html5.h>

typedef struct Player {
    float position[3];
    float velocity[3];
    float up[3];
    float gravity;
    float speed;
} Player;

bool keys_pressed[255] = {};

float clamp(float a, float b, float c){
    return ((a < b) ? (b) : ((a > c) ? (c) : (a)));
}

EM_BOOL mouseCallback(int eventType, const EmscriptenMouseEvent *event, void *userData)
{
    switch (eventType)
    {
    case EMSCRIPTEN_EVENT_MOUSEDOWN:
        emscripten_request_pointerlock("#canvas", true);
        break;
    case EMSCRIPTEN_EVENT_MOUSEUP:
        break;
    case EMSCRIPTEN_EVENT_MOUSEMOVE:
        break;
    
    default:
        return false;
        break;
    }
    return true;
}

EM_BOOL keyboardCallback(int eventType, const EmscriptenKeyboardEvent *event, void *userData)
{
    switch(eventType)
    {
        case EMSCRIPTEN_EVENT_KEYDOWN:
            keys_pressed[event->keyCode] = true;
            return true;
            break;

        case EMSCRIPTEN_EVENT_KEYUP:
            keys_pressed[event->keyCode] = false;
            return true;
            break;

        default:
            return false;
            break;
    }
}

void update_player(Player *plr)
{
    if(keys_pressed['W'])
    {
        plr->position[1] += plr->speed;
    }
    if(keys_pressed['S'])
    {
        plr->position[1] -= plr->speed;
    }
    if(keys_pressed['A'])
    {
        plr->position[0] += plr->speed;
    }
    if(keys_pressed['D'])
    {
        plr->position[0] -= plr->speed;
    }
}