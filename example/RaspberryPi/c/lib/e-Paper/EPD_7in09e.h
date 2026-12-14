/*****************************************************************************
* | File       :   EPD_7IN09E.h
* | Function   :   7.09 inch 6-color e-Paper
******************************************************************************/
#ifndef _EPD_7IN09E_H_
#define _EPD_7IN09E_H_

#include "DEV_Config.h"

#define EPD_7IN09E_WIDTH        1200
#define EPD_7IN09E_HEIGHT       1600
#define EPD_7IN09E_IMAGE_SIZE   ((EPD_7IN09E_WIDTH * EPD_7IN09E_HEIGHT) / 2)

#define EPD_7IN09E_BLACK        0x00
#define EPD_7IN09E_WHITE        0x01
#define EPD_7IN09E_YELLOW       0x02
#define EPD_7IN09E_RED          0x03
#define EPD_7IN09E_BLUE         0x05
#define EPD_7IN09E_GREEN        0x06

void EPD_7IN09E_Init(void);
void EPD_7IN09E_Clear(UBYTE color);
void EPD_7IN09E_Display(const UBYTE *Image);
void EPD_7IN09E_DisplayPart(const UBYTE *Image, UWORD xstart, UWORD ystart, UWORD image_width, UWORD image_heigh);
void EPD_7IN09E_Sleep(void);

#endif
