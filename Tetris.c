// SpaceInvaders.c
// Runs on TM4C123
// Jonathan Valvano and Daniel Valvano
// This is a starter project for the EE319K Lab 10

// Last Modified: 8/24/2022
// http://www.spaceinvaders.de/
// sounds at http://www.classicgaming.cc/classics/spaceinvaders/sounds.php
// http://www.classicgaming.cc/classics/spaceinvaders/playguide.php

// ******* Possible Hardware I/O connections*******************
// Slide pot pin 1 connected to ground
// Slide pot pin 2 connected to PD2/AIN5
// Slide pot pin 3 connected to +3.3V
// buttons connected to PE0-PE3
// 32*R resistor DAC bit 0 on PB0 (least significant bit)
// 16*R resistor DAC bit 1 on PB1
// 8*R resistor DAC bit 2 on PB2
// 4*R resistor DAC bit 3 on PB3
// 2*R resistor DAC bit 4 on PB4
// 1*R resistor DAC bit 5 on PB5 (most significant bit)
// LED on PD1
// LED on PD0


#include <stdint.h>
#include "../inc/tm4c123gh6pm.h"
#include "../inc/ST7735.h"
#include "Random.h"
#include "TExaS.h"
#include "../inc/ADC.h"
#include "Images.h"
#include "Sound.h"
#include "Timer1.h"
#include "grid.h"
#include "Button.h"
#include "Tetris.h"
#include "../inc/DAC.h"
#include "../inc/StringConversion.h"

volatile int32_t lang_cond = 0;
volatile int32_t ADC_cond;
volatile int32_t butt_rotate_cond = 0;
volatile int32_t score = 0;
char emp_array[13] = {0,0,0,0,0,0,0,0,0,0,0,0,0};

void DisableInterrupts(void); // Disable interrupts
void EnableInterrupts(void);  // Enable interrupts
void Delay100ms(uint32_t count); // time delay in 0.1 seconds

typedef enum {English, Spanish, Portuguese, French} Language_t;
Language_t myLanguage=English;
typedef enum {HELLO, GOODBYE, LANGUAGE, LANGPROMPT} phrase_t;
const char Hello_English[] ="Hello";
const char Hello_Spanish[] ="\xADHola!";
const char Hello_Portuguese[] = "Ol\xA0";
const char Hello_French[] ="Bonjour";
const char Goodbye_English[]="Goodbye";
const char Goodbye_Spanish[]="Adi\xA2s";
const char Goodbye_Portuguese[] = "Tchau";
const char Goodbye_French[] = "Au revoir";
const char Language_English[]="English";
const char Language_Spanish[]="Espa\xA4ol";
const char Language_Portuguese[]="Portugu\x88s";
const char Language_French[]="Fran\x87" "ais";
const char Lang_prompt_eng[] = "Select a language to        start";
const char filler1[] = " ";
const char filler2[] = " ";
const char Lang_prompt_fr[] = "   S\x82lectionnez une \xD" "        langue";
const char *Phrases[4][4]={
  {Hello_English,Hello_Spanish,Hello_Portuguese,Hello_French},
  {Goodbye_English,Goodbye_Spanish,Goodbye_Portuguese,Goodbye_French},
  {Language_English,Language_Spanish,Language_Portuguese,Language_French},
    {Lang_prompt_eng, filler1, filler2, Lang_prompt_fr}
};


