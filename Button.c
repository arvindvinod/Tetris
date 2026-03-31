 // Button.c
// This software configures the off-board game buttons
// In the title screen, the buttons are used to select a language
// In-game, the buttons are used to rotate a block, speed the block's descent, completely drop the block, and pause the game

#include <stdint.h>
#include "../inc/tm4c123gh6pm.h"
#include "Tetris.h"
volatile int32_t check = 200000;


// **************Button_Init*********************
// Initialize button inputs on PE3-0
// Input: none 
// Output: none
void Button_Init(void){ 
    volatile uint32_t delay = 100;
    SYSCTL_RCGCGPIO_R |= 0x10;
    delay;
    GPIO_PORTE_DIR_R |= 0xF0;
    GPIO_PORTE_DEN_R |= 0x0F;
}

// **************Button_In*********************
// Input from button inputs on PE3-0
// Input: none 
// Output: 0 to 15 depending on keys
//   0x01 is just Key0, 0x02 is just Key1, 0x04 is just Key2, 0x08 is just Key3
uint32_t Button_In(void){ 
    uint32_t data;
    data = GPIO_PORTE_DATA_R &= 0x0F;
    return data;
  }

//------------LaunchPad_Init------------
// Initialize Switch input and LED output
// Input: none
// Output: none
void LaunchPad_Init(void){
    SYSCTL_RCGCGPIO_R |= 0x20;
    SYSCTL_RCGCGPIO_R &= 0xFFFFFFFF;
    GPIO_PORTF_DIR_R |= 0x02;
    GPIO_PORTF_DEN_R |= 0x02;
}

//------------LaunchPad__Output------------
// Output to LaunchPad LEDs 
// Positive logic hardware and positive logic software
// Input: 0 off, bit0=red,bit1=blue,bit2=green
// Output: none
void LaunchPad_Output(uint8_t data){  // write three outputs bits of PORTF
    if (check <= 0) {
        GPIO_PORTF_DATA_R ^= 0x02;
        check = 2000000;
        }
    check--;
}

void Button_Rotate(void) {
    butt_rotate_cond = 1;// call arvind's rotate function
    // grid update
}

void Button_Speed(void) {
    // change systick reload value for length of button
}

void Button_Drop(void) {
    // animation for fast drop
    // grid update
}

void Button_Quit(void) {
    title_screen();// back to title screen
}


