/*
 * control.c
 *
 *  Created on: 2023年6月14日
 *      Author: Oldartist
 */
 #include "control.h"
RadiusClosed_Pattern RadiusClosed_pattern;
void RadiusClosed_control(void)//半径闭环控制
{
    float pidout;
    float err;
    switch(RadiusClosed_pattern)
    {
        case Clockwise:
            err=-CalcPosiPidOut(&Radius_Closed_PID,CarStatusNode.Dots_SetRadius,CarStatusNode.Dots_Radius);
            break;
        case Counterclockwise:
            err=CalcPosiPidOut(&Radius_Closed_PID,CarStatusNode.Dots_SetRadius,CarStatusNode.Dots_Radius);
            break;
    }
    CarStatusNode.expwrapyaw+=err;
    Unify_YawPoint(&CarStatusNode.expwrapyaw);
    CarStatusNode.expwrapyaw_error=Get_MinErrorYaw(CarStatusNode.expwrapyaw,CarStatusNode.yaw);
    pidout = CalcPosiPidOut(&S_ShapePID,0,CarStatusNode.expwrapyaw_error)/10;
    PwmInfNode.ServoDuty = PwmInfNode.ServoMid-pidout;
    //舵机控制
    ServoPWMSet();
}
void main_RemoteControl(void)//遥控
{
    switch(Manual_Flag_Inf.remotecontrol)
    {
        case 0:
            if(Manual_Flag_Inf.Motor_Control_Mode)
            {
                if (motor_remote_duty > 500&&uart_receiver.state&& fabs(motor_remote_duty-1170)*10>200 )
                {
                             PwmInfNode.MotoDuty= (fabs(motor_remote_duty-1184))*40;
                             if(PwmInfNode.MotoDuty>6800) PwmInfNode.MotoDuty=6800;
                 }else

                {
                    PwmInfNode.MotoDuty=0;
                }
                if(fabs(drive_remote_mode-190)<10) PwmInfNode.MotoDir = 0;
                else if(fabs(drive_remote_mode-1790)<10) PwmInfNode.MotoDir = 1;
            }

            //强制保护 自寻靠方向遥控
            if(button_remote>100&&(1==uart_receiver.state)){//有信号
                if(fabs(servo_remote_duty-1184)>150){PwmInfNode.MotoDuty=0;
                 Manual_Flag_Inf.Motor_Control_Mode=1;
               }
            }
            if(Manual_Flag_Inf.stop_flag==1){PwmInfNode.MotoDuty=0;}

            //Manual_Flag_Inf.tft180_disable_flag=0;
            break;
        case 1:
            //舵机控制  占空比大  舵机往左
            PwmInfNode.MotoDuty=0;//初始保护
            if (servo_remote_duty > 10&&uart_receiver.state)  //只在信号在有效区间才进行控制
            {
                if(servo_remote_duty<=610) servo_remote_duty=668;else if(servo_remote_duty>=1668) servo_remote_duty=1668;
                CarStatusNode.expyaw=CarStatusNode.yaw-(servo_remote_duty-1168)/1000*70;
                if (CarStatusNode.expyaw<0)  // 归一0~360
                    CarStatusNode.expyaw += 360;
                if (CarStatusNode.expyaw>360)
                    CarStatusNode.expyaw -= 360;
            }else CarStatusNode.expyaw=CarStatusNode.yaw;
            if (motor_remote_duty > 500&&uart_receiver.state&& fabs(motor_remote_duty-1170)*10>200 )  // if (motor_remote_duty != 0 &&  motor_remote_duty<190 && motor_remote_duty > 120)  //只在信号在有效区间才进行控制
            {
                PwmInfNode.MotoDuty = (fabs(motor_remote_duty-1184))*40;
                if(PwmInfNode.MotoDuty>6800) PwmInfNode.MotoDuty=6800;
            }else
            {
                PwmInfNode.MotoDuty=0;
            }
            //CarStatusNode.but_change_flag=servo_remote_duty;//每轮重新赋值
            /*调轮子方向*/
            if(fabs(drive_remote_mode-190)<10) PwmInfNode.MotoDir = 0;
            else if(fabs(drive_remote_mode-1790)<10) PwmInfNode.MotoDir = 1;
            break;
        case 2:
         if(Manual_Flag_Inf.Motor_Control_Mode)
                   {
                       if (motor_remote_duty > 500&&uart_receiver.state&& fabs(motor_remote_duty-1170)*10>200 )
                       {
                                    PwmInfNode.MotoDuty= (fabs(motor_remote_duty-1184))*40;
                                    if(PwmInfNode.MotoDuty>6800) PwmInfNode.MotoDuty=6800;
                        }else

                       {
                           PwmInfNode.MotoDuty=0;
                       }
                       if(fabs(drive_remote_mode-190)<10) PwmInfNode.MotoDir = 0;
                       else if(fabs(drive_remote_mode-1790)<10) PwmInfNode.MotoDir = 1;
                   }

                   //强制保护 自寻靠方向遥控
                   if(button_remote>100&&(1==uart_receiver.state)){//有信号
                       if(fabs(servo_remote_duty-1184)>150){PwmInfNode.MotoDuty=0;
                        Manual_Flag_Inf.Motor_Control_Mode=1;
                      }
                   }
                   if(Manual_Flag_Inf.stop_flag==1){PwmInfNode.MotoDuty=0;}

                   //Manual_Flag_Inf.tft180_disable_flag=0;
                   break;

        case 3:
            //Manual_Flag_Inf.tft180_disable_flag=0;
            break;
        default:
            break;
    }
    if (Manual_Flag_Inf.remotecontrol == 3)  //结束标志
        PwmInfNode.MotoDuty = 0;//0
    //int speed=0.12*Basic[STRAIGHT_ROAD].expect_speed;//calculate_speed(speed);
    gpio_set(MotorDirPin,PwmInfNode.MotoDir);  //调节方向
    MotoPWMSet(PwmInfNode.MotoDuty);  //设置占空比
}
void RemoteControl(void)//遥控
{   static u8 door=0;
    switch(Manual_Flag_Inf.remotecontrol)
    {
        case 0:
            //static u8 door=0;
            if(Manual_Flag_Inf.Motor_Control_Mode)
            {
                if (motor_remote_duty > 500&&uart_receiver.state&& fabs(motor_remote_duty-1170)*10>200 )
                {
                             PwmInfNode.MotoDuty= (fabs(motor_remote_duty-1184))*40;
                             if(PwmInfNode.MotoDuty>6800) PwmInfNode.MotoDuty=6800;
                 }else

                {
                    PwmInfNode.MotoDuty=0;
                }
                if(fabs(drive_remote_mode-190)<10) PwmInfNode.MotoDir = 0;
                else if(fabs(drive_remote_mode-1790)<10) PwmInfNode.MotoDir = 1;
            }

            //强制保护 自寻靠方向遥控
            if(button_remote>100&&(1==uart_receiver.state)){//有信号
                if(fabs(servo_remote_duty-1184)>150){PwmInfNode.MotoDuty=0;
                 Manual_Flag_Inf.Motor_Control_Mode=1;
               }
            }
            if(Manual_Flag_Inf.stop_flag==1){PwmInfNode.MotoDuty=0;}
             //Manual_Flag_Inf.tft180_disable_flag=0;
            //if(fabs(drive_remote_mode-190)<10&&Road_state!=PREPARE_START) Manual_Flag_Inf.tft180_disable_flag=1;
            //else if(fabs(drive_remote_mode-1790)<10) Manual_Flag_Inf.tft180_disable_flag=0;
            if((CarStatusNode.write_lock==0)&&(fabs(button_remote-190)<10||fabs(button_remote-1790)<10)){
                //第一次得到信号
                CarStatusNode.write_lock=1;//1为开锁
                CarStatusNode.temp_but_change=button_remote;//第一次赋值
            }
            //采点重测
            //if(fabs(button_remote-190)<10&&(!CarStatusNode.write_lock)){CarStatusNode.write_lock=1;}
            if(((fabs(button_remote-190)<10&&fabs(CarStatusNode.temp_but_change-1790)<10)||(fabs(CarStatusNode.temp_but_change-190)<10&&fabs(button_remote-1790)<10))&&CarStatusNode.write_lock)
            {
               //if(CarStatusNode.forced_write_count==0||EncoderData.Roll-EncoderData.Last_Point_Roll>25)
//                if(CarStatusNode.forced_write_count==0)
                {
                    door=1;
                    //CarStatusNode.temp_but_change=button_remote;

                }
            }
            if(door==1){//启动遥控控制方向
                if (servo_remote_duty > 10&&uart_receiver.state)  //只在信号在有效区间才进行控制
                            {
                                if(servo_remote_duty<=610) servo_remote_duty=668;else if(servo_remote_duty>=1668) servo_remote_duty=1668;
                                CarStatusNode.expyaw=CarStatusNode.yaw-(servo_remote_duty-1168)/1000*60;
                                if (CarStatusNode.expyaw<0)  // 归一0~360
                                    CarStatusNode.expyaw += 360;
                                if (CarStatusNode.expyaw>360)
                                    CarStatusNode.expyaw -= 360;
                            }else CarStatusNode.expyaw=CarStatusNode.yaw;
            }
            break;
        case 1:
            door=0;
            //舵机控制  占空比大  舵机往左
            PwmInfNode.MotoDuty=0;//初始保护
            if (servo_remote_duty > 10&&uart_receiver.state)  //只在信号在有效区间才进行控制
            {
                if(servo_remote_duty<=610) servo_remote_duty=668;else if(servo_remote_duty>=1668) servo_remote_duty=1668;
                CarStatusNode.expyaw=CarStatusNode.yaw-(servo_remote_duty-1168)/1000*60;
                if (CarStatusNode.expyaw<0)  // 归一0~360
                    CarStatusNode.expyaw += 360;
                if (CarStatusNode.expyaw>360)
                    CarStatusNode.expyaw -= 360;
            }else CarStatusNode.expyaw=CarStatusNode.yaw;
            if (motor_remote_duty > 500&&uart_receiver.state&& fabs(motor_remote_duty-1170)*10>200 )  // if (motor_remote_duty != 0 &&  motor_remote_duty<190 && motor_remote_duty > 120)  //只在信号在有效区间才进行控制
            {
                PwmInfNode.MotoDuty = (fabs(motor_remote_duty-1184))*40;
                if(PwmInfNode.MotoDuty>6800) PwmInfNode.MotoDuty=6800;
            }else
            {
                PwmInfNode.MotoDuty=0;
            }
            /*采集特殊点*/
            //int temp_special_button;
            //防止初次进入就进行打点servo_remote_duty > 10表示有信号
            if((CarStatusNode.write_lock==0)&&(fabs(button_remote-190)<10||fabs(button_remote-1790)<10)){
                //第一次得到信号
                CarStatusNode.write_lock=1;//1为开锁
                CarStatusNode.temp_but_change=button_remote;//第一次赋值
            }
            //采点重测
            //if(fabs(button_remote-190)<10&&(!CarStatusNode.write_lock)){CarStatusNode.write_lock=1;}
            if(((fabs(button_remote-190)<10&&fabs(CarStatusNode.temp_but_change-1790)<10)||(fabs(CarStatusNode.temp_but_change-190)<10&&fabs(button_remote-1790)<10))&&CarStatusNode.write_lock)
            {
               //if(CarStatusNode.forced_write_count==0||EncoderData.Roll-EncoderData.Last_Point_Roll>25)
//                if(CarStatusNode.forced_write_count==0)
                {
                    CarStatusNode.special_point_write_flag=1;
                    CarStatusNode.temp_but_change=button_remote;
                    //CarStatusNode.but_change_flag=button_remote;//每轮重新赋值
                    //CarStatusNode.write_lock=0;
                   // EncoderData.Last_Point_Roll=EncoderData.Roll;
                }
            }
//            CarStatusNode.write_lock=1;
            /*调轮子方向*/
            if(fabs(drive_remote_mode-190)<10) PwmInfNode.MotoDir = 0;
            else if(fabs(drive_remote_mode-1790)<10) PwmInfNode.MotoDir = 1;
            break;

        case 2:
            if(Manual_Flag_Inf.Motor_Control_Mode)
              {
                  if (motor_remote_duty > 500&&uart_receiver.state&& fabs(motor_remote_duty-1170)*10>200 )
                  {
                               PwmInfNode.MotoDuty= (fabs(motor_remote_duty-1184))*10;
                               if(PwmInfNode.MotoDuty>6800) PwmInfNode.MotoDuty=6800;
                   }else

                  {
                      PwmInfNode.MotoDuty=0;
                  }
                  if(fabs(drive_remote_mode-190)<10) PwmInfNode.MotoDir = 0;
                  else if(fabs(drive_remote_mode-1790)<10) PwmInfNode.MotoDir = 1;
              }

              //强制保护 自寻靠方向遥控
              if(button_remote>100&&(1==uart_receiver.state)){//有信号
                  if(fabs(servo_remote_duty-1184)>150){PwmInfNode.MotoDuty=0;
                   Manual_Flag_Inf.Motor_Control_Mode=1;
                 }
              }
              if(Manual_Flag_Inf.stop_flag==1){PwmInfNode.MotoDuty=0;}
               //Manual_Flag_Inf.tft180_disable_flag=0;
              //if(fabs(drive_remote_mode-190)<10&&Road_state!=PREPARE_START) Manual_Flag_Inf.tft180_disable_flag=1;
              //else if(fabs(drive_remote_mode-1790)<10) Manual_Flag_Inf.tft180_disable_flag=0;
              break;

        case 3:
            //Manual_Flag_Inf.tft180_disable_flag=0;

            break;
        default:
            break;
    }
    if (Manual_Flag_Inf.remotecontrol == 3)  //结束标志
        PwmInfNode.MotoDuty = 0;//0
    gpio_set(MotorDirPin,PwmInfNode.MotoDir);  //调节方向
    //int speed=0.12*Basic[STRAIGHT_ROAD].expect_speed;//calculate_speed(speed);
    MotoPWMSet(PwmInfNode.MotoDuty);  //设置占空比
}
void NeuralPID_Control(void){
    static float pidout;static u8 flag=0;static NeuralNetworkPIDController controller;
    if(flag==0){//static NeuralNetworkPIDController controller;
    init_controller(&controller, StraightPID.kp, 0.0, StraightPID.kd, 0.3);flag++;}
    CarStatusNode.expyaw_error=-Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw);//添加负号
    if(Road_state==PRE_S_SHAPE||Road_state==S_SHAPE_ROAD)
            {   pidout = CalcPosiPidOut(&S_ShapePID,0,CarStatusNode.expyaw_error)/8;//8
               // pidout = CarStatusNode.Last_Servoout_Weight*pidout+(1-CarStatusNode.Last_Servoout_Weight)*CalcPosiPidOut(&StraightPID,0,CarStatusNode.expyaw_error)/10;
            }
    else if(Road_state==SHARP_TURN){
                pidout = CalcPosiPidOut(&sharpPID,0,CarStatusNode.expyaw_error)/8;
            }
    else{
        pidout = compute(&controller, 0, CarStatusNode.expyaw_error);
    }
    PwmInfNode.ServoDuty = PwmInfNode.ServoMid-pidout;
        //舵机控制
    ServoPWMSet();

}
//模糊pid控制  暂时只对 STRAIGHT_ROAD 生效调用函数即可
void fuzzyPID_Control(void)
{   static float pidout;
    if(Manual_Flag_Inf.subject_mode==1)//冲刺！
                        {//Unify_Yaw(CarStatusNode.start_yaw-180)//科目一的航向只以掉头为准
                        sub1_get_expect_angle();//也就是说科目一是以航向作为状态
                     }
    CarStatusNode.expyaw_error=-Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw);//添加负号
    //死区
    if(abs(CarStatusNode.expyaw_error)<=0.03)CarStatusNode.expyaw_error=0;
    //调参位于pid_vector[0]参数中  ，其中数据对应内容可以查看  PID  结构体（直接OD） 调参找-》（直接OD）  fuzzy_pid_params