//sprite_t block_lib[19] = {
//    {"S_I_1", S_I_1, S_I_2}//, 8, 32, S_I_2, I_1},
//    {"S_I_2", S_I_2, S_I_1}//, 32, 8, S_I_1, I_2},
//    {"S_L1_1", S_L1_1, S_L1_2}//, 24, 16, S_L1_2, L1_1},
//    {"S_L1_2", S_L1_2, S_L1_3}//, 16, 24, S_L1_3, L1_2},
//    {"S_L1_3", S_L1_3, S_L1_4}//, 24, 16, S_L1_4, L1_3},
//    {"S_L1_4", S_L1_4, S_L1_1}//, 16, 24, S_L1_1, L1_4},
//    {"S_L2_1", S_L2_1, S_L2_2}//, 24, 16, S_L2_2, L2_1},
//    {"S_L2_2", S_L2_2, S_L2_3}//, 16, 24, S_L2_3, L2_2},
//    {"S_L2_3", S_L2_3, S_L2_4}//, 24, 16, S_L2_4, L2_3},
//    {"S_L2_4", S_L2_4, S_L2_1}//, 16, 24, S_L2_1, L2_4},
//    {"S_S1_1", S_S1_1, S_S1_2}//, 24, 16, S_S1_2, S1_1},
//    {"S_S1_2", S_S1_2, S_S1_1}//, 16, 24, S_S1_1, S1_2},
//    {"S_S2_1", S_S2_1, S_S2_2}//, 24, 16, S_S2_2, S2_1},
//    {"S_S2_2", S_S2_2, S_S2_1}//, 16, 24, S_S2_1, S2_2},
//    {"S_Square", S_Square, S_Square}//, 16, 16, S_Square, Square},
//    {"S_T_1", S_T_1, S_T_2}//, 24, 16, S_T_2, T_1},
//    {"S_T_2", S_T_2, S_T_3}//, 16, 24, S_T_3, T_2},
//    {"S_T_3", S_T_3, S_T_4}//, 24, 16, S_T_4, T_3},
//    {"S_T_4", S_T_4, S_T_1}//, 16, 24, S_T_1, T_4},
//};
struct sprite{
    char name[8];
  //const uint16_t *bmp; // ptr to image
    const unsigned short *bmp;
  uint32_t width;
  uint32_t height;
  uint32_t current;
    uint32_t next;
    //const uint16_t *color_arr[8]; // = {I_B, L1_B, L2_B, S1_B, S2_B, Square_B, T_B, Null_B};
    uint16_t color_idx;
};
typedef const struct sprite sprite_t;
#define S_I_1 0
#define S_I_2 1
#define S_L1_1 2
#define S_L1_2 3
#define S_L1_3 4
#define S_L1_4 5
#define S_L2_1 6
#define S_L2_2 7
#define S_L2_3 8
#define S_L2_4 9
#define S_S1_1 10
#define S_S1_2 11
#define S_S2_1 12
#define S_S2_2 13
#define S_Square 14
#define S_T_1 15
#define S_T_2 16
#define S_T_3 17
#define S_T_4 18
sprite_t block_lib[19] = {
    {"S_I_1", I_1_T, 32, 32, S_I_1, S_I_2, 9},
    {"S_I_2", I_2_T, 32, 32, S_I_2, S_I_1, 9},
    {"S_L1_1", L1_1_T, 32, 32, S_L1_1, S_L1_2, 2},
    {"S_L1_2", L1_2_T, 32, 32, S_L1_2, S_L1_3, 2},
    {"S_L1_3", L1_3_T, 32, 32, S_L1_3, S_L1_4, 2},
    {"S_L1_4", L1_4_T, 32, 32, S_L1_4, S_L1_1, 2},
    {"S_L2_1", L2_1_T, 32, 32, S_L2_1, S_L2_2, 3},
    {"S_L2_2", L2_2_T, 32, 32, S_L2_2, S_L2_3, 3},
    {"S_L2_3", L2_3_T, 32, 32, S_L2_3, S_L2_4, 3},
    {"S_L2_4", L2_4_T, 32, 32, S_L2_4, S_L2_1, 3},
    {"S_S1_1", S1_1_T, 32, 32, S_S1_1, S_S1_2, 4},
    {"S_S1_2", S1_2_T, 32, 32, S_S1_2, S_S1_1, 4},
    {"S_S2_1", S2_1_T, 32, 32, S_S2_1, S_S2_2, 5},
    {"S_S2_2", S2_2_T, 32, 32, S_S2_2, S_S2_1, 5},
    {"S_Square", Square_T, 32, 32, S_Square, S_Square, 6},
    {"S_T_1", T_1_T, 32, 32, S_T_1, S_T_2, 7},
    {"S_T_2", T_2_T, 32, 32, S_T_2, S_T_3, 7},
    {"S_T_3", T_3_T, 32, 32, S_T_3, S_T_4, 7},
    {"S_T_4", T_4_T, 32, 32, S_T_4, S_T_1, 7}
};
volatile uint16_t S;
volatile uint16_t random;

volatile uint16_t sprX = 88; // sprite x pos
volatile uint16_t sprY = 123; // sprite y pos, 11

volatile uint8_t flag;

volatile uint8_t reward_flag;
volatile uint8_t rows_cleared[] = {0};
volatile uint8_t newblock_flag;


volatile uint16_t grid[15][10];

volatile uint16_t i = 0; //idx rows
volatile uint16_t j = 0; //idx cols
volatile uint16_t k = 0; //idx rows_cleared

