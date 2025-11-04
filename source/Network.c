#include <emscripten/websocket.h>
#include <stddef.h>
#include <stdio.h>
#include "Network.h"

EMSCRIPTEN_WEBSOCKET_T sock;
bool open;

EM_BOOL onNetworkMessage(int eventType, const EmscriptenWebSocketMessageEvent *event, void *userData)
{
    unsigned char *data = event->data;
    // printf("%i\n", data[0]);
    return true;
}

EM_BOOL onNetworkClose(int eventType, const EmscriptenWebSocketCloseEvent *event, void *userData)
{
    printf("Connection closed.\nReason: %s\nCode: %hu\n", event->reason, event->code);
    sock = 0;
    open = false;
    return true;
}
EM_BOOL onNetworkConnection(int eventType, const EmscriptenWebSocketOpenEvent *event, void *userData)
{
    printf("Successfully connected to the network.\n");
    open = true;
    return true;
}

bool connect_to_server()
{
    if(!emscripten_websocket_is_supported())
    {
        printf("WebSockets are not supported.\nUnable to connect to server.\n");
        return -1;
    }
    printf("WebSockets are supported.\nAttempting to connect to server...\n");


    EmscriptenWebSocketCreateAttributes sockAttrs;
    emscripten_websocket_init_create_attributes(&sockAttrs);
    sockAttrs.createOnMainThread = true;
    
    sockAttrs.protocols = "binary";
    
    sockAttrs.url = "ws://147.185.221.212:9170";

    sock = emscripten_websocket_new(&sockAttrs);

    emscripten_websocket_set_onopen_callback(sock, NULL, onNetworkConnection);
    emscripten_websocket_set_onclose_callback(sock, NULL, onNetworkClose);
    emscripten_websocket_set_onmessage_callback(sock, NULL, onNetworkMessage);

    return true;
}
bool network_is_connected()
{
    return open;
}

bool network_send_data(void *data, size_t size)
{
    if(!network_is_connected()) return false;
    emscripten_websocket_send_binary(sock, data, size);
    return true;
}
