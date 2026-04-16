 /*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.8.0
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
********************************************************************************************************************/
#include "zf_common_headfile.h"
#pragma section all "cpu0_dsram"
//新增gps修正
//1000
void Software_init(void)
{
    AppDataShowInit();
    //Remote_Reset_Selfcheck();
    position_init();
    //state_init();
    else_init();
    Mode_init();//#Direction
    state_init();

    //九轴陀螺仪
//    gyro_data_init();
//    gyroOffsetInit();
}// Parameters_FlashInit(); Parameters_FlashRead();
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中Key
//CarStatusNode循迹结构体

// 工程导入到软件之后，应该选中工程然后点击refresh刷新一下之后再编译
// 工程默认设置为关闭优化，可以自己右击工程选择properties->C/C++ Build->Setting
// 然后在右侧的窗口中找到C/C++ Compiler->Optimization->Optimization level处设置优化等级
// 一般默认新建立的工程都会默认开2级优化，因此大家也可以设置为2级优化

// 对于TC系列默认是不支持中断嵌套的，希望支持中断嵌套需要在中断内使用 interrupt_global_enable(); 来开启中断嵌套
// 简单点说实际上进入中断后TC系列的硬件自动调用了 interrupt_global_disable(); 来拒绝响应任何的中断，因此需要我们自己手动调用 interrupt_global_enable(); 来开启中断的响应。

/*      每日一拜 好过省赛             天天参拜 稳过国赛        */
/* \\ \\ \\ \\ \\ \\ \\ || || || || || || // // // // // // // //
\\ \\ \\ \\ \\ \\ \\        _ooOoo_          // // // // // // //
\\ \\ \\ \\ \\ \\          o8888888o            // // // // // //
\\ \\ \\ \\ \\             88" . "88               // // // // //
\\ \\ \\ \\                (| -_- |)                  // // // //
\\ \\ \\                   O\  =  /O                     // // //
\\ \\                   ____/`---'\____                     // //
\\                    .'  \\|     |//  `.                      //
==                   /  \\|||  :  |||//  \                     ==
==                  /  _||||| -:- |||||-  \                    ==
==                  |   | \\\  -  /// |   |                    ==
==                  | \_|  ''\---/''  |   |                    ==
==                  \  .-\__  `-`  ___/-. /                    ==
==                ___`. .'  /--.--\  `. . ___                  ==
==              ."" '<  `.___\_<|>_/___.'  >'"".               ==
==            | | :  `- \`.;`\ _ /`;.`/ - ` : | |              \\
            \  \ `-.   \_ __\ /__ _/   .-` /  /              \\
      ========`-.____`-.___\_____/___.-`____.-'========      \\
                           `=---='                           \\
 //   ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^  \\ \\
 // //      佛祖保佑      永无BUG      永不修改        \\ \\ \\
 // // // // // || || || || || || || || || || \\ \\ \\ \\ \\ */
