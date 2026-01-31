#ifndef INC_STM32F446_GPIO_H_
#define INC_STM32F446_GPIO_H_

#include <stm32f446_sys.h>

#define GPIOx_BASE(port)	(AHB1PERIPH_BASE + (port * 0x0400UL))
#define GPIOx(port)			((GPIO_TypeDef*)GPIOx_BASE(port))

#define PORT_NUM(pin)		((pin & 0xF0) >> 4)
#define PIN_NUM(pin)		(pin & 0x0F)

typedef enum
{
	PORTA 	= 0U,
	PORTB,
	PORTC,
	PORTD,
	PORTH 	= 7U
} GPIOPort_t;

typedef enum
{
	MYINPUT = 0b00UL,
	MYOUTPUT,
	OTHER,
	ANALOG
} MyGPIOMode_t;

typedef enum
{
	AF0		= 0U,
	AF1,
	AF2,
	AF3,
	AF4,
	AF5,
	AF6,
	AF7,
	AF8,
	AF9,
	AF10,
	AF11,
	AF12,
	AF13,
	AF14,
	AF15
} GPIOAF_t;

typedef enum
{
	PUSHPULL	= 0U,
	OPENDRAIN
} GPIOOutType_t;

typedef enum
{
	LOWSPEED	= 0U,
	MEDSPEED,
	FASTSPEED,
	HIGHSPEED
} GPIOSpeed_t;

void pinMode(uint8_t pin, MyGPIOMode_t mode);
void pinOutType(uint8_t pin, GPIOOutType_t type);
void pinSpeed(uint8_t pin, GPIOSpeed_t speed);
void AFSelect(uint8_t pin, GPIOAF_t af_num);

void pinWrite(uint8_t pin, bool states);
void portWrite(GPIOPort_t port, uint16_t states);

bool pinRead(uint8_t pin);
uint16_t portRead(GPIOPort_t port);

#endif /* INC_STM32F446_GPIO_H_ */