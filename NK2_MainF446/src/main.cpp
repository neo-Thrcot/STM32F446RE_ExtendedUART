#include <Arduino.h>
#include <packet.h>
#include <stm32f446_uart.h>

#define MY_IRQn_USE
#define LINE_RX         3
#define LINE_TX         2

HardwareSerial PCSerial(PA10, PA9);

/*Line UART test*/
bool is_line_request  = false;
bool is_line_received = false;
bool is_line_ovrun    = false;
USART LineSerial(USART2, LINE_RX, LINE_TX);
void Line_Receive_CmpltCallback(void);
void Line_Receive_OvrunCallback(void);

void setup(void)
{
  LineSerial.init(115200);
  LineSerial.setCallback(USART_RX_COMPLETE, Line_Receive_CmpltCallback);
  LineSerial.setCallback(USART_RX_OVERRUN, Line_Receive_OvrunCallback);
  
  PCSerial.begin(115200);
}

void loop(void)
{
  static uint8_t packet[4];
  static uint8_t header[2] = {'a', 'b'};

	if(is_line_received == true) {
    if(checkPacket(packet, 2) == true) {
      PCSerial.printf("OK packet ");
    } else {
      PCSerial.printf("NG packet ");
    }
    PCSerial.printf("header:%u data1:%u data2:%u checkSum:%u\n", packet[0], packet[1], packet[2], packet[3]);

		is_line_request = is_line_received = is_line_ovrun = false;
	} else if(is_line_request == false) {
		LineSerial.receivePacketIT(packet, 4, header, 2);
	  is_line_request = true;
	}
}

void Line_Receive_CmpltCallback(void)
{
  is_line_received  = true;
  is_line_ovrun     = false;
}

void Line_Receive_OvrunCallback(void)
{
  is_line_received  = true;
  is_line_ovrun     = true;
}