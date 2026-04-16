//
//  key.c
//  camera smartcar
//
//  Copyright © 2019年 赛博智能车实验室. All rights reserved.
//
#include "zf_common_headfile.h"

/********按键部分********/

KeyMessageNode KeyMessage=
{
    .long_press_mode = 0,   //开启按键长按模式
    .long_press_check = 0,  //关闭按键长按检测
    .long_press_time = 200, //初始化按键长按检测时间
};
//简单延时
static void KeyDelay(unsigned int time)
{
    while(--time);
}

//按键初始化函数
void KeyInit(void)
{
    gpio_init(KEY1,GPI,GPIO_HIGH,GPI_PULL_UP);
    gpio_init(KEY2,GPI,GPIO_HIGH,GPI_PULL_UP);
    gpio_init(KEY3,GPI,GPIO_HIGH,GPI_PULL_UP);
    gpio_init(KEY4,GPI,GPIO_HIGH,GPI_PULL_UP);
    gpio_init(KEY5,GPI,GPIO_HIGH,GPI_PULL_UP);
}

//按键长按检测
//需要用于定时器中断当中
void KeyContinuousCheck(void)
{
    if(KeyMessage.long_press_check == 1)    //开始按键长按检测
    {
        ++KeyMessage.long_press_time;
    }
    else
    {
        KeyMessage.long_press_time = 0;
    }

    if(KeyMessage.long_press_time == 200)   //已经按下了x的时间
    {
        KeyMessage.long_press_time = 0;
        KeyMessage.long_press_mode = 1;
    }
}

//按键扫描
KeyModeNode KeyScan(void)
{
    static unsigned char key_scan_flag = 1; //按键扫描标志
    KeyMessage.long_press_check = 0;    //启动按键长按检测
    if(key_scan_flag &&(KEY1_READ==0 || KEY2_READ==0 || KEY3_READ==0 || KEY4_READ==0 || KEY5_READ==0 ))
    {
        KeyDelay(50);   //消除抖动
        key_scan_flag = 0;  //按键扫描关闭
        //限制特定的按键才能启动长按功能
        if(KEY5_READ==0 || KEY1_READ==0 || KEY3_READ==0 || KEY4_READ==0)
        {
            KeyMessage.long_press_check = 1;    //启动按键长按检测
            key_scan_flag = 1;
        }
        else
            key_scan_flag=0;
        if(KeyMessage.long_press_mode == 1)
        {
            KeyDelay(3500000);  //防止长按时数据变化太快
            //KeyDelay(600000); //防止长按时数据变化太快
        }

        //按键返回键值
        if(KEY4_READ==0)            return KEY_UP;                  //页面加
        else if(KEY1_READ==0)       return KEY_DOWN;        //选择加
        else if(KEY3_READ==0)       return KEY_LEFT;        //选择减
        else if(KEY2_READ==0)       return KEY_MID;                     //数值加
        else if(KEY5_READ==0)       return KEY_RIGHT;           //数值减
    }
    else if(KEY1_READ==1&&KEY2_READ==1&&KEY3_READ==1&&KEY4_READ==1&&KEY5_READ==1)
    {
        key_scan_flag = 1;
        KeyMessage.long_press_check = 0;    //关闭按键长按检测
        KeyMessage.long_press_mode = 0; //关闭按键长按模式
    }
    return KEY_NULL;
}
void Change_PageMode(int *Regulated_quantity)
{
    if(KeyMessage.KeyValue==KEY_RIGHT)
    {
        *Regulated_quantity+=1;
        DisplayCls(BLACK);

    }else if(KeyMessage.KeyValue==KEY_LEFT)
    {
        *Regulated_quantity-=1;
        DisplayCls(BLACK);
    }

}
void DebugC(char *Regulated_quantity,char number)
{
  if(KeyMessage.KeyValue==KEY_RIGHT)
    *Regulated_quantity+=number;
  if(KeyMessage.KeyValue==KEY_LEFT)
    *Regulated_quantity-=number;
}

void DebugI(int *Regulated_quantity,int number)
{
  if(KeyMessage.KeyValue==KEY_RIGHT)
    *Regulated_quantity+=number;
  if(KeyMessage.KeyValue==KEY_LEFT)
    *Regulated_quantity-=number;
}

void DebugD(double *Regulated_quantity,double number)
{
  if(KeyMessage.KeyValue==KEY_RIGHT)
    *Regulated_quantity+=number;
  if(KeyMessage.KeyValue==KEY_LEFT)
    *Regulated_quantity-=number;
}

void DebugF(float *Regulated_quantity,float number)
{
  if(KeyMessage.KeyValue==KEY_RIGHT)
    *Regulated_quantity+=number;
  if(KeyMessage.KeyValue==KEY_LEFT)
    *Regulated_quantity-=number;
}
/********拨码开关部分********/

//拨码开关初始化
void SwitchKeyInit(void)
{
    gpio_init(SWITCH1,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH2,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH3,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH4,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH5,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH6,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH7,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    gpio_init(SWITCH8,GPI,GPIO_HIGH,GPI_PULL_DOWN);
    SwitchMessage.LastSwitch=SwitchScan();
}

SwitchMessageNode SwitchMessage=
{
  .LastSwitch=0,     //记录上一个switch状态
};

SwitchModeNode SwitchScan(void)
{
     static unsigned char swtich_scan_flag = 1;
     if(swtich_scan_flag &&(SWITCH1_READ==0 || SWITCH2_READ==0 || SWITCH3_READ==0 || SWITCH4_READ==0
                         || SWITCH5_READ==0 || SWITCH6_READ==0||SWITCH7_READ==0||SWITCH8_READ==0))
     {
          if(SWITCH1_READ==0)       return  SWITCH1_ON;
          else if(SWITCH2_READ==0)  return  SWITCH2_ON;
          else if(SWITCH3_READ==0)  return  SWITCH3_ON;
          else if(SWITCH4_READ==0)  return  SWITCH4_ON;
          else if(SWITCH5_READ==0)  return  SWITCH5_ON;
          else if(SWITCH6_READ==0)  return  SWITCH6_ON;
          else if(SWITCH7_READ==0)  return  SWITCH7_ON;
          else if(SWITCH8_READ==0)  return  SWITCH8_ON;

     }
          return SWITCH_NULL;
}
