#include <packet.h>

void makePacket(uint8_t* returnData, uint8_t header, uint8_t* data, uint8_t dataSize)
{
    uint16_t checkSum = 0;
    uint8_t i;

    returnData[0] = checkSum = header;
    for(i = 1; i <= dataSize; i++) {
        uint8_t temp = data[i - 1]; 
        returnData[i] = temp;
        checkSum += temp;
    }
    returnData[i] = (uint8_t)checkSum;
}

bool checkPacket(uint8_t* packet, uint8_t dataSize)
{
    uint16_t checkSum = 0;
    uint8_t i;

    checkSum = packet[0];
    for(i = 1; i <= dataSize; i++) {
        uint8_t temp = packet[i]; 
        checkSum += temp;
    }

    if((uint8_t)checkSum == packet[i]) {
        return true;
    } else {
        return false;
    }
}