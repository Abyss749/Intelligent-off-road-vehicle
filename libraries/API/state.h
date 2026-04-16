/*
 * state.h
 *
 *  Created on: 2023年3月30日
 *      Author: 13687
 */

#ifndef LIBRARIES_API_STATE_H_
#define LIBRARIES_API_STATE_H_
extern int Get_Dots_Distance_Mode;

#include "zf_common_headfile.h"
#define State_ArrayNum 10
#define state_length 20
typedef struct
{
   float expect_speed;//期望速度
   float Change_Point_Distance;//换点判断间距
   float Hill_JudgeRoll;
   float Judge_GapYaw;
   float SetRadius;//设定半径
   int Reduction_Count;//减速数值差
}BASIC_DATA;

typedef enum
{
    //等待开始
    PREPARE_START=0,
    //助跑同步
    SYNCHRONIZED_YAW,
    //直道
    STRAIGHT_ROAD,
    //坡道
    PRE_HILL,
    HILL,
    //急转弯
    PRE_SHARP,
    SHARP_TURN,
    //绕锥桶
    PRE_WRAPPING,
    WRAPPING_BARREL,
    //S弯
    PRE_S_SHAPE,
    S_SHAPE_ROAD,
    //结尾冲刺
    PRE_END,
    //颠簸路段
    PRE_BUMPY_ROAD,
    BUMPY_ROAD,
    //桥洞
    PRE_BRIDGE,
    BRIDGE,
    //草地
    PRE_LAWN,
    LAWN,
    //普通点
    SIMPLE
}ROAD_STATE;
typedef enum
{
    HILL_NUM,
    SHARP_NUM,
    WRAP_NUM,
    S_SHAPE_NUM,
    //20届新加：
    BUMPY_NUM,
    BRIDGE_NUM,
    LAWN_NUM,
    //SIMPLE
}ELEMENT;//
typedef enum
{
    Left,
    Right
}Departure_Path;
typedef struct
{
    int LAWN_Num;
    int LAWN_Count[5];
    double LAWN_Point[5][2][2];
}LAWN_DATA;
typedef struct
{
    int BRIDGE_Num;
    int BRIDGE_Count[5];
    double BRIDGE_Point[5][2][2];
}BRIDGE_DATA;
typedef struct
{
    int BUMPY_Num;
    int BUMPY_Count[5];
    double BUMPY_Point[5][2][2];
}BUMPY_DATA;
typedef struct
{   //每个坡道元素两个点
    int Hill_Num;
    int Hill_Count[5];//五个坡的计数值 int
    double Hill_Point[5][2][2];//第几个坡？ 入点？/出点？  x/y
}HILL_DATA;
typedef struct
{
    int Sharp_Count;//Sharp_Count=
    double Sharp_Point[2][2];
}SHARP_DATA;
typedef struct
{
    int Wrap_Num;
    int Wrap_Count[5];
    int Wrap_R[5];
    double Wrap_Point[5][2][2];
}WRAP_DATA;
typedef struct
{
    int S_SHAPE_Num;
    int S_SHAPE_Count[5];//每个s元素最开始那个计数值
    int Barrel_Num[5];//一个s元素有几个锥桶
    double S_Shape_Point[5][10][2];
}S_SHAPE_DATA;
typedef struct
{
    //全程的元素数组
    ELEMENT Status_Order[State_ArrayNum];
    //各元素是第几次出现
    //int Element_Sum[4];
    int Element_Sum[10];
    //全程中各元素为第几次出现
    int StatusOrder_Count[State_ArrayNum];
    //状态计数
    int State_count;
    //元素个数
    int Element_Num;

    //选择路径
    Departure_Path Path;
    Departure_Path Flash_Path;
    //各元素的数据
    HILL_DATA hill_data;
    SHARP_DATA sharp_data;
    WRAP_DATA wrap_data;
    S_SHAPE_DATA s_shape_data;
    LAWN_DATA lawn_data;
    BUMPY_DATA bumpy_data;
    BRIDGE_DATA bridge_data;

    int  End_Count;
    bool PreSet_Flash;
    bool PreSet_Read;
    bool PreSet_Clear;
}StateSet_STRUCT;
extern StateSet_STRUCT StateSet;
extern ROAD_STATE Road_state;
extern BASIC_DATA Basic[state_length];
void state_init(void);
void state(void);
void Sub1_state_function(void);
void Sub2_state_function(void);
void state_function(void);
int Element_Toggle(int EleCount);//元素切换判断是否还要进一次直道
void Preset_State(void);//状态机预设
void Preset_StateFlash_Write(void);
void Preset_StateFlash_Read(Departure_Path Path);
void Preset_Clear(void);
#endif /* LIBRARIES_API_STATE_H_ */
