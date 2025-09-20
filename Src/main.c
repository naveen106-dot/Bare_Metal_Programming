#include <stdio.h>
#include <stdint.h>
#include "stm32f4xx.h"


#define GPIOAEN 		(1U<<0)
#define UART2EN 		(1U<<0)
#define SYSD_FREQ 		16000000
#define APB1_CLK        SYSD_FREQ

#define UART_BAUDRATE   115200

#define CR1_TE           (1U<<3)

#define CR1_UE  		(1U<<13)
#define SR_TXE  		(1U<<7)

void uart2_tx_init1();
static uint16_t compute_uart_bd(uint32_t periphclk, uint32_t BaudRate);
static void uart_set_baudrate(USART_TypeDef *USARTx,uint32_t periphclk, uint32_t BaudRate );
void uart2_write(int ch);

int main(){

	uart2_tx_init1();
	while(1){
		uart2_write('Y');

	}
}

void uart2_tx_init1(void){
	RCC->AHB1ENR |= GPIOAEN;
	GPIOA->MODER &= ~(1<<4);
	GPIOA->MODER |= (1<<5);
	GPIOA->AFR[0] |= (1U<<8);
	GPIOA->AFR[0] |= (1U<<9);
	GPIOA->AFR[0] |= (1U<<10);
	GPIOA->AFR[0] &= ~(1U<<11);

	RCC->APB1ENR |= UART2EN;
	uart_set_baudrate(USART2,APB1_CLK,UART_BAUDRATE);
	USART2->CR1 = CR1_TE;

	USART2->CR1 |= CR1_UE;

}

void uart2_write(int ch)
{
	while(!(USART2->SR  & SR_TXE)){}
	/*Make sure the trasmit data reint chgister is empty*/
	USART2->DR = (ch | 0xFF);
}

static void uart_set_baudrate(USART_TypeDef *USARTx,uint32_t periphclk, uint32_t BaudRate)
{
	USARTx->BRR = compute_uart_bd( periphclk,BaudRate);
}
static uint16_t compute_uart_bd(uint32_t periphclk, uint32_t BaudRate)
{
	return ((periphclk+(BaudRate/2U))/BaudRate);
}

