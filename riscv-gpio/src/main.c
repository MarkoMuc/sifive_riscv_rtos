// include the header file for the GPIO HAL
#include "hal_gpio.h"


// This function should be reentrat as it is called by several threads
void primitivedelay(unsigned int delay){
	while(delay>0){
		__asm__ volatile ( "nop ;"
				           "nop");
		delay--;
	}
}


int main() {
	// Step 1: Define settings for the GPIO pins using the GPIO_InitTypeDef structure
	GPIO_InitTypeDef cfg = {0};
	cfg.Mode = GPIO_MODE_OUTPUT;
	cfg.Pin = LED_BLUE_PIN | LED_RED_PIN | LED_GREEN_PIN;

	// Step 2: Set up pointer to GPIO device
	GPIO_TypeDef *gpio = GPIO_BASE_ADDRESS;
	// Step 3: Initialize GPIO device with configuration
	HAL_GPIO_Init(gpio, &cfg);

    // Step 4: Toggle the state of the LEDs in a loop with a delay, pattern should be: R -> G -> B -> R -> G -> B ...
    //        - Use the HAL_GPIO_WritePin function to set the state of each LED pin, 
    //                  for example: HAL_GPIO_WritePin(GPIO, LED_BLUE_PIN, GPIO_PIN_RESET) to turns on the blue LED
    //         - Use the primitivedelay function to create a delay between toggling the LEDs primitivedelay(500000)       
	while(1){
		HAL_GPIO_WritePin(gpio, LED_BLUE_PIN, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(gpio, LED_RED_PIN, GPIO_PIN_SET);
		HAL_GPIO_WritePin(gpio, LED_GREEN_PIN, GPIO_PIN_SET);
		primitivedelay(500000);

		HAL_GPIO_WritePin(gpio, LED_BLUE_PIN, GPIO_PIN_SET);
		HAL_GPIO_WritePin(gpio, LED_RED_PIN, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(gpio, LED_GREEN_PIN, GPIO_PIN_SET);
		primitivedelay(500000);
		
		HAL_GPIO_WritePin(gpio, LED_BLUE_PIN, GPIO_PIN_SET);
		HAL_GPIO_WritePin(gpio, LED_RED_PIN, GPIO_PIN_SET);
		HAL_GPIO_WritePin(gpio, LED_GREEN_PIN, GPIO_PIN_RESET);
		primitivedelay(500000);
	}

	return 0;
}