//void grid_update(void){ //need separate erase fn?
//    uint16_t xgrid;
//    uint16_t ygrid;
//    for (i=0; i<16; i++) {
//        for (j=0; j<10; j++) {
//            xgrid = (sprX - 16) / 8;
//            ygrid = (sprY - 3) / 8;
//            grid[xgrid][ygrid] = 1;
//}
//        }
//        }

void sprX_slide_update(void){
    if (ADC_cond == 0){
        sprX = 24;
    }
    if (ADC_cond == 1){
        sprX = 32;
    }
    if (ADC_cond == 2){
        sprX = 40;
    }
    if (ADC_cond == 3){
        sprX = 48;
    }
    if (ADC_cond == 4){
        sprX = 56;
    }
    if (ADC_cond == 5){
        sprX = 64;
    }
    if (ADC_cond == 6){
        sprX = 72;
    }
    if (ADC_cond == 7){
        sprX = 80;
    }
    if (ADC_cond == 8){
        sprX = 88;
    }
    if (ADC_cond == 9){
        sprX = 96;
    }
}


uint16_t gridpxconvertX(void){
    // converts starting sprite coordinate to grid coordinate
    uint16_t xgrid;
    xgrid = ((sprX - 16) / 8) + 2;
    return xgrid;
}

uint16_t gridpxconvertY(void){
    // converts starting sprite coordinate to grid coordinate
    uint16_t ygrid;
    ygrid = ((sprY - 3) / 8) - 1; // - 1 for 0 idx
    return ygrid;
}


const uint16_t *color_arr[9] = {Null_B, Null_B, L1_B, L2_B, S1_B, S2_B, Square_B, T_B, I_B};
// contains ptrs to single block images, used to recreate bckgrd
// light blue, orange, dark blue, red, green, yellow, purple, null

// build background info, color in row and col location
// using grid counter info??



volatile uint16_t ridx = 3;
void build_background(void) { // output should be ptr to new bckgrd img to plug into DrawBitMap
    // build placement grid w color info
    uint16_t xgrid = gridpxconvertX();
    uint16_t ygrid = gridpxconvertY();
    ygrid -= 3;
    uint16_t block_grid[4][4] = {{0,0,0,0}, {0,0,0,0}, {0,0,0,0}, {0,0,0,0}};
    uint16_t pxl = 0; 
    // build placement matrix for tetromino
        uint16_t r;
        uint16_t c;
        ridx = 3;
    for (r = 0; r < 4; r++) { // cycles rows
            for (c = 0; c < 4; c++) { //cycles col in row
                    if (block_lib[S].bmp[pxl] == 0x0001) {
                        block_grid[ridx][c] = 0; // color_arr[0] is null block ptr
                    }
                    else {
                        block_grid[ridx][c] = block_lib[S].color_idx; 
                    }
                    pxl += 8;
                }
             ridx--;
            pxl += 224; //(img width = 32 * 7)
            }
        //}
            for (r = 0; r < 4; r++) {
                for (c = 0; c < 4; c++) {
                     if (block_grid[r][c] != 0x0001) {
                    grid[ygrid][xgrid] = block_grid[r][c];
                     }
                    xgrid += 1;
                }
                ygrid += 1;
                xgrid -= 4;
            }
         }

void grid_place(void){
    uint16_t xgrid = gridpxconvertX();
    uint16_t ygrid = gridpxconvertY();
    ygrid -= 3;
//    uint16_t block_grid[((block_lib[S].height)/8)][((block_lib[S].width)/8)];
    uint16_t block_grid[4][4] = {{0,0,0,0}, {0,0,0,0}, {0,0,0,0}, {0,0,0,0}};
    uint16_t pxl = 0; // idx to access img
    //for (int a = 0; a < (sizeof(block_lib[S].bmp)/64); a++) { // cycles total blocks (array)
    // build placement matrix for tetromino  
        uint16_t r;
        uint16_t c;
        ridx = 3;
    for (r = 0; r < 4; r++) { // cycles rows
            for (c = 0; c < 4; c++) { //cycles col in row
                    if (block_lib[S].bmp[pxl] == 0x0001) {
                        block_grid[ridx][c] = 0;
                    }
                    else {
                        block_grid[ridx][c] = 1;
                    }
                    pxl += 8;
                }
             ridx--;
            pxl += 224; //(img width = 32 * 7)
            }

            for (uint16_t r = 0; r < 4; r++) {
                for (uint16_t c = 0; c < 4; c++) {
                     if (block_grid[r][c] == 1) {
                    grid[ygrid][xgrid] = block_grid[r][c];
                     }
                    xgrid += 1;
                }
                ygrid += 1;
                xgrid -= 4;
            }
    }
        