//    if(Road_state==STRAIGHT_ROAD)
//    {pidout = fuzzy_pid_control(CarStatusNode.expyaw_error, 0, pid_vector[0]);}
//    else
    //其他情况就不用模糊控制了

        pidout = CalcPosiPidOut(&S_ShapePID,0,CarStatusNode.expyaw_error)/8;

    //pid输出限幅
    if(pidout <-150)pidout = -150;else if (pidout > 150)pidout = 150;
    PwmInfNode.ServoDuty = PwmInfNode.ServoMid-pidout;
    //舵机控制
    ServoPWMSet();
}
//角度闭环控制
void AngleClose_Control()
{
    static float pidout;
    CarStatusNode.expyaw_error=-Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw);//添加负号
//    if(Road_state==STRAIGHT_ROAD)
//    {
//        pidout = CarStatusNode.Last_Servoout_Weight*pidout+(1-CarStatusNode.Last_Servoout_Weight)*CalcPosiPidOut(&StraightPID,0,CarStatusNode.expyaw_error)/10;
//    }
//    else
//    {
//        pidout = CalcPosiPidOut(&S_ShapePID,0,CarStatusNode.expyaw_error)/10;
//    }
//    PwmInfNode.ServoDuty = PwmInfNode.ServoMid-pidout;
        //pid 分类设置
        if(Road_state==PRE_S_SHAPE||Road_state==S_SHAPE_ROAD)
        {   pidout = CalcPosiPidOut(&S_ShapePID,0,CarStatusNode.expyaw_error)/8;//8
           // pidout = CarStatusNode.Last_Servoout_Weight*pidout+(1-CarStatusNode.Last_Servoout_Weight)*CalcPosiPidOut(&StraightPID,0,CarStatusNode.expyaw_error)/10;
        }else if(Road_state==PRE_LAWN||Road_state==LAWN){
            pidout = CalcPosiPidOut(&LawnPID,0,CarStatusNode.expyaw_error)/10;
        }else if(Road_state==PRE_BUMPY_ROAD||Road_state==BUMPY_ROAD){
            pidout = CalcPosiPidOut(&bumpyPID,0,CarStatusNode.expyaw_error)/8;
        }else if(Road_state==SHARP_TURN){
            pidout = CalcPosiPidOut(&sharpPID,0,CarStatusNode.expyaw_error)/8;
        }
        else
        {   //直行pid
            pidout = CarStatusNode.Last_Servoout_Weight*pidout+(1-CarStatusNode.Last_Servoout_Weight)*CalcPosiPidOut(&StraightPID,0,CarStatusNode.expyaw_error)/10;
        }
        PwmInfNode.ServoDuty = PwmInfNode.ServoMid-pidout;
    //舵机控制
    ServoPWMSet();
}
/**
 * @description: IMU串级控制
 * @Author:  Oldartist
 * @param:   void
 * @return:  void
 *
 */
