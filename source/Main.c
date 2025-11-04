#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <emscripten/html5_webgl.h>

// GL
#define GLFW_INCLUDE_ES3
#include <GL/glfw.h>
#include <GLES3/gl3.h>

// network
#include "Network.h"
#include "Player.h"
#include "Object.h"

EM_BOOL resizeCallback(int eventType, const EmscriptenUiEvent *uiEvent, void *userData);
EM_BOOL mouseCallback(int eventType, const EmscriptenMouseEvent *uiEvent, void *userData);
int SCREEN_WIDTH, SCREEN_HEIGHT;
double SCREEN_CENTER_X, SCREEN_CENTER_Y;
void setCanvasSize();

struct Data {
    GLuint shaderProgram;
};

Player *localPlayer;

void loop()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if(network_is_connected())
    {
        network_send_data(localPlayer, sizeof(Player));
        update_player(localPlayer);
    }

    glFlush();
}

void initPlayer()
{
    localPlayer = (Player *) malloc(sizeof(Player));
    localPlayer->speed = 5.25f;
}

int main()
{
    initPlayer();

    if(!connect_to_server())
    {
        printf("ERROR!\nWas Not successful in connecting to the server, try again.\n");
        return -1;
    }

    if (!glfwInit()) {
        return -1;
    }

    EmscriptenWebGLContextAttributes attrs;
    emscripten_webgl_init_context_attributes(&attrs);
    attrs.alpha = false;
    attrs.antialias = false;
    attrs.majorVersion = 1;
    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx = emscripten_webgl_create_context("#canvas", &attrs);
    if(emscripten_webgl_make_context_current(ctx)){
        return -1;
    }

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    
    setCanvasSize();

    emscripten_set_mousedown_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, true, mouseCallback);
    emscripten_set_mouseup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, true, mouseCallback);
    emscripten_set_mousemove_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, true, mouseCallback);

    emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, true, keyboardCallback);
    emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, true, keyboardCallback);

    emscripten_set_main_loop(loop, -1, true);
}

void setCanvasSize()
{
    double WIDTH, HEIGHT;
    emscripten_get_element_css_size("body", &WIDTH, &HEIGHT);
    SCREEN_WIDTH = WIDTH;
    SCREEN_HEIGHT = HEIGHT;
    SCREEN_CENTER_X = WIDTH / 2.0;
    SCREEN_CENTER_Y = HEIGHT / 2.0;
    emscripten_set_canvas_element_size("#canvas", SCREEN_WIDTH, SCREEN_HEIGHT);
    emscripten_set_resize_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, true, resizeCallback);
    glViewport(0, 0, WIDTH, HEIGHT);
}

EM_BOOL resizeCallback(int eventType, const EmscriptenUiEvent *uiEvent, void *userData)
{
    SCREEN_WIDTH = uiEvent->windowInnerWidth;
    SCREEN_HEIGHT = uiEvent->windowInnerHeight;

    SCREEN_CENTER_X = (double) SCREEN_WIDTH / 2.0;
    SCREEN_CENTER_Y = (double) SCREEN_HEIGHT / 2.0;

    emscripten_set_canvas_element_size("#canvas", SCREEN_WIDTH, SCREEN_HEIGHT);

    glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    return true;
}