void grid_erase(void){
    uint16_t xgrid = gridpxconvertX();
    uint16_t ygrid = gridpxconvertY();
    ygrid -= 3;
    uint16_t block_grid[4][4]= {{0,0,0,0}, {0,0,0,0}, {0,0,0,0}, {0,0,0,0}};
    uint16_t pxl = 0; // idx to access img
    // build placement matrix for tetromino 
        uint16_t r;
        uint16_t c;
        ridx = 3;
    for (int r = 0; r < 4; r++) { // cycles rows
            for (int c = 0; c < 4; c++) { //cycles col in row
                    if (block_lib[S].bmp[pxl] == 0x0001) {
                        block_grid[ridx][c] = 0;
                    }
                    else {
                        block_grid[ridx][c] = 1;
                    }
                    pxl += 8;
                }
                    ridx--;
            pxl += 224;
            }
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 4; c++) {
                    if (block_grid[r][c] == 1) {
                    grid[ygrid][xgrid] = 0;
                                }
                            xgrid += 1;
                }
                            ygrid += 1;
                xgrid -= 4;
                        }
                // else do nothing, avoid erasing previously set
                
            
    }        

    
void block_rotate(void){
    if (butt_rotate_cond == 1){
        butt_rotate_cond = 0;
        S = block_lib[S].next;
        grid_erase();
            block_grid_erase();
            grid_place();
            block_grid_place();
    }
    }    
    
void output_bckgrd(void) {
    // for each ele in grid, output single block sprite and update sprx, spry accordingly
    uint16_t xgrid = 0; // cols
    uint16_t ygrid = 14; // rows
    uint16_t bx = 24;
    uint16_t by = 123; // gameboard bckgrd coordinates
    uint16_t r;
    uint16_t c;
    ridx = 14;
		uint16_t blk;
		uint16_t *block;
    for (r = 0; r < 15; r++) { // cycles rows
       for (c = 0; c < 10; c++) { //cycles col in row
           // block = color_arr[(grid[ridx][xgrid])];
            //ST7735_DrawBitmap(bx, by, color_arr[(grid[ridx][xgrid])], 8, 8);
            bx += 8;
            xgrid++;
    // DrawBitmap();
        }
        ygrid--;
        xgrid -= 10;
        by -= 8;
        bx = 24;
        ridx--;
    }
}

void block_grid_place(void) {
    ST7735_DrawBitmap(sprX, sprY, block_lib[S].bmp, 32, 32);
}

void block_grid_erase(void) {
    // fill screen black
    ST7735_FillScreen(0x0000);            // set screen to black
    ST7735_DrawBitmap(5,153, Background_3_1, 28,150);    
  ST7735_DrawBitmap(33,153, Background_3_2, 90,150);// red lines
    // draw sprite
    ST7735_DrawBitmap(sprX, sprY, block_lib[S].bmp, 32, 32);
    build_background();
    // draw bckgrd
    ST7735_DrawBitmap(5,153, Background_3_1, 28,150);    
  ST7735_DrawBitmap(33,153, Background_3_2, 90,150);
    output_bckgrd();

}

int nbchecker(void) {
    if (newblock_flag == 1) {
    newblock_flag = 0;
    S = block_lib[random].current; // fsm idx
    sprY = 32;
    build_background();
    
    return 1;
    }
    return 0;
}

void block_out(void){
    
    block_rotate();
   sprX_slide_update();
     grid_erase();
   block_grid_erase();
     int f = nbchecker();
     if (f == 0) {
     sprY += 8;
   grid_place();
   block_grid_place();
 }
   grid_check();
}


uint32_t Convert(uint32_t input){
  uint32_t y = (((4037 * input) + 1241700) / 10000);
  return y;
}
//void ConvertToImage (const int** preimage, int h, int w){
//    uint32_t multiple = 8;
//    int height = h * multiple;
//    int width = w * multiple;
//    int** image = new int [height][width];
//    for (int r = 0; r < h; r++){
//        for (int c = 0; c < w; w++){
//            for (int rr = 0; rr < multiple; rr++){
//                for (int cc = 0; cc < multiple; cc++){
//                    if (preimage[r][c] == 0){
//                        image[r*multiple+rr][c*multiple+rr] = 0;
//                    }
//                    else {
//                        image[r*multiple+rr][c*multiple+rr] = color[preimage[r][c]][rr][cc]
//            }
//        }
//    }
//}
//}
//}

