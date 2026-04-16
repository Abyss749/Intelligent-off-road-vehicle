/*
 * image.c
 *
 *  Created on: 2023年1月14日
 *      Author:
 */
#include "image.h"


u8 Grayscale8bit_to_bin(u8 image[ROW][COLUMN])
{
    u8 res;
    res=f_open(file,"2.bin",FA_WRITE|FA_CREATE_ALWAYS);  //格式化文件
    if(res==0)
    {
        int i,j;
        for(i=0;i<ROW;i++)
        {
            for(j=0;j<COLUMN;j++)
            {
                f_printf(file,"%02x ",image[i][j]);
            }
        }
        f_close(file);
        return 0;
    }
    return 1;
}
u8 Bin_to_grayscale8bit(u8 image[ROW][COLUMN])
{
    u8 res;
    u8 buf;
    res=f_open(file,"1.bin",FA_READ);  //
    if(res==0)
    {
        int i,j;
        for(i=0;i<ROW;i++)
        {
            for(j=0;j<COLUMN;j++)
            {

                f_read(file,fatbuf,1,&br);
                if((*fatbuf)>='0'&&(*fatbuf)<='9') buf=(*fatbuf)-48;
                else if((*fatbuf)>='a'&&(*fatbuf)<='z') buf=(*fatbuf)-87;
                buf*=16;

                f_read(file,fatbuf,1,&br);
                if((*fatbuf)>='0'&&(*fatbuf)<='9') buf+=(*fatbuf)-48;
                else if((*fatbuf)>='a'&&(*fatbuf)<='z') buf+=(*fatbuf)-87;

                f_read(file,fatbuf,1,&br);
                image[i][j]=buf;
            }
        }
        f_close(file);
        return 0;
    }
    return 1;
}


