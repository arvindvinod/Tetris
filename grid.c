//// grid.c
//// This file contains functions for tracking block positions on the Tetris grid
//// Used to tell the program when to stop moving a sprite (setting the block down), 
//// determining when player has cleared a row, erasing cleared blocks, etc
//// Diana Hubbard and Arvind Vinod
//// Last Modified: 11/29/2022

//#include <stdint.h>
//#include "../inc/tm4c123gh6pm.h"
////#include "Images.h"
////#include "SpaceInvaders.h"

//volatile uint8_t reward_flag;
//volatile uint8_t rows_cleared[] = {0};
//volatile uint8_t newblock_flag;

//extern volatile uint8_t sprX; // sprite x pos
//extern volatile uint8_t sprY; // sprite y pos
//extern volatile uint8_t last_sprX; // previous sprite x pos
//extern volatile uint8_t last_sprY; // previous sprite y pos

//volatile uint16_t grid[15][10];

//volatile uint16_t i = 0; //idx rows
//volatile uint16_t j = 0; //idx cols
//volatile uint16_t k = 0; //idx rows_cleared

//void grid_init(void) {
//	for (i=0; i<16; i++) {
//		for (j=0; j<10; j++) {
//			grid[i][j] = 0;
//		}
//}
//}

//void grid_check(void) {
//	uint8_t reward_bool = 1;
//	for (i=0; i<16; i++) {
//		for (j=0; j<10; j++) {
//			// check for full row
//			if (grid[i][j] == 0){
//				reward_bool = 0;
//				rows_cleared[k] = i; //saves row that needs to be cleared for reward fn in main
//				k++;
//			}
//			if ((j==9) && (reward_bool == 1)) {
//				reward_flag = 1;
//			}
//			// check if block touches another
//			if ((grid[i][j] == 1) && (grid[i][j-1] == 1)) { // if block placement is directly above another set block 
//				newblock_flag = 1;
//			}
//		}
//}
//		for (i=0; i<16; i++) { 
//		//for (j=0; j<10; j++) {
//			//UART1_OutString(grid);
//		//}
//	}
//}

//void grid_update(void){
//	uint16_t xgrid;
//	uint16_t ygrid;
//	for (i=0; i<16; i++) {
//		for (j=0; j<10; j++) {
//			xgrid = (sprX - 16) / 8;
//			ygrid = (sprY - 16) / 8;
//			grid[xgrid][ygrid] = 1;
//}
//		}}

//void reward(void){
//	uint8_t len = k;
//	for (k=0; k < len; k++) {
//	// clear row at i
//		k = 117 - k; // offset from display edge to game grid, bottom up
//		ST7735_FillRect(24, k, 80, 8, 0x0000);
//	// move all other blocks down a block
//		
//	// sound
//		Sound_reward();
//		
//	