//void processImage (const int** preimage, int rotate, int row, int col, int o_width, int o_height){
//    int height;
//    int width;
//    int **rotated_img;
//    if ((rotate = 0) || (rotate = 2)){
//        height = o_height;
//        width = o_width;
//        }
//        else if ((rotate = 1) || (rotate = 3)){
//            height = o_width;
//            width = o_height;
//        }
//            //int new []= (height + 1)(width + 2);
//        // create new array with null exterior, adding to top and either side
//     //int **new[height + 1][width + 2];
//     int new [height + 1] [width + 2], *ptr_row[height + 1], element; //create empty array for which new image will be build
//        element = (int*)ptr_row;
//        rotated_img = new;
//        //copy and rotate
//        for (int r = 1; r < height; r++){
//            for (int c = 1; c < row - 1; c++){
//                if (r == 0){
//                }
//                if (r == 1){
//                    rotated_img[r][c] = preimage[(col - 1) - c][r];

//                }
//                if (r == 2){
//                    rotated_img[r][c] = preimage[(row - 1) - r] [(col - 1) - c];

//                }
//                if (r == 3){
//                    rotated_img[r][c] = preimage[(row - 1) - r][c];
//                }
//            }
//        }
//        for (int r = 0; r < height; r++){
//            for (int c = 0; c < width; c++){
//                if (rotated_img[r][c] == 0){
//                    rotated_img[r][c] = grid [row + r + 1] [col + c - 1];
//                }
//            }
//        }
//        ConvertToImage (rotated_img, height, width);
//}

void title_screen(void){
  DisableInterrupts();
  TExaS_Init(NONE);       // Bus clock is 80 MHz
  Output_Init();
    ST7735_InitR(INITR_REDTAB);
  ST7735_FillScreen(0x0000);            // set screen to black
  uint32_t button_data;
    uint32_t data;
    
    ST7735_DrawBitmap(27, 70, tetris, 75,52);
    ST7735_OutChar(13);
        
    ST7735_SetCursor(1,8);
    ST7735_OutString((char *)Lang_prompt_eng);
    
    ST7735_SetCursor(0,10);
    ST7735_OutString((char *)Lang_prompt_fr);
        
    ST7735_SetCursor(7,13);
    ST7735_OutString((char *)Language_English);
    ST7735_OutChar(13);
        
    ST7735_SetCursor(7,14);
    ST7735_OutString((char *)Language_French);
        button_data = Button_In();
        while(button_data == 0){
            button_data = Button_In();
            data = ADC_In();
            data = Convert(data);
            if (data < 950){
                ST7735_FillRect(0, 138, 128, 8, 0x0000);
                ST7735_SetCursor(7,14);
                ST7735_OutString((char *)Language_French);
                ST7735_FillRect(0, 130, 128, 8, 0xF800);
                ST7735_SetCursor(7,13);
                ST7735_OutString((char *)Language_English);
                ST7735_OutChar(13);
            }
            if (data >= 950){
                ST7735_FillRect(0, 130, 128, 8, 0x0000);
                ST7735_SetCursor(7,13);
                ST7735_OutString((char *)Language_English);
                ST7735_OutChar(13);
                ST7735_FillRect(0, 139, 128, 8, 0xF800);
                ST7735_SetCursor(7,14);
                ST7735_OutString((char *)Language_French);
            }
            if (button_data != 0){
                break;
            }
        }
        if (data < 950){
            lang_cond = 0;
        }
        if (data >= 950){
            lang_cond = 3;
        }
EnableInterrupts();    
 }
void game_over_screen(void){
    DisableInterrupts();
 if (lang_cond == 0){
     ST7735_DrawBitmap(5, 153, gameovereng_1, 59, 150);
     ST7735_DrawBitmap(64, 153, gameovereng_2, 59, 150);
     Dec2String(score, emp_array);
     ST7735_SetCursor(7,9);
     ST7735_OutString(emp_array);
    
 }
 if (lang_cond == 3){
     ST7735_DrawBitmap(5, 153, gameoverfr_1, 59, 150);
     ST7735_DrawBitmap(63, 153, gameoverfr_2, 59, 150);
     Dec2String(score, emp_array);
     ST7735_SetCursor(7,9);
     ST7735_OutString(emp_array);
 }
 for (int a=0; a < 160000000; a++){
     }
 for (int b=0; b < 160000000; b++){
     }
 for (int c=0; c < 160000000; c++){
     }
 for (int d=0; d < 160000000; d++){
     }
 for (int e=0; e < 160000000; e++){
     }
 EnableInterrupts();
 main();
 
}


