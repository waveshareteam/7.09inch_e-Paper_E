/*****************************************************************************
* | File       :   EPD_7IN09E.cpp
* | Function   :   7.09 inch 6-color e-Paper
******************************************************************************/
#include "EPD_7in09e.h"
#include "Debug.h"

/******************************************************************************
function :  Software reset
parameter:
******************************************************************************/
static void EPD_7IN09E_Reset(void)
{
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(20);
    DEV_Digital_Write(EPD_RST_PIN, 0);
    DEV_Delay_ms(20);
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(20);
}

/******************************************************************************
function :  send command
parameter:
    Reg : Command register
******************************************************************************/
static void EPD_7IN09E_SendCommand_0(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_Digital_Write(EPD_CS_M_PIN, 0);
    DEV_SPI_WriteByte(Reg);
    DEV_Digital_Write(EPD_CS_M_PIN, 1);
}

static void EPD_7IN09E_SendCommand_1(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_Digital_Write(EPD_CS_S_PIN, 0);
    DEV_SPI_WriteByte(Reg);
    DEV_Digital_Write(EPD_CS_S_PIN, 1);
}

static void EPD_7IN09E_SendCommand_ALL(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_Digital_Write(EPD_CS_M_PIN, 0);
    DEV_Digital_Write(EPD_CS_S_PIN, 0);
    DEV_SPI_WriteByte(Reg);
    DEV_Digital_Write(EPD_CS_M_PIN, 1);
    DEV_Digital_Write(EPD_CS_S_PIN, 1);
}

/******************************************************************************
function :  send data
parameter:
    Data : Write data
******************************************************************************/
static void EPD_7IN09E_SendData_0(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_Digital_Write(EPD_CS_M_PIN, 0);
    DEV_SPI_WriteByte(Data);
    DEV_Digital_Write(EPD_CS_M_PIN, 1);
}

static void EPD_7IN09E_SendData_1(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_Digital_Write(EPD_CS_S_PIN, 0);
    DEV_SPI_WriteByte(Data);
    DEV_Digital_Write(EPD_CS_S_PIN, 1);
}

static void EPD_7IN09E_SendData_ALL(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_Digital_Write(EPD_CS_M_PIN, 0);
    DEV_Digital_Write(EPD_CS_S_PIN, 0);
    DEV_SPI_WriteByte(Data);
    DEV_Digital_Write(EPD_CS_M_PIN, 1);
    DEV_Digital_Write(EPD_CS_S_PIN, 1);
}

/******************************************************************************
function :  Wait until the busy_pin goes HIGH
parameter:
******************************************************************************/
void EPD_7IN09E_ReadBusy(void)
{
    Debug("e-Paper busy\r\n");
    while(1)
    {
        if(DEV_Digital_Read(EPD_BUSY_PIN) == 1)
            break;
        DEV_Delay_ms(10);
    }
    DEV_Delay_ms(10);
    Debug("e-Paper busy release\r\n");
}

/******************************************************************************
function :  Turn On Display
parameter:
******************************************************************************/
static void EPD_7IN09E_TurnOnDisplay(void)
{
    printf("Write PON \r\n");
    EPD_7IN09E_SendCommand_ALL(0x04);
    EPD_7IN09E_ReadBusy();

    printf("Write DRF \r\n");
    EPD_7IN09E_SendCommand_ALL(0x12);
    EPD_7IN09E_SendData_ALL(0x01);
    DEV_Delay_ms(30);
    EPD_7IN09E_ReadBusy();

    printf("Write POF \r\n");
    EPD_7IN09E_SendCommand_ALL(0x02);
    EPD_7IN09E_SendData_ALL(0x00);
    EPD_7IN09E_ReadBusy();
    printf("Display Done!! \r\n");
}