//*****************************************************************
//备选函数
//强制加入点
//TrackInfNode.startx=30.321850;
//TrackInfNode.starty=120.362144;
//StateSet.sharp_data.Sharp_Point[0][0]=30.322095;
//StateSet.sharp_data.Sharp_Point[0][1]=120.362144;
//StateSet.sharp_data.Sharp_Point[1][0]=30.322092;
//StateSet.sharp_data.Sharp_Point[1][1]=120.362117;
//debug的print函数
//printf("MotoDuty: %.2f\n", PwmInfNode.MotoDuty);
//TrackInfNode.startx=30.322626;
//TrackInfNode.starty=120.313214;
//StateSet.s_shape_data.S_Shape_Point[0][0][0]=30.322676;
//StateSet.s_shape_data.S_Shape_Point[0][0][1]=120.313214;
//StateSet.s_shape_data.S_Shape_Point[0][1][0]=30.322696;
//StateSet.s_shape_data.S_Shape_Point[0][1][1]=120.313174;
//StateSet.s_shape_data.S_Shape_Point[0][2][0]=30.322716;
//StateSet.s_shape_data.S_Shape_Point[0][2][1]=120.313214;
//StateSet.s_shape_data.S_Shape_Point[0][3][0]=30.322736;
//StateSet.s_shape_data.S_Shape_Point[0][3][1]=120.313174;
//StateSet.s_shape_data.S_Shape_Point[1][0][0]=30.322736;
//StateSet.s_shape_data.S_Shape_Point[1][0][1]=120.313214;
//StateSet.s_shape_data.S_Shape_Point[1][1][0]=30.322716;
//StateSet.s_shape_data.S_Shape_Point[1][1][1]=120.313174;
//StateSet.s_shape_data.S_Shape_Point[1][2][0]=30.322696;
//StateSet.s_shape_data.S_Shape_Point[1][2][1]=120.313214;
//StateSet.s_shape_data.S_Shape_Point[1][3][0]=30.322676;
//StateSet.s_shape_data.S_Shape_Point[1][3][1]=120.313174;
//StateSet.sharp_data.Sharp_Point[0][0]=30.322776;
//StateSet.sharp_data.Sharp_Point[0][1]=120.313174;
//StateSet.sharp_data.Sharp_Point[1][0]=30.322776;
//StateSet.sharp_data.Sharp_Point[1][1]=120.313214;
// printf("MotoDuty: %.2f\n", );
//                    if(1 == uart_receiver.state)                             // 遥控器失控状态判断
//                    {
//                        printf("CH1-CH6 data: ");
//                        for(int i = 0; i < 6; i++)
//                        {
//                            printf("%d ", uart_receiver.channel[i]);         // 串口输出6个通道数据
//                        }
//                        printf("\r\n");
//                        printf("%d \r\n",(int)PwmInfNode.ServoDuty);
//                        printf("%d \r\n",(int)PwmInfNode.MotoDuty);         // 串口输出6个通道数据
//                    }
// **************************** 代码区域 ****************************


//这版代码需要测试if(!EncoderData.Encoder)是否有值
//这版代码当ui设置为串级pid时候实际上就是模糊pid
//本次修改了终点判断
int core0_main(void)
{
    //disable_Watchdog();

    clock_init();                   // 获取时钟频率<务必保留>
    debug_init();                   // 初始化默认调试串口
    BoardInit();//硬件初始化
    Software_init();//软件初始化
    cpu_wait_event_ready();         // 等待所有核心初始化完毕
    Parameters_FlashInit();
    //static u8 controlflag=0;
//    f_open(ftemp,FATFSStateNode.FlashData,FA_WRITE|FA_CREATE_ALWAYS);  //打开文件
//    f_write(ftemp,"#,",1,&bw);
//    f_close(ftemp);
    while (TRUE)
    {   //Parameters_FlashInit();
        //ImgPreprocess();
        GPS_Data_Function();
        Selective_Function();//选择性（ui功能选择） 功能函数
        switch(Manual_Flag_Inf.remotecontrol)
        {
            case 0://自循迹

                // attitude_Solution();
               // UpdatePosition();
//                GPS_Data_Function();
                state();//状态机函数
                DataOperate();//read&&log
                if(CarStatusNode.trackinf)//自循迹数据可用
                {
                    if(TrackInfNode.endflag&&Road_state==PRE_END)//冲刺！
                     {
                        CarStatusNode.expx = TrackInfNode.endx;
                        CarStatusNode.expy = TrackInfNode.endy;
                    }else
                        CheckAimPoint();//获取期望点
                }
                Crisis_management();//危机判断
                get_expect_angle();//获取期望角度
                endpoint_judge();
                //int speed=0.12*Basic[STRAIGHT_ROAD].expect_speed;calculate_speed(speed);//根据误差调整速度 防止高速大摆动
                //controlflag=1;

                break;
            case 1://遥控，采点系统
                Auto_Create();
                DataOperate();
                //controlflag=1;
                break;
            case 2://回环测试
                TEST();
                break;
            case 3://停车  重要数据保存
               // if(controlflag){Parameters_FlashInit();Parameters_FlashWrite();controlflag=0;}
                PwmInfNode.MotoDuty =0;
                break;
        }
        main_RemoteControl();//遥控提高遥控权限
        pwm_init(ServoTIM,50,PwmInfNode.ServoDuty);
        pwm_set_duty (ServoTIM,PwmInfNode.ServoDuty);

    }


}

#pragma section all restore