void Timer1A_Handler(void){ // can be used to perform tasks in background
  TIMER1_ICR_R = TIMER_ICR_TATOCINT;// acknowledge TIMER1A timeout
   // execute user task
}
void PortF_Init(void){
  volatile int delay;
  SYSCTL_RCGCGPIO_R |= 0x20;
  delay = SYSCTL_RCGCGPIO_R;
  GPIO_PORTF_DIR_R |= 0x0E;
  GPIO_PORTF_DEN_R |= 0x0E;
}

void SysTick_Init(void) {
    NVIC_ST_CTRL_R = 0;
    //NVIC_ST_RELOAD_R = 0x00FFFFFF; //max reload value
    NVIC_ST_RELOAD_R = 0x7A1200;
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R = 7;
}


void SysTick_Handler(void){
    GPIO_PORTF_DATA_R ^= 0x02;
    flag = 1;
}


int main1(void){
  DisableInterrupts();
  TExaS_Init(NONE);       // Bus clock is 80 MHz
  Random_Init(1);
    SysTick_Init();
    PortF_Init();
    DAC_Init();

  Output_Init();
    ST7735_InitR(INITR_REDTAB);
  ST7735_FillScreen(0x0000);            // set screen to black
    Sound_reward();
    
//    while(1){
//    // check semaphore
//        while (flag == 1){
//            flag = 0;
//                ST7735_FillScreen(0x0000);
//                ST7735_DrawBitmap(sprX, sprY, T_4, 16,24);
//                sprY = sprY + 8;
//         }
    // periodic falling
    ST7735_DrawBitmap(27, 80, tetris, 75,52);
}
    

