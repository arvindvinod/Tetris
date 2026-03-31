#ifndef __Button_h
#define __Button_h
#include <stdint.h>

void Button_Init(void);
	uint32_t Button_In(void);
		void LaunchPad_Init(void);
			void LaunchPad_Output(uint8_t data);
				void Button_Rotate(void);
					void Button_Speed(void);
						void Button_Drop(void);
							void Button_Quit(void);
			#endif /* __Button_h */

