// tetris.h
// Runs on TM4C123

#ifndef SpaceInvaders_h
#define SpaceInvaders_h
#include <stdint.h>
extern volatile int32_t butt_rotate_cond;
void block_grid_place(void);
void block_grid_erase(void);
void grid_check(void);
void reward(void);
int main(void);


#endif 



