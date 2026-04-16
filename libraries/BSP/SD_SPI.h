/*
*  H File Name : SD_SPI.h 
*  Author : Young
*  File Brief : SD卡数据离线
*  Date : 2022/1/15
*  Copyright @2022年 赛博智能车实验室. All rights reserved.
*/


#ifndef __SD_SPI_H
#define __SD_SPI_H
#include "zf_common_headfile.h"
#include "interation.h"
#include "ff.h"
//引脚功能分配
#define SDSPI             SPI_1
#define SDCSPIN           SPI1_CS5_P11_2
#define SDMISOPIN         SPI1_MISO_P11_3
#define SDMISIPIN         SPI1_MOSI_P11_9
#define SDSCKPIN          SPI1_SCLK_P11_6

// SD卡类型定义
#define SD_TYPE_ERR     0X00
#define SD_TYPE_MMC     0X01        //MMC
#define SD_TYPE_V1      0X02        //1.0
#define SD_TYPE_V2      0X04        //2.0
#define SD_TYPE_V2HC    0X06          //SDHC

// SD卡指令表
#define CMD0    0       //卡复位
#define CMD1    1
#define CMD8    8       //命令8 ，SEND_IF_COND
#define CMD9    9       //命令9 ，读CSD数据
#define CMD10   10      //命令10，读CID数据
#define CMD12   12      //命令12，停止数据传输
#define CMD16   16      //命令16，设置SectorSize 应返回0x00
#define CMD17   17      //命令17，读数据块
#define CMD18   18      //命令18，读多位数据块
#define CMD23   23      //命令23，设置多sector写入前预先擦除N个block
#define CMD24   24      //命令24，写sector
#define CMD25   25      //命令25，写Multi sector
#define CMD41   41      //命令41，应返回0x00
#define CMD55   55      //命令55，应返回0x01,写入ACM前必须调用
#define CMD58   58      //命令58，读OCR信息
#define CMD59   59      //命令59，使能/禁止CRC，应返回0x00

//数据写入回应字意义
#define MSD_DATA_OK                0x05
#define MSD_DATA_CRC_ERROR         0x0B
#define MSD_DATA_WRITE_ERROR       0x0D
#define MSD_DATA_OTHER_ERROR       0xFF

//SD卡回应标记字
#define MSD_RESPONSE_NO_ERROR      0x00
#define MSD_IN_IDLE_STATE          0x01
#define MSD_ERASE_RESET            0x02
#define MSD_ILLEGAL_COMMAND        0x04
#define MSD_COM_CRC_ERROR          0x08
#define MSD_ERASE_SEQUENCE_ERROR   0x10
#define MSD_ADDRESS_ERROR          0x20
#define MSD_PARAMETER_ERROR        0x40
#define MSD_RESPONSE_FAILURE       0xFF

//这部分应根据具体的连线来修改!
//
#define SDCS_H()  gpio_set(P11_2,1)     //SD卡片选引脚   拉高
#define SDCS_L()  gpio_set(P11_2,0)   //SD卡片选引脚 拉低

extern u8  SD_Type;                         //SD卡的类型
typedef struct
{
    bool Recording;
    bool Reading;
    bool ReadingFlag;
    bool Empty_Flag;//空文件值

    bool Log;
    bool LogFlag;

    u8   Res;
    u8   UploadRes;

    char FileName[10];

    char LogFileName[10];//2-1.txt"
    char *List2[50];//用于记录特殊点的文件名，最多有50个
    char Num2;

    char SubsidiaryFileName[10];//2-.txt

    char RoadLInf[10];//RoadL.txt"
    char RoadRInf[10];//RoadR.txt"

    char FlashData[10];
    char *FlashList[50];

    /*经纬度*/
    u8   indexX1;
    u8   indexY1;
    /*write_count*/
    u8   index_count;
}FATFSState;

extern FATFSState FATFSStateNode;

//函数申明区
u8 SD_SPI_ReadWriteByte(u8 data);
void SD_SPI_SpeedLow(void);
void SD_SPI_SpeedHigh(void);
u8 SD_WaitReady(void);                                 //等待SD卡准备
u8 SD_GetResponse(u8 Response);                    //获得相应
u8 SD_Initialize(void);                                //初始化
u8 SD_ReadDisk(u8*buf,u32 sector,u8 cnt);    //读块
u8 SD_WriteDisk(u8*buf,u32 sector,u8 cnt); //写块
u32 SD_GetSectorCount(void);                       //读扇区数
u8 SD_GetCID(u8 *cid_data);                //读SD卡CID
u8 SD_GetCSD(u8 *csd_data);                //读SD卡CSD


#endif