int main(void){
  DisableInterrupts();
  TExaS_Init(NONE);       // Bus clock is 80 MHz
  Random_Init(NVIC_ST_CURRENT_R);
  SysTick_Init();
  PortF_Init();
  DAC_Init();
    Button_Init();
    Sound_Init();
    ADC_Init();
  Output_Init();
  ST7735_InitR(INITR_REDTAB);
    uint32_t random = (Random32()>>16)%19;
    S = block_lib[random].current; // fsm idx
  //S = block_lib[S_T_4].current; // fsm idx
  title_screen();
  ST7735_FillScreen(0x0000);            // set screen to black
  //Sound_reward();
  ST7735_DrawBitmap(5,153, Background_3_1, 28,150);    
  ST7735_DrawBitmap(33,153, Background_3_2, 90,150);
    sprX = 32; //change later acc to row size
    sprY = 35;
    uint32_t data;
    //T_4_make();
    //T_4_erase();
//    ST7735_DrawBitmap(sprX, sprY, block_lib[S].bmp, block_lib[S].width, block_lib[S].height);
//    sprX -= 8;
//    ST7735_DrawBitmap(sprX, sprY, block_lib[S_I_1].bmp, block_lib[S_I_1].width, block_lib[S_I_1].height);
//    sprY = sprY - 32;
//    ST7735_DrawBitmap(sprX, sprY, block_lib[S_I_1].bmp, block_lib[S_I_1].width, block_lib[S_I_1].height);
//    sprY = sprY - 32;
//    ST7735_DrawBitmap(sprX, sprY, block_lib[S_I_1].bmp, block_lib[S_I_1].width, block_lib[S_I_1].height);
//    sprY = sprY - 32;
//    ST7735_DrawBitmap(sprX, sprY, block_lib[S_I_1].bmp, block_lib[S_I_1].width, block_lib[S_I_1].height);
//    sprX = 24;
//    sprY = 35;
//    S = block_lib[S_I_1].current;
//  //ST7735_DrawBitmap(24,35, I_1_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    
//    sprY = 35;
//    sprX = 32;
//    S = block_lib[S_L1_1].current;
//    //ST7735_DrawBitmap(32,35, L1_1_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    
//    sprX =56;
//    S = block_lib[S_L2_1].current;
//    //ST7735_DrawBitmap(56,35, L2_1_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    
//    sprX = 80;
//    
//    S = block_lib[S_S1_1].current;
//    //ST7735_DrawBitmap(80,35, S1_1_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    
//    sprX = 24;
//    sprY = 67;
//    S = S_S2_1;
//    //ST7735_DrawBitmap(24,67, S2_1_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    
//    sprX = 48;
//    S = S_Square;
//    //ST7735_DrawBitmap(48,67, Square_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    
//    sprX = 64;
//    S = S_T_1;
//    //ST7735_DrawBitmap(64,67, T_1_T, block_lib[S].width, block_lib[S].height);
//    build_background();
//    //grid_place();
//    output_bckgrd();
//    
//    sprX = 104;
//    S = block_lib[S_I_1].current;
//  ST7735_DrawBitmap(104,sprY, I_1_T, block_lib[S].width, block_lib[S].height);
//    build_background(); // figure out yth not building in grid

//----rotate block----
//    ST7735_DrawBitmap(24,117, block_lib[S].bmp, block_lib[S].width, block_lib[S].height);
//    S = block_lib[S].next;
//    Delay100ms(1);
//    ST7735_FillRect(24, 85, 8, 32, 0x0000);
//    ST7735_DrawBitmap(24,117, block_lib[S].bmp, block_lib[S].width, block_lib[S].height);
    
        
    while(1){
    // check semaphore
        while (flag == 1){ //systick flag, falling
            flag = 0;
             //if (sprY < 118){
              //last_sprY = last_sprY - block_lib[S].height - 1; // idk if need 1 pixel offset
                //ST7735_FillRect(last_sprX, last_sprY, block_lib[S].width, block_lib[S].height, 0x0000); // need to str prev coordinates
              //ST7735_DrawBitmap(sprX, sprY, T_4, block_lib[S].width, block_lib[S].height);
             block_out();
         }}
                 
                        //grid_update();
             // DrawBitmap draws from bottom left corner but FillRect draws from top left
                //ST7735_DrawBitmap(sprX, sprY, block_lib[S].bmp, block_lib[S].width, block_lib[S].height);
             //last_sprX = sprX;
             //last_sprY = sprY;
             //rotate
         //}
            // else {
                 //newblock_flag = 1;
            // }
     //}
       
    /*---clear row---
    uint16_t k = 1;
    k = 117 - k;
    ST7735_FillRect(24, k, 80, 8, 0x0000); */
       
    //ST7735_FillRect(24, 20, 80, 8, 0xFFFF);  // clear row
    
    /* ---falling sprite basic---
    while(1){
    // check semaphore
        while (flag == 1){
            flag = 0;
                ST7735_FillScreen(0x0000);
                ST7735_DrawBitmap(sprX, sprY, T_4, 16,24);
                        sprY += 8;
                }
    // periodic falling
    //ST7735_DrawBitmap(80, 30, SmallEnemy10pointA, 24,15);
}
    */
        
    
uint32_t button_data = Button_In();
        if (button_data != 0) {
            // rotate pe3
            uint32_t masked = button_data & 0x00000001;
            if (masked > 0) {
                Button_Rotate();//rotate fn
            }
           
            masked = button_data & 0x00000002;
            if (masked > 0) {
                Button_Speed();// speed pe2
            }
           
            masked = button_data & 0x00000003;
            if (masked > 0) {
                Button_Drop();// drop pe1
            }
           
            masked = button_data & 0x00000004;
            if (masked > 0) {
                               Button_Quit();   // pause pe0
            }
        }
                data = ADC_In();
                data = Convert(data);
                //124-290, 290-455, 455-620, 620-785, 785-950, 950-1115, 1115-1280, 1280-1446, 1446-1610, 1610-1776
                if (data < 290){
                    ADC_cond = 0;
                }
                if ((data >= 290) && (data < 455)){
                    ADC_cond = 1;
                }
                if ((data >= 455) && (data < 620)){
                    ADC_cond = 2;
                }
                if ((data >= 620) && (data < 785)){
                    ADC_cond = 3;
                }
                if ((data >= 785) && (data < 950)){
                    ADC_cond = 4;
                }
                if ((data >= 950) && (data < 1115)){
                    ADC_cond = 5;
                }
                if ((data >= 1115) && (data < 1280)){
                    ADC_cond = 6;
                }
                if ((data >= 1280) && (data < 1446)){
                    ADC_cond = 7;
                }
                if ((data >= 1446) && (data < 1610)){
                    ADC_cond = 8;
                }
                if ((data >= 1610) && (data <= 1800)){
                    ADC_cond = 9;
                }
}
    



int main2(void){
  DisableInterrupts();
  TExaS_Init(NONE);       // Bus clock is 80 MHz
  Random_Init(1);

  Output_Init();
    ST7735_InitR(INITR_REDTAB);
  ST7735_FillScreen(0x0000);            // set screen to black
 
  Delay100ms(10);              // delay 5 sec at 80 MHz

  ST7735_FillScreen(0x0000);   // set screen to black
  ST7735_SetCursor(1, 1);
  ST7735_OutString("GAME OVER");
  ST7735_SetCursor(1, 2);
  ST7735_OutString("Nice try,");
  ST7735_SetCursor(1, 3);
  ST7735_OutString("Earthling!");
  ST7735_SetCursor(2, 4);
  ST7735_OutUDec(1234);
  while(1){
  }

}


