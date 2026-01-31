#ifndef INC_STM32F446_USART_H_
#define INC_STM32F446_USART_H_

#include <string>
#include <sstream>
#include <iomanip>
#include <cstring>
#include <type_traits>
#include <stm32f446_sys.h>
#include <stm32f446_gpio.h>

typedef enum
{
	USART_TX_COMPLETE,
	USART_RX_COMPLETE,
	USART_RX_OVERRUN
} USARTCallbackType_t;

typedef enum
{
	USART_RX_NORMAL_MODE,
	USART_RX_PACKET_MODE
} USARTReceiveMode_t;

class USART
{
	public:
		/*setting*/
		USART(USART_TypeDef* husart);
		USART(USART_TypeDef* husart, uint8_t rx, uint8_t tx);
		SysError_t init(uint32_t baudrate);
		SysError_t init(uint32_t baudrate, uint8_t rx, uint8_t tx);
		void setCallback(USARTCallbackType_t type, CallbackFunc_t func);

		/*transmit*/
		SysError_t __send(uint8_t data);
		SysError_t transmit(uint8_t* buf, uint16_t size, uint32_t timeout);
		SysError_t transmit(const char* str, uint32_t timeout);
		SysError_t transmitIT(uint8_t* buf, uint16_t size);

		/*receive*/
		SysError_t receive(uint8_t* buf, uint16_t size, uint32_t timeout);
		SysError_t receiveIT(uint8_t* buf, uint16_t size);
		SysError_t receivePacket(uint8_t* buf, uint16_t size, uint8_t header, uint32_t timeout);
		SysError_t receivePacket(uint8_t* buf, uint16_t size, const uint8_t* header, uint8_t headerNum, uint32_t timeout);
		SysError_t receivePacketIT(uint8_t* buf, uint16_t size, uint8_t* header, uint8_t headerNum);

		/*string print*/
		SysError_t print(const char* str);
		SysError_t println(const char* str);

		/*alternate handler*/
		void IRQ_Handler(void);

	private:
		USART_TypeDef* 	ch;
		IRQn_Type		USARTx_IRQn;
		uint32_t 		APBxClk;
		uint8_t 		rx_pin, tx_pin;

		/*Transmit interrupt*/
		volatile uint8_t		*txdata_buf;
		volatile uint16_t		txdata_num;
		volatile uint16_t		txdata_cnt;
		volatile SysError_t		tx_states;
		CallbackFunc_t			Transmit_CmpltCallback;

		/*Receive interrupt*/
		USARTReceiveMode_t		rx_mode;
		volatile uint8_t		*rxdata_buf;
		volatile uint16_t		rxdata_num;
		uint8_t					*rxheader;
		uint8_t					rxheader_num;
		volatile uint16_t		rxdata_cnt;
		volatile SysError_t		rx_states;
		CallbackFunc_t			Receive_CmpltCallback;
		CallbackFunc_t			Receive_OvrunCallback;

		/*GPIO config function*/
		void pinInit(void);
};

#endif /* INC_STM32F446_USART_H_ */