//float Inner_in,Inner_out;
//float pidout;
void Cascade_Control(void)//串级pid
{
    float Inner_in,Inner_out;
//    float Outer_in,Outer_out;
    float pidout;
//CarStatusNode.expyaw=
    CarStatusNode.expyaw_error=-Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw);//添加负号
    //BMI.gyro_Z 左转为+ 右转为-
    //error为正 向右打 Inner_in为负
    //error为负 向左打 Inner_in为正
    Inner_in=CalcPosiPidOut(&Cascade_outer_PID,0,CarStatusNode.expyaw_error)/100;//期望角速度
    Inner_out=BMI.gyro_Z*10;//实际角速度
    pidout=CalcPosiPidOut(&Cascade_inner_PID,Inner_in,Inner_out);
    PwmInfNode.ServoDuty=PwmInfNode.ServoMid-pidout;
    ServoPWMSet();
}
void Cascade_Zerogyro_Z_Control(void)//串级pid
{
    float Inner_in,Inner_out;
    float pidout;
    Inner_in=0;//期望角速度
    Inner_out=BMI.gyro_Z*10;//实际角速度
    pidout=CalcPosiPidOut(&Cascade_inner_PID,Inner_in,Inner_out);
    PwmInfNode.ServoDuty=PwmInfNode.ServoMid+pidout;
    ServoPWMSet();
}
//遥控器舵机通道转换
//float map_steering(float ch_value) {
//    // 计算公式：(当前通道值 - 最小值) * (舵机最大占空比 - 舵机最小占空比) / (最大通道值 - 最小通道值) + 舵机最小占空比
//    ch_value=2408-ch_value;
//    return (float)((ch_value - STEERING_MIN) * (PwmInfNode.ServoMax - PwmInfNode.ServoMin) / (STEERING_MAX - STEERING_MIN) + PwmInfNode.ServoMin);
//}