// You can't use this timer, it is here for starter code only
// you must use interrupts to perform delays
void Delay100ms(uint32_t count){uint32_t volatile time;
  while(count>0){
    time = 727240;  // 0.1sec at 80 MHz
    while(time){
      time--;
    }
    count--;
  }
}



int main4(void){
    DisableInterrupts();
  TExaS_Init(NONE);       // Bus clock is 80 MHz
  Random_Init(1);
    SysTick_Init();
    PortF_Init();
    DAC_Init();
    grid_init();

  Output_Init();
    ST7735_InitR(INITR_REDTAB);
  ST7735_FillScreen(0x0000);            // set screen to black
    //Sound_reward();
    
    while(1){ // change while condition?
    // check semaphore
        //while (reward_flag == 1){
           // reward_flag = 0;
             // reward f

    while(1){
  }
}
}
int maintet(void){
    // inits
    DisableInterrupts();
  TExaS_Init(NONE);       // Bus clock is 80 MHz
  Random_Init(1);
    SysTick_Init();
    PortF_Init();
    DAC_Init();
    Button_Init();
    LaunchPad_Init();
  Output_Init();
    ST7735_InitR(INITR_REDTAB);
    
}
//}

//volatile uint8_t reward_flag;
//volatile uint8_t rows_cleared[] = {0};
//volatile uint8_t newblock_flag;


//volatile uint16_t grid[15][10];

//volatile uint16_t i = 0; //idx rows
//volatile uint16_t j = 0; //idx cols
//volatile uint16_t k = 0; //idx rows_cleared

void grid_init(void) {
    for (i=0; i<15; i++) {
        for (j=0; j<10; j++) {
            grid[i][j] = 0;
        }
}
}

void grid_check(void){
    int32_t j_collect = 0;
    int32_t array[] = {0,0,0,0,0,0,0,0,0,0,-1};
    uint32_t row_block_ct = 0;
    uint32_t xgrid = gridpxconvertX();
    uint32_t ygrid = gridpxconvertY();
    uint32_t art = 0;
    uint32_t block_below;
    
        if (sprY >= 123) {
            newblock_flag = 1;
        }
            // new block
            // rebuild bckgrd
        
    
        for (uint32_t j = 0; j < 10; j++){
        if (grid[ygrid][j] == 1){
        array[art] = j;
        art++;
        }
    }
    for (uint32_t k = 0; k < (art+1); k++){
        block_below = grid[(ygrid+1)][array[k]];
        if (block_below == 1){
            newblock_flag = 1;
            break;
        }
    }
    for (i = 0; i < 15; i++){
        for (j = 0; j < 10; j++){
            if (grid[i][j] == 1){
                j_collect++;
            }
        }
        if (j_collect == 10){
            reward();
        }
    }
}



void grid_check1(void) {
    uint8_t reward_bool = 1;
    for (i=0; i<15; i++) {
        for (j=0; j<10; j++) {
            // check for full row
            if (grid[i][j] == 0){
                reward_bool = 0;
                rows_cleared[k] = i; //saves row that needs to be cleared for reward fn in main
                k++;
            }
            if ((j==9) && (reward_bool == 1)) {
                reward_flag = 1;
            }
            // check if block touches another
            if ((grid[i][j] == 1) && (grid[i][j-1] == 1)) { // if block placement is directly above another set block
                newblock_flag = 1;
            }
        }
}
        for (i=0; i<16; i++) {
        //for (j=0; j<10; j++) {
            //UART1_OutString(grid);
        //}
    }
}

//void grid_update(void){
//    uint16_t xgrid;
//    uint16_t ygrid;
//    for (i=0; i<16; i++) {
//        for (j=0; j<10; j++) {
//            xgrid = (sprX - 16) / 8;
//            ygrid = (sprY - 16) / 8;
//            grid[xgrid][ygrid] = 1;
//}
//        }}

void reward(void){ //EDIT
    uint8_t len = k;
    for (k=0; k < len; k++) {
    // clear row at i
        k = 117 - k; // offset from display edge to game grid, bottom up
        ST7735_FillRect(24, k, 80, 8, 0x0000);
    // move all other blocks down a block
        
    // sound
        Sound_reward();
            score += 100;
        
    }
}

// block_grid_place -- output to LCD
// block_grid_erase -- erase from LCD
// when block set -- redraw sprite, THEN draw bckgrd over it
// new block fn






