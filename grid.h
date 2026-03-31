// grid.h
// Runs on TM4C123

#include <stdint.h>


//-----grid_init-----
// coordinate grid init fn (all set to 0)
// Inputs: none
// Outputs: none
void grid_init(void);
    
extern volatile uint8_t reward_flag;
extern volatile uint8_t newblock_flag;



extern volatile uint16_t grid[15][10];


