#ifndef __PACKET_H__
#define __PACKET_H__

#include <stdint.h>

void makePacket(uint8_t* returnData, uint8_t header, uint8_t* data, uint8_t dataSize);
bool checkPacket(uint8_t* packet, uint8_t dataSize);

#endif