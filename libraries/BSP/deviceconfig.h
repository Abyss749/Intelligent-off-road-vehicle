/*
 *  H File Name : deviceconfig.h
 *  Author : Young
 *  File Brief : 硬件外设IO配置
 *  Date : 2022/12/7
 *  Copyright @2022年 赛博智能车实验室. All rights reserved.
 */

#ifndef __DEVICECONFIG_H
#define __DEVICECONFIG_H

/***********************
 * TFT/OLED
 ***********************/
#define DISPLAY_SPI     (SPI_2)
#define DISPLAY_MOSI    (SPI2_MOSI_P15_5)//SPI2_MOSI_P13_3
#define DISPLAY_MISO    (SPI2_MISO_P15_4)
#define DISPLAY_CLK     (SPI2_SCLK_P15_3)
#define DISPLAY_RES     (P15_1)
#define DISPLAY_DC      (P15_0)
#define DISPLAY_CS      (P15_2)
#define DISPLAY_BL      (P15_4)//P13_0

//-------默认参数----------
#define DISPLAY_DIR     (IPS114_CROSSWISE_180)    // 竖屏 (TFT180_PORTAIT TFT180_PORTAIT_180) 横屏 (TFT180_CROSSWISE TFT180_CROSSWISE_180)
#define DISPLAY_SIZE    (IPS114_6X8_FONT)   // TFT180_6X8_FONT TFT180_8X16_FONT TFT180_16X16_FONT

//-------常用颜色----------
#define RED                 0xF800                                                  // 红色
#define BLUE                0x001F                                                  // 蓝色
#define YELLOW              0xFFE0                                                  // 黄色
#define GREEN               0x07E0                                                  // 绿色
#define WHITE               0xFFFF                                                  // 白色
#define BLACK               0x0000                                                  // 黑色
#define GRAY                0X8430                                                  // 灰色
#define BROWN               0XBC40                                                  // 棕色
#define PURPLE              0XF81F                                                  // 紫色
#define PINK                0XFE19                                                  // 粉色

//-------函数映射----------
#define DisplayInit()                                        ips114_init();   ips114_full(BLACK);
#define DisplayStr(x,y,text)                                 ips114_show_string(x,y,text)
#define DisplayChar(x,y,text)                                ips114_show_char(x,y,text)
#define DisplayFloat(x,y,data,intnum,floatnum)               ips114_show_float(x,y,data,intnum,floatnum)
#define DisplayUnint(x,y,data,num)                           ips114_show_uint(x,y,data,num)
#define DisplayInt(x,y,data,num)                             ips114_show_int(x,y,data,num)
#define DisplayCls(Color)                                    ips114_full(Color)
//#define DisplayCls(Color)                                    ips114_show_rgb565_imag(x,y,image,width,height,dis_width,dis_height,color_mode);

#endif