/******************************************************************************
function :  Initialize the e-Paper register
parameter:
******************************************************************************/
void EPD_7IN09E_Init(void)
{
    EPD_7IN09E_Reset();
    EPD_7IN09E_ReadBusy();

    EPD_7IN09E_SendCommand_0(0x74);
    EPD_7IN09E_SendData_0(0xC0);
    EPD_7IN09E_SendData_0(0x1E);
    EPD_7IN09E_SendData_0(0x1E);
    EPD_7IN09E_SendData_0(0xCE);
    EPD_7IN09E_SendData_0(0xCE);
    EPD_7IN09E_SendData_0(0xCE);
    EPD_7IN09E_SendData_0(0x15);
    EPD_7IN09E_SendData_0(0x15);
    EPD_7IN09E_SendData_0(0x55);

    EPD_7IN09E_SendCommand_ALL(0xF0);
    EPD_7IN09E_SendData_ALL(0x49);
    EPD_7IN09E_SendData_ALL(0x55);
    EPD_7IN09E_SendData_ALL(0x13);
    EPD_7IN09E_SendData_ALL(0x5D);
    EPD_7IN09E_SendData_ALL(0x05);
    EPD_7IN09E_SendData_ALL(0x10);

    EPD_7IN09E_SendCommand_ALL(0x00);
    EPD_7IN09E_SendData_ALL(0xDF);
    EPD_7IN09E_SendData_ALL(0x69);

    EPD_7IN09E_SendCommand_ALL(0x50);
    EPD_7IN09E_SendData_ALL(0xF7);

    EPD_7IN09E_SendCommand_ALL(0x60);
    EPD_7IN09E_SendData_ALL(0x03);
    EPD_7IN09E_SendData_ALL(0x03);

    EPD_7IN09E_SendCommand_ALL(0x86);
    EPD_7IN09E_SendData_ALL(0x10);

    EPD_7IN09E_SendCommand_ALL(0xE3);
    EPD_7IN09E_SendData_ALL(0x22);

    EPD_7IN09E_SendCommand_ALL(0xE0);
    EPD_7IN09E_SendData_ALL(0x01);

    EPD_7IN09E_SendCommand_ALL(0x61);
    EPD_7IN09E_SendData_ALL(0x04);
    EPD_7IN09E_SendData_ALL(0xB0);
    EPD_7IN09E_SendData_ALL(0x03);
    EPD_7IN09E_SendData_ALL(0x20);

    EPD_7IN09E_SendCommand_0(0x01);
    EPD_7IN09E_SendData_0(0x0F);
    EPD_7IN09E_SendData_0(0x00);
    EPD_7IN09E_SendData_0(0x28);
    EPD_7IN09E_SendData_0(0x2C);
    EPD_7IN09E_SendData_0(0x28);
    EPD_7IN09E_SendData_0(0x38);

    EPD_7IN09E_SendCommand_0(0xB6);
    EPD_7IN09E_SendData_0(0x07);

    EPD_7IN09E_SendCommand_0(0x06);
    EPD_7IN09E_SendData_0(0xE8);
    EPD_7IN09E_SendData_0(0x28);

    EPD_7IN09E_SendCommand_0(0xB7);
    EPD_7IN09E_SendData_0(0x01);

    EPD_7IN09E_SendCommand_0(0x05);
    EPD_7IN09E_SendData_0(0xE8);
    EPD_7IN09E_SendData_0(0x28);

    EPD_7IN09E_SendCommand_0(0xB0);
    EPD_7IN09E_SendData_0(0x01);

    EPD_7IN09E_SendCommand_0(0xB1);
    EPD_7IN09E_SendData_0(0x02);
}

/******************************************************************************
function :  Clear screen
parameter:
******************************************************************************/
void EPD_7IN09E_Clear(UBYTE color)
{
    UDOUBLE i;
    UBYTE Color = ((color & 0x0F) << 4) | (color & 0x0F);

    EPD_7IN09E_SendCommand_0(0x10);
    for (i = 0; i < EPD_7IN09E_IMAGE_SIZE / 2; i++) {
        EPD_7IN09E_SendData_0(Color);
    }

    EPD_7IN09E_SendCommand_1(0x10);
    for (i = 0; i < EPD_7IN09E_IMAGE_SIZE / 2; i++) {
        EPD_7IN09E_SendData_1(Color);
    }

    EPD_7IN09E_TurnOnDisplay();
}

/******************************************************************************
function :  Sends the image buffer in RAM to e-Paper and displays
parameter:
    Image : Image data
******************************************************************************/
void EPD_7IN09E_Display(const UBYTE *Image)
{
    UDOUBLE i, j;
    UDOUBLE Width = EPD_7IN09E_WIDTH / 2;
    UDOUBLE Width1 = Width / 2;

    EPD_7IN09E_SendCommand_0(0x10);
    for(i = 0; i < EPD_7IN09E_HEIGHT; i++) {
        for(j = 0; j < Width1; j++) {
            EPD_7IN09E_SendData_0(Image[i * Width + j]);
        }
    }

    EPD_7IN09E_SendCommand_1(0x10);
    for(i = 0; i < EPD_7IN09E_HEIGHT; i++) {
        for(j = 0; j < Width1; j++) {
            EPD_7IN09E_SendData_1(Image[i * Width + Width1 + j]);
        }
    }

    EPD_7IN09E_TurnOnDisplay();
}

void EPD_7IN09E_DisplayPart(const UBYTE *Image, UWORD xstart, UWORD ystart, UWORD image_width, UWORD image_heigh)
{
    UDOUBLE i, j;
    UDOUBLE Width = EPD_7IN09E_WIDTH / 2;
    UDOUBLE Width1 = Width / 2;
    UBYTE data;

    EPD_7IN09E_SendCommand_0(0x10);
    for(i = 0; i < EPD_7IN09E_HEIGHT; i++) {
        for(j = 0; j < Width1; j++) {
            if(i < image_heigh + ystart && i >= ystart && j < (image_width + xstart) / 2 && j >= xstart / 2) {
                data = Image[(j - xstart / 2) + (image_width / 2 * (i - ystart))];
            } else {
                data = 0x11;
            }
            EPD_7IN09E_SendData_0(data);
        }
    }

    EPD_7IN09E_SendCommand_1(0x10);
    for(i = 0; i < EPD_7IN09E_HEIGHT; i++) {
        for(j = Width1; j < Width; j++) {
            if(i < image_heigh + ystart && i >= ystart && j < (image_width + xstart) / 2 && j >= xstart / 2) {
                data = Image[(j - xstart / 2) + (image_width / 2 * (i - ystart))];
            } else {
                data = 0x11;
            }
            EPD_7IN09E_SendData_1(data);
        }
    }

    EPD_7IN09E_TurnOnDisplay();
}

/******************************************************************************
function :  Enter sleep mode
parameter:
******************************************************************************/
void EPD_7IN09E_Sleep(void)
{
    EPD_7IN09E_SendCommand_ALL(0x02);
    EPD_7IN09E_SendData_ALL(0x00);
    DEV_Delay_ms(100);
}
