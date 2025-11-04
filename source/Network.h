#ifndef NETWORK_H
#define NETWORK_H

#include <stddef.h>
#include <stdbool.h>

bool connect_to_server();
bool network_is_connected();
bool network_send_data(void *data, size_t size);
#endif//NETWORK_H