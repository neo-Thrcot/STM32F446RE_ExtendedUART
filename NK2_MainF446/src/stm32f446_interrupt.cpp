#include <stm32f446_uart.h>

extern USART LineSerial;

#ifdef __cplusplus
extern "C" {
#endif

void USART2_IRQHandler(void)
{
	LineSerial.IRQ_Handler();
}

#ifdef __cplusplus
}
#endif