//
//  key.h
//  camera smartcar
//
//  Copyright © 2019年 赛博智能车实验室. All rights reserved.
//

#ifndef key_h
#define key_h

 
/********按键部分********/

//此处定义按键IO口
#define KEY1        P33_11//P22_0
#define KEY2        P22_0//P22_1
#define KEY3        P33_12//P22_2`
#define KEY4        P22_2//P33_12
#define KEY5        P33_13

#define KEY1_READ   gpio_get(KEY1)
#define KEY2_READ   gpio_get(KEY2)
#define KEY3_READ   gpio_get(KEY3)
#define KEY4_READ   gpio_get(KEY4)
#define KEY5_READ   gpio_get(KEY5)

#define KEYMID         gpio_get(KEY2)
#define KEYUP          gpio_get(KEY4)
#define KEYDOWN        gpio_get(KEY1)
#define KEYRIGHT       gpio_get(KEY5)
#define KEYLEFT        gpio_get(KEY3)

//定义按键状态
#define KEY_ON      0   //按键按下
#define KEY_OFF     1   //按键松开

//按键功能
typedef enum
{
    KEY_NULL = 0,    //无按键按下
    KEY_MID,         //中键
    KEY_UP,        //上键
    KEY_DOWN,      //下键
    KEY_LEFT,      //左键
    KEY_RIGHT,     //右键
}KeyModeNode;

//按键结构体
typedef struct
{
    unsigned char long_press_mode;  //按键长按模式启动,1为长按启动，0为长按关闭
    unsigned char long_press_check; //按键长按检查
    unsigned char long_press_time;  //按键长按检测时间

    KeyModeNode KeyValue;
}KeyMessageNode;

extern KeyMessageNode KeyMessage;

void KeyInit(void); //按键初始化函数
void KeyContinuousCheck(void);  //按键长按检测
KeyModeNode KeyScan(void);  //按键扫描
void Change_PageMode(int *Regulated_quantity);
extern void DebugC(char *Regulated_quantity,char number);
extern void DebugI(int *Regulated_quantity,int number);
extern void DebugD(double *Regulated_quantity,double number);
extern void DebugF(float *Regulated_quantity,float number);




/********拨码开关部分********/

//拨码开关IO口定于
//#define SWITCH1             P22_0
//#define SWITCH2             P22_1
//#define SWITCH3             P22_2
//#define SWITCH4             P33_12
//#define SWITCH5             P33_13
//#define SWITCH6             P21_3
//#define SWITCH7             P21_4
//#define SWITCH8             P21_5
#define SWITCH1             P33_12
#define SWITCH2             P33_13
#define SWITCH3             P21_6
#define SWITCH4             P21_6
#define SWITCH5             P21_6
#define SWITCH6             P21_6
#define SWITCH7             P21_6
#define SWITCH8             P21_6

#define SWITCH1_READ        gpio_get(SWITCH1)
#define SWITCH2_READ        gpio_get(SWITCH2)
#define SWITCH3_READ        gpio_get(SWITCH3)
#define SWITCH4_READ        gpio_get(SWITCH4)
#define SWITCH5_READ        gpio_get(SWITCH5)
#define SWITCH6_READ        gpio_get(SWITCH6)
#define SWITCH7_READ        gpio_get(SWITCH7)
#define SWITCH8_READ        gpio_get(SWITCH8)



//定义拨码开关状态
#define SWITCH_OFF      1   //开关关闭
#define SWITCH_ON       0   //开关打开

//拨码开关功能
typedef enum
{  
      SWITCH_NULL = 0,  //无拨码开关打开
      SWITCH1_ON,
      SWITCH2_ON,
      SWITCH3_ON,
      SWITCH4_ON,
      SWITCH5_ON,
      SWITCH6_ON,
      SWITCH7_ON,
      SWITCH8_ON,
}SwitchModeNode;

typedef struct
{
      unsigned char LastSwitch;
      SwitchModeNode SwitchValue;
}SwitchMessageNode;

extern SwitchMessageNode SwitchMessage;
void SwitchKeyInit(void);  //拨码开关初始化
SwitchModeNode SwitchScan(void);//拨码开关按键扫描

#endif


