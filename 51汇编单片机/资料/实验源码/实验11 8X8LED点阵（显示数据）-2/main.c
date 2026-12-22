#include "reg51.h"
#include <intrins.h>

typedef unsigned int u16;
typedef unsigned char u8;

sbit SRCLK = P3^6;
sbit RCLK  = P3^5;
sbit SER   = P3^4;

// 点阵列选
u8 code ledwei[8] = {
    0x7f, 0xbf, 0xdf, 0xef,
    0xf7, 0xfb, 0xfd, 0xfe
};

// 8×8汉字字模
u8 code font[3][8] = {
    {0x49,0xFE,0x52,0x1B,0xFA,0xA7,0xFA,0x1B}, // 操
    {0x30,0xDF,0x02,0x2C,0xC1,0x5F,0x42,0x64}, // 你
    {0x33,0xEC,0x3A,0x80,0xBA,0x8A,0xF9,0x0E}  // 妈
};// 当前屏幕显示缓存
u8 display[8] = {0};

void delay(u16 i)
{
    while(i--);
}

// 74HC595发送数据
void Hc595SendByte(u8 dat)
{
    u8 a;

    SRCLK = 0;
    RCLK = 0;

    for(a = 0; a < 8; a++)
    {
        SER = dat >> 7;
        dat <<= 1;

        SRCLK = 1;
        _nop_();
        _nop_();
        SRCLK = 0;
    }

    RCLK = 1;
    _nop_();
    _nop_();
    RCLK = 0;
}

// 动态扫描显示
void LedDisplay()
{
    u8 i;

    for(i = 0; i < 8; i++)
    {
        P0 = ledwei[i];
        Hc595SendByte(display[i]);

        delay(100);

        Hc595SendByte(0x00);
    }
}

// 将整个画面向右移动一列
void ShiftRight(u8 dat)
{
    u8 i;

    for(i = 7; i > 0; i--)
    {
        display[i] = display[i-1];
    }

    display[0] = dat;
}

// 保持当前画面
void HoldDisplay()
{
    u8 i;

    for(i = 0; i < 15; i++)
    {
        LedDisplay();
    }
}

void main()
{
    u8 ch, col, i;

    while(1)
    {
        for(ch = 0; ch < 6; ch++)
        {
            // 汉字逐列从左侧进入
            for(col = 8; col > 0; col--)
            {
                ShiftRight(font[ch][col-1]);
                HoldDisplay();
            }

            // 汉字之间增加一列空白
            ShiftRight(0x00);
            HoldDisplay();
        }

        // 让最后一个汉字完全移出屏幕
        for(i = 0; i < 8; i++)
        {
            ShiftRight(0x00);
            HoldDisplay();
        }
    }
}