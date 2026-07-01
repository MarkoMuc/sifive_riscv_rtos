// include the header file for the GPIO HAL
#include "hal_gpio.h"
#include "hal_uart.h"

// This function should be reentrat as it is called by several threads
void primitivedelay(unsigned int delay) {
  while (delay > 0) {
    __asm__ volatile("nop ;"
                     "nop");
    delay--;
  }
}
GPIO_TypeDef *GPIO = GPIO_BASE_ADDRESS;

int main() {
  GPIO_InitTypeDef cfg = {0};
  cfg.Mode = GPIO_MODE_OUTPUT;
  cfg.Pin = LED_BLUE_PIN | LED_RED_PIN | LED_GREEN_PIN;
  HAL_GPIO_Init(GPIO, &cfg);

  UART_InitTypeDef cfg_uart = {
      .BaudRate = UART_BAUD_115200,
      .Mode = UART_MODE_TX,
      .StopBits = UART_STOPBITS_1,
  };

  HAL_UART_Init(UART0, &cfg_uart);
  char RED_STR[] = "RED ON !\r\n";
  char GREEN_STR[] = "GREEN ON !\r\n";
  char BLUE_STR[] = "BLUE ON !\r\n";

  while (1) {
    HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIO, LED_RED_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN, GPIO_PIN_SET);
    HAL_UART_Transmit(UART0, RED_STR, sizeof(RED_STR) - 1);
    primitivedelay(500000);

    HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIO, LED_RED_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN, GPIO_PIN_SET);
    HAL_UART_Transmit(UART0, GREEN_STR, sizeof(GREEN_STR) - 1);
    primitivedelay(500000);

    HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIO, LED_RED_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIO, LED_GREEN_PIN, GPIO_PIN_RESET);
    HAL_UART_Transmit(UART0, BLUE_STR, sizeof(BLUE_STR) - 1);
    primitivedelay(500000);
  }

  return 0;
}
