#ifndef PACKET_H
#define PACKET_H

enum PacketType {
    
};

typedef struct __attribute__((packed)) Packet {
    char packetType;
    void *data;
    Packet(char type, void *data): packetType(type), data(data) {};
} Packet;

#endif//PACKET_H