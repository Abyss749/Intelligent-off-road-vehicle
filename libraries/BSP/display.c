/*********************************************************************************************************************
 * COPYRIGHT NOTICE
 *中国计量大学.赛博智能车实验室
 * All rights reserved.
 * @file            display.h
 * @author          Xiangyu Li
 * @Software        ADS v1.2.2
 * @Target core     TC364DP
 * @date            2021-1-1
 ********************************************************************************************************************/

#include"display.h"
//用户界面使用变量初始化
DataShowVarCfgNode DataShowVar;
void Show_State(LineStatusNode Linenum,uint16 x)
{
    switch(Road_state)
    {
        //等待开始
        case PREPARE_START:
            DisplayStr(x, row(Linenum), "PREPARE");
            break;
        //助跑同步
        case SYNCHRONIZED_YAW:
            DisplayStr(x,row(Linenum),"SYNCHRONIZED");
            break;
        //直道
        case STRAIGHT_ROAD:
            DisplayStr(x,row(Linenum),"STRAIGHT");
            break;
        //坡道
        case PRE_HILL:
            DisplayStr(x,row(Linenum),"PRE_HILL");
            break;
        case HILL:
            DisplayStr(x,row(Linenum),"HILL");
            break;
        //急转弯
        case PRE_SHARP:
            DisplayStr(x,row(Linenum),"PRE_SHARP");
            break;
        case SHARP_TURN:
            DisplayStr(x,row(Linenum),"SHARP");
            break;
        //绕锥桶
        case PRE_WRAPPING:
            DisplayStr(x,row(Linenum),"PRE_WRAPPING");
            break;
        case WRAPPING_BARREL:
            DisplayStr(x,row(Linenum),"WRAPPING");
            break;
        //S弯
        case PRE_S_SHAPE:
            DisplayStr(x,row(Linenum),"PRE_S_SHAPE");
            break;
        case S_SHAPE_ROAD:
            DisplayStr(x,row(Linenum),"S_SHAPE");
            break;
        case PRE_END:
            DisplayStr(x,row(Linenum),"PRE_END");
            break;
        default:
            break;
    }
}
void AppDataShowInit(void)
{
  DataShowVar.DataMenuValue=PAGE_1;
  DataShowVar.LineValue=LINE2;
}
void SwitchFunction()
{
    SwitchMessage.SwitchValue=SwitchScan();
    switch(SwitchMessage.SwitchValue)
    {
        case SWITCH1_ON:
            Manual_Flag_Inf.Overall_Show_Mode=1;
            break;
        case SWITCH2_ON:
            Manual_Flag_Inf.Overall_Show_Mode=2;
            break;
        case SWITCH3_ON:
            Manual_Flag_Inf.Overall_Show_Mode=3;
            break;
        case SWITCH4_ON:
            Manual_Flag_Inf.Overall_Show_Mode=4;
            break;
        case SWITCH5_ON:
            Manual_Flag_Inf.Overall_Show_Mode=5;
            break;
        case SWITCH6_ON:
            break;
        case SWITCH7_ON:
            break;
        case SWITCH8_ON:
            break;
        default:
            Manual_Flag_Inf.Overall_Show_Mode=0;
    }

}
/*
*  Function'[ Name : FunctionSelection
*  Author : LinXiaozhu
*  Function Brief : 更改所在行，所在页
*/
void FunctionSelection()
{
  KeyMessage.KeyValue = KeyScan();
  switch(KeyMessage.KeyValue)
  {
  case KEY_NULL:break;

  case KEY_MID:
      {
          if(!Manual_Flag_Inf.Overall_Show_Mode)
          {   int temp;
              if(DataShowVar.DataMenuValue == PAGE_1)
                { temp =DataShowVar.LineValue;
                  DataShowVar.DataMenuValue = temp;
                  DataShowVar.LineValue = LINE1;
                  system_delay_ms(200);
                  DisplayCls(BLACK);
                }
                else
                { temp=DataShowVar.DataMenuValue;//学长写的不知道啥意思
                  DataShowVar.LineValue = temp;
                  DataShowVar.DataMenuValue = PAGE_1;
                  system_delay_ms(200);
                  DisplayCls(BLACK);
                }
          }
      }
        break;

  case KEY_UP:
      {
          if(DataShowVar.LineValue == LINE1)
              DataShowVar.LineValue = LINE15;
          else
              DataShowVar.LineValue--;
          system_delay_ms(200);
          DisplayCls(BLACK);
      }break;
  case KEY_DOWN:
      {
          if(DataShowVar.LineValue == LINE15)
              DataShowVar.LineValue = LINE1;
          else
              DataShowVar.LineValue++;
          system_delay_ms(200);
          DisplayCls(BLACK);
      }break;
  case KEY_RIGHT:
      system_delay_ms(200);
      break;
  case KEY_LEFT:
      system_delay_ms(200);
      break;
  }
}

void UniDisplay(void){
    ips114_draw_line(0,DataShowVar.LineValue*8,154,DataShowVar.LineValue*8,RGB565_GREEN);
    ips114_draw_line(0,DataShowVar.LineValue*8+8,154,DataShowVar.LineValue*8+8,RGB565_GREEN);
    ips114_draw_line(0,DataShowVar.LineValue*8,0,DataShowVar.LineValue*8+8,RGB565_GREEN);
    ips114_draw_line(154,DataShowVar.LineValue*8,154,DataShowVar.LineValue*8+8,RGB565_GREEN);
    static int show_mode=0;static int donghua=0;
    LineStatusNode LineVar;
    LineVar=LINE1;
    /* Line04*/ DisplayStr(0,row(LineVar),"Show_Mode");
        switch(show_mode){
            case 0:
                DisplayStr(80,row(LineVar),"Over_show");break;
            case 1:
                DisplayStr(80,row(LineVar),"Simple");break;
            case 2:
                DisplayStr(80,row(LineVar),"STATE_PRE");break;
            case 3:
                DisplayStr(80,row(LineVar),"PICTURE");break;
        }
        donghua++;donghua%=60;

    /* Line05*/ LineVar++;DisplayStr(0,row(LineVar),"       Confirm        ");

    ////////////////////总体调试部分////////////////////////
        switch(DataShowVar.LineValue)
        {
            case LINE1:
                if(KeyMessage.KeyValue==KEY_RIGHT)
                    show_mode+=1;show_mode=show_mode%4;
                if(KeyMessage.KeyValue==KEY_LEFT)
                    show_mode-=1;show_mode=show_mode%4;break;
            case LINE2:
               if(donghua>30) DisplayStr(0,row(LineVar),"  ---->Confirm<----   ");
               if(donghua<=30)DisplayStr(0,row(LineVar),"---->  Confirm  <---- ");
               if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT||KeyMessage.KeyValue==KEY_MID)
                   Manual_Flag_Inf.Overall_Show_Mode=show_mode;break;
            default: break;
        }

}

/*
*  Function Name : OledDisplay
*  Author : LinXiaozhu
*  Function Brief : OLED显示各项参数以及图像
*/
void OledDisplay(void)//最多的一集
{
    ips114_draw_line(0,DataShowVar.LineValue*8,154,DataShowVar.LineValue*8,RGB565_GREEN);
    ips114_draw_line(0,DataShowVar.LineValue*8+8,154,DataShowVar.LineValue*8+8,RGB565_GREEN);
    ips114_draw_line(0,DataShowVar.LineValue*8,0,DataShowVar.LineValue*8+8,RGB565_GREEN);
    ips114_draw_line(154,DataShowVar.LineValue*8,154,DataShowVar.LineValue*8+8,RGB565_GREEN);
  /******参数界面******/
  switch(DataShowVar.DataMenuValue)
  {
    LineStatusNode LineVar;
  /*主菜单*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_1:
  {
    DisplayStr(70, row(LINE2)," 1.PWM");
    DisplayStr(70, row(LINE3)," 2.IMU");
    DisplayStr(70, row(LINE4)," 3.GPS");
    DisplayStr(70, row(LINE5)," 4.ANGLE");
    DisplayStr(70, row(LINE6)," 5.EXPECT");
    DisplayStr(70, row(LINE7)," 6.AUTO_POINT");
    DisplayStr(70, row(LINE8)," 7.SPECIAL");
    DisplayStr(70, row(LINE9)," 8.PID");
    DisplayStr(70, row(LINE10)," 9.AXIS");
    DisplayStr(70, row(LINE11)," 10.STATE");
    DisplayStr(70, row(LINE12)," 11.FORCED");
    DisplayStr(70, row(LINE13)," 12.ESTMATE");
    DisplayStr(70, row(LINE14)," 13.REMOTE&MOD");
    DisplayStr(70, row(LINE15)," 14.FATFS");

  }
    break;
    /*显示--PWM信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_2:
  {
              LineVar = LINE1;
        /* Line01*/ DisplayStr(0,row(LineVar),"#PWM#");
        if(!Manual_Flag_Inf.Pwm_Show_Mode)//随变数据
        {
            DisplayStr(80,row(LineVar),"Online Data");
        /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"MotoDuty");       DisplayFloat(80,row(LineVar),PwmInfNode.MotoDuty,4,1);
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"MotoDir");        DisplayFloat(80,row(LineVar),PwmInfNode.MotoDir,2,1);
        /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"ServoDuty");      DisplayFloat(80,row(LineVar),PwmInfNode.ServoDuty,4,1);
//uart_receiver.channel[0]
        /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Remote_POW");     DisplayFloat(80,row(LineVar),motor_remote_duty,5,1);
        /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Remote_SER");     DisplayFloat(80,row(LineVar),servo_remote_duty,5,1);
        /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Remote_DIR");     DisplayFloat(80,row(LineVar),drive_remote_mode,3,1);
        /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"Remote_BUT");     DisplayFloat(80,row(LineVar),button_remote,3,1);
        /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"CH_Servo");     DisplayFloat(80,row(LineVar),uart_receiver.channel[0],5,1);
        /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"recive_flag");     DisplayFloat(80,row(LineVar),uart_receiver.state,3,1);

        }
        else//定值数据
        {
            DisplayStr(80,row(LineVar),"Set Data");
        /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"ServoMax");       DisplayFloat(80,row(LineVar),PwmInfNode.ServoMax,3,1);
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"ServoMid");       DisplayFloat(80,row(LineVar),PwmInfNode.ServoMid,3,1);
        /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"ServoMin");       DisplayFloat(80,row(LineVar),PwmInfNode.ServoMin,3,1);
        }
  }
    break;
    /*显示--IMU信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_3:
  {
      LineVar = LINE1;
      if(!Manual_Flag_Inf.Imu_Show_Mode)
      {
          /* Line01*/ DisplayStr(0,row(LineVar),"#IMU#");            DisplayStr(80,row(LineVar),"Data");
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"IMU_To_Forth");     DisplayInt(80,row(LineVar),Manual_Flag_Inf.IMU_To_Forth_Flag,1);
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Gyro_X");           DisplayFloat(80,row(LineVar),BMI.gyro_X,2,3);
          /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Gyro_Y");           DisplayFloat(80,row(LineVar),BMI.gyro_Y,2,3);
          /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Gyro_Z");           DisplayFloat(80,row(LineVar),BMI.gyro_Z,2,3);
          /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Acc_X");            DisplayFloat(80,row(LineVar),BMI.acc_X,2,3);
          /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Acc_Y");            DisplayFloat(80,row(LineVar),BMI.acc_Y,2,3);
          /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Acc_Z");            DisplayFloat(80,row(LineVar),BMI.acc_Z,2,3);
          /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Cmps_X");           DisplayFloat(80,row(LineVar),HMC.cmps_X,3,3);
          /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Cmps_Y");           DisplayFloat(80,row(LineVar),HMC.cmps_Y,3,3);
          /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"Cmps_Z");           DisplayFloat(80,row(LineVar),HMC.cmps_Z,3,3);
      }else
      {
          /* Line01*/ DisplayStr(0,row(LineVar),"#IMU#");            DisplayStr(80,row(LineVar),"Cor_Data");
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Get_ZeroDrift");    DisplayInt(80,row(LineVar),Manual_Flag_Inf.Gyro_Getzerodrift_Flag,1);
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Get_Calibration");  DisplayInt(80,row(LineVar),Manual_Flag_Inf.Acc_GetCalibration_Flag,1);
          /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Gyro_X_Cor");       DisplayFloat(80,row(LineVar),BMI.gyro_X_cor,2,5);
          /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Gyro_Y_Cor");       DisplayFloat(80,row(LineVar),BMI.gyro_Y_cor,2,5);
          /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Gyro_Z_Cor");       DisplayFloat(80,row(LineVar),BMI.gyro_Z_cor,2,5);
          /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"kx:");              DisplayFloat(20,row(LineVar),BMI.kx,2,3);
                                 DisplayStr(60,row(LineVar),"bx:");             DisplayFloat(80,row(LineVar),BMI.bx,2,3);
          /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"ky:");              DisplayFloat(20,row(LineVar),BMI.ky,2,3);
                                 DisplayStr(60,row(LineVar),"by:");             DisplayFloat(80,row(LineVar),BMI.by,2,3);
          /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"kz:");              DisplayFloat(20,row(LineVar),BMI.kz,2,3);
                                 DisplayStr(60,row(LineVar),"bz:");             DisplayFloat(80,row(LineVar),BMI.bz,2,3);

          /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"maxx:");            DisplayFloat(30,row(LineVar),max_x,2,1);
                                 DisplayStr(60,row(LineVar),"minx:");           DisplayFloat(90,row(LineVar),min_x,2,1);
          /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"maxy:");            DisplayFloat(30,row(LineVar),max_y,2,1);
                                 DisplayStr(60,row(LineVar),"miny:");           DisplayFloat(90,row(LineVar),min_y,2,1);
          /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"maxz:");            DisplayFloat(30,row(LineVar),max_z,2,1);
                                 DisplayStr(60,row(LineVar),"maxz:");           DisplayFloat(90,row(LineVar),min_z,2,1);
      }

  }
    break;
    /*显示--GPS信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_4:
  {
          LineVar = LINE1;
          if(!Manual_Flag_Inf.Gps_Show_Mode)
          {
              /* Line01*/ DisplayStr(0,row(LineVar),"#GPS#");                      DisplayStr(80,row(LineVar),"Raw_Data");
              /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Latitude");        DisplayFloat(80,row(LineVar),GPSInfNode.latitude_Degree,3,6);
              /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Longitude");       DisplayFloat(80,row(LineVar),GPSInfNode.longitude_Degree,3,6);
              /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Lati_cored");      DisplayFloat(80,row(LineVar),CarStatusNode.gpsX,3,6);
              /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Long_cored");      DisplayFloat(80,row(LineVar),CarStatusNode.gpsY,3,6);
              /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"expx");        DisplayFloat(80,row(LineVar),CarStatusNode.expx,3,6);
              /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"expy");       DisplayFloat(80,row(LineVar),CarStatusNode.expy,3,6);
              /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"ms");              DisplayInt(80,row(LineVar),gps_tau1201.time.ms,3);
              /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"La_Degree");       DisplayInt(80,row(LineVar),gps_tau1201.latitude_degree,5);
              /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"La_Cent");         DisplayInt(80,row(LineVar),gps_tau1201.latitude_cent,5);
              /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"La_Second");       DisplayInt(80,row(LineVar),gps_tau1201.latitude_second,5);
              /* Line10*/ //LineVar++; DisplayStr(0,row(LineVar),"Lo_Degree");       DisplayInt(80,row(LineVar),gps_tau1201.longitude_degree,5);
              /* Line11*/// LineVar++; DisplayStr(0,row(LineVar),"Lo_Cent");         DisplayInt(80,row(LineVar),gps_tau1201.longitude_cent,5);
              /* Line12*/ //LineVar++; DisplayStr(0,row(LineVar),"Lo_Second");       DisplayInt(80,row(LineVar),gps_tau1201.longitude_second,5);
              /* Line13*/ LineVar++; DisplayStr(0,row(LineVar),"Weixing_NUM");     DisplayInt(80,row(LineVar),gps_tau1201.satellite_used,5);
          }else
          {
          /* Line01*/ DisplayStr(0,row(LineVar),"#GPS#");                           DisplayStr(80,row(LineVar),"Special_Data");
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"startx   ");            DisplayFloat(80,row(LineVar),TrackInfNode.startx,3,6);
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"starty   ");            DisplayFloat(80,row(LineVar),TrackInfNode.starty,3,6);
          /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Rec_startx");           DisplayFloat(80,row(LineVar),TrackInfNode.Record_startx,3,6);
          /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Rec_starty");           DisplayFloat(80,row(LineVar),TrackInfNode.Record_starty,3,6);
          /* Line06*/ //LineVar++; DisplayStr(0,row(LineVar),"Weixing_NUM");          DisplayFloat(80,row(LineVar),TrackInfNode.Start_cor_x,3,6);//gps_tau1201
          /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Start_cor_x");          DisplayFloat(80,row(LineVar),TrackInfNode.Start_cor_x,3,6);
          /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Start_cor_y");          DisplayFloat(80,row(LineVar),TrackInfNode.Start_cor_y,3,6);
//Manual_Flag_Inf.Start_Get_startpoint=1;
          /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Gps_Cor_Flag");         DisplayInt(80,row(LineVar),Manual_Flag_Inf.Point_Corret_Flag,1);
          /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Start_Get");            DisplayInt(80,row(LineVar),Manual_Flag_Inf.Start_Get_startpoint,1);
          /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Getting_Startp");       DisplayInt(80,row(LineVar),Manual_Flag_Inf.Getting_startpoint,1);
          /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"Got_startpoint");       DisplayInt(80,row(LineVar),Manual_Flag_Inf.Got_startpoint_Flag,1);

          /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"EndX");                 DisplayFloat(80,row(LineVar),TrackInfNode.endx,3,6);
          /* Line13*/ LineVar++; DisplayStr(0,row(LineVar),"EndY");                 DisplayFloat(80,row(LineVar),TrackInfNode.endy,3,6);

          }
  }
    break;
    /*显示--角度信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_5:
  {
              LineVar = LINE1;
          /* Line01*/ DisplayStr(0,row(LineVar),"#ANGLE#");
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"FusionYaw");            DisplayFloat(80,row(LineVar),CarStatusNode.yaw,3,3);
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"ImuYaw");               DisplayFloat(80,row(LineVar),CarStatusNode.imuYaw,3,3);
          /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"ImuPitch");             DisplayFloat(80,row(LineVar),CarStatusNode.imuPitch,3,3);
          /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"ImuRoll");              DisplayFloat(80,row(LineVar),CarStatusNode.imuRoll,3,3);
          /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"CompassYaw");           DisplayFloat(80,row(LineVar),CarStatusNode.compassYaw,3,3);
          /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"GpsYaw");               DisplayFloat(80,row(LineVar),GPSInfNode.direction,3,3);
          /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"expyaw");           DisplayFloat(80,row(LineVar),CarStatusNode.expyaw,3,3);
          /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Start_Yaw");            DisplayFloat(80,row(LineVar),CarStatusNode.start_yaw,3,3);

          /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Wrap_pattern");
          switch(RadiusClosed_pattern)
          {
              case Clockwise:
                  DisplayStr(80,row(LineVar),"Clock");
                  break;
              case Counterclockwise:
                  DisplayStr(80,row(LineVar),"Counterclock");
                  break;
          }
          /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"Cal_Plasmids");         DisplayInt(80,row(LineVar),CarStatusNode.Cal_Rotation_Angle_flag,1);
          /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"Plasmids_rotation");    DisplayFloat(80,row(LineVar),CarStatusNode.Plasmids_rotation,3,3);
          /* Line13*/ LineVar++; DisplayStr(0,row(LineVar),"Cal_RotYaw");           DisplayInt(80,row(LineVar),CarStatusNode.Cal_Rotation_yaw_flag,1);
          /* Line14*/ LineVar++; DisplayStr(0,row(LineVar),"rotation_yaw");         DisplayFloat(80,row(LineVar),CarStatusNode.rotation_yaw,3,3);

          /* Line15*/ LineVar++; DisplayStr(0,row(LineVar),"GPSIMU_Cor");           DisplayFloat(80,row(LineVar),CarStatusNode.GPSIMUYaw_CorK,1,3);

  }
    break;
    /*显示--期望信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_6:
  {
              LineVar = LINE1;
    /* Line02*/  DisplayStr(0,row(LineVar),"#EXPECT#");
    /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"ExpYaw");                 DisplayFloat(80,row(LineVar),CarStatusNode.expyaw,3,3);
    /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Exp_error");              DisplayFloat(80,row(LineVar),CarStatusNode.expyaw_error,3,3);
    /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"NextExpYaw");             DisplayFloat(80,row(LineVar),CarStatusNode.nextexpyaw,3,3);
    /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"NextExp_error");          DisplayFloat(80,row(LineVar),CarStatusNode.nextexpyaw_error,3,3);
    /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Exp_NextExp_error");      DisplayFloat(80,row(LineVar),CarStatusNode.exp_nextexpyaw_error,3,3);
    /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"ExpX");                   DisplayFloat(80,row(LineVar),CarStatusNode.expx,3,6);
    /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"ExpY");                   DisplayFloat(80,row(LineVar),CarStatusNode.expy,3,6);
    /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"NextExpX");               DisplayFloat(80,row(LineVar),CarStatusNode.nextexpx,3,6);
    /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"NextExpY");               DisplayFloat(80,row(LineVar),CarStatusNode.nextexpy,3,6);
    /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"Read_count");             DisplayInt(80,row(LineVar),CarStatusNode.Read_count,4);

  }
    break;
    /*显示--自动生成点信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_7:
  {
          LineVar = LINE1;
          /* Line01*/DisplayStr(0,row(LineVar),"#AUTO_POINT#");
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Direction");
          switch(RecordNode.direction)
          {
              case North:
                  DisplayStr(80,row(LineVar),"North");
                  break;
              case East:
                  DisplayStr(80,row(LineVar),"East");
                  break;
              case South:
                  DisplayStr(80,row(LineVar),"South");
                  break;
              case West:
                  DisplayStr(80,row(LineVar),"West");
                  break;
              case Random_Direciton:
                  DisplayStr(80,row(LineVar),"Random");
                  break;
          }
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Direction");                    DisplayInt(80,row(LineVar),RecordNode.DirectionInt,1);
          if(RecordNode.direction!=Random_Direciton)
          {
              /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"degree_left");              DisplayFloat(80,row(LineVar),RecordNode.degree_left,3,6);
              /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"degree_Barrel");            DisplayFloat(80,row(LineVar),RecordNode.degree_Barrel,3,6);
              /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"degree_right");             DisplayFloat(80,row(LineVar),RecordNode.degree_right,3,6);
              /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Start_degree");             DisplayFloat(80,row(LineVar),RecordNode.Start_degree,3,6);
              /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Sharp_degree");             DisplayFloat(80,row(LineVar),RecordNode.Sharp_degree,3,6);
          }
  }
    break;
    /*显示--特殊点信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_8:
  {
      LineVar = LINE1;
      /* Line01*/DisplayStr(0,row(LineVar),"#SPECIAL#");                          DisplayInt(80,row(LineVar),Manual_Flag_Inf.Special_Show_Mode,1);
      /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Special_Write");          DisplayInt(80,row(LineVar),CarStatusNode.special_point_write_flag,1);
      /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"F_W_Count");              DisplayInt(80,row(LineVar),CarStatusNode.forced_write_count,2);
      /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Start_x");                DisplayFloat(80,row(LineVar),TrackInfNode.startx,3,6);
      /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Start_y");                DisplayFloat(80,row(LineVar),TrackInfNode.starty,3,6);
      //纯显示部分
      switch(StateSet.Status_Order[Manual_Flag_Inf.Special_Show_Mode])
      {
          case HILL_NUM:
              LineVar++; DisplayStr(0,row(LineVar),"Hillin_x");    DisplayFloat(80,row(LineVar),StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"Hillin_y");    DisplayFloat(80,row(LineVar),StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][1],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"Hillout_x");   DisplayFloat(80,row(LineVar),StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"Hillout_y");   DisplayFloat(80,row(LineVar),StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][1],3,6);
              break;
          /////////新增
          case BUMPY_NUM:
              LineVar++; DisplayStr(0,row(LineVar),"BUMPYin_x");    DisplayFloat(80,row(LineVar),StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"BUMPYin_y");    DisplayFloat(80,row(LineVar),StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][1],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"BUMPYout_x");   DisplayFloat(80,row(LineVar),StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"BUMPYout_y");   DisplayFloat(80,row(LineVar),StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][1],3,6);
              break;
          case BRIDGE_NUM:
              LineVar++; DisplayStr(0,row(LineVar),"BRIDGEin_x");    DisplayFloat(80,row(LineVar),StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"BRIDGEin_y");    DisplayFloat(80,row(LineVar),StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][1],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"BRIDGEout_x");   DisplayFloat(80,row(LineVar),StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"BRIDGEout_y");   DisplayFloat(80,row(LineVar),StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][1],3,6);
              break;
          case LAWN_NUM:
              LineVar++; DisplayStr(0,row(LineVar),"LAWNin_x");    DisplayFloat(80,row(LineVar),StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"LAWNin_y");    DisplayFloat(80,row(LineVar),StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][1],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"LAWNout_x");   DisplayFloat(80,row(LineVar),StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"LAWNout_y");   DisplayFloat(80,row(LineVar),StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][1],3,6);
              break;
          case SHARP_NUM:
              LineVar++; DisplayStr(0,row(LineVar),"sharp1_x");    DisplayFloat(80,row(LineVar),StateSet.sharp_data.Sharp_Point[0][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"sharp1_y");    DisplayFloat(80,row(LineVar),StateSet.sharp_data.Sharp_Point[0][1],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"sharp2_x");    DisplayFloat(80,row(LineVar),StateSet.sharp_data.Sharp_Point[1][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"sharp2_y");    DisplayFloat(80,row(LineVar),StateSet.sharp_data.Sharp_Point[1][1],3,6);
              break;
          case WRAP_NUM:
              LineVar++; DisplayStr(0,row(LineVar),"wrapr_x");    DisplayFloat(80,row(LineVar),StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"wrapr_y");    DisplayFloat(80,row(LineVar),StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][0][1],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"wrapl_x");    DisplayFloat(80,row(LineVar),StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][0],3,6);
              LineVar++; DisplayStr(0,row(LineVar),"wrapl_y");    DisplayFloat(80,row(LineVar),StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][1][1],3,6);
              break;
          case S_SHAPE_NUM:
              for(int i=0;i<10;i++)
              {
                  LineVar++;
                  DisplayInt(0,row(LineVar),i,2);
                  DisplayStr(12,row(LineVar),":");
                  DisplayFloat(18,row(LineVar),StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][i][0],3,6);
                  DisplayFloat(80,row(LineVar),StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[Manual_Flag_Inf.Special_Show_Mode]][i][1],3,6);
              }
              break;
      }

  }
    break;
    /*显示--PID信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_9:
  {
      LineVar = LINE1;
      /* Line01*/DisplayStr(0,row(LineVar),"#PID#");
      if(!Manual_Flag_Inf.Servo_Control_Mode)
      {
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Straight_Kp");          DisplayFloat(80,row(LineVar),StraightPID.kp,3,1);
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Straight_Kd");          DisplayFloat(80,row(LineVar),StraightPID.kd,3,1);
          /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"S_Shape_Kp");           DisplayFloat(80,row(LineVar),S_ShapePID.kp,3,1);
          /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"S_Shape_Kd");           DisplayFloat(80,row(LineVar),S_ShapePID.kd,3,1);
      }else
      {//&pid_vector[0]
          /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Inner_Kp");             DisplayFloat(80,row(LineVar),Cascade_inner_PID.kp,3,1);
          /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Inner_Kd");             DisplayFloat(80,row(LineVar),Cascade_inner_PID.kd,3,1);
          /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Outer_Kp");             DisplayFloat(80,row(LineVar),Cascade_outer_PID.kp,3,1);
          /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Outer_Kd");             DisplayFloat(80,row(LineVar),Cascade_outer_PID.kd,3,1);
      }
      /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Radius_Kp");                DisplayFloat(80,row(LineVar),Radius_Closed_PID.kp,3,1);
      /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Radius_Kd");                DisplayFloat(80,row(LineVar),Radius_Closed_PID.kd,3,1);
      /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"w_c");                      DisplayFloat(80,row(LineVar),LP_2Order_Filter_struct.omega_c,2,1);
      /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Mathoy_kp");                DisplayFloat(80,row(LineVar),twoKp,2,2);
      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Mathoy_ki");                DisplayFloat(80,row(LineVar),twoKi,2,2);
      /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"FUZZEY_KP");                DisplayFloat(80,row(LineVar),pid_vector[0]->kp,2,2);
      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"FUZZEY_KD");                DisplayFloat(80,row(LineVar),pid_vector[0]->kd,2,2);
  }
    break;
    /*显示--坐标信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_10:
  {
      LineVar = LINE1;
      /* Line01*/ DisplayStr(0,row(LineVar),"#AXIS#");
      if(Manual_Flag_Inf.State_Show_Mode==0)
      {
      /* Line01*/ DisplayStr(80,row(LineVar),"PAGE1");
      /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"X");                    DisplayFloat(80,row(LineVar),CarStatusNode.x,5,2);
      /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Y");                    DisplayFloat(80,row(LineVar),CarStatusNode.y,5,2);
      /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Encoder");              DisplayInt(80,row(LineVar),EncoderData.Encoder,3);
      /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"EncoderSum");           DisplayInt(80,row(LineVar),EncoderData.EncoderSum,3);
      /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Roll");                 DisplayInt(80,row(LineVar),EncoderData.Roll,5);
      /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"LastRoll");             DisplayInt(80,row(LineVar),EncoderData.LastRoll,5);
      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"LastPointRoll");        DisplayInt(80,row(LineVar),EncoderData.Last_Point_Roll,5);
         }else if(Manual_Flag_Inf.State_Show_Mode==1)
      {
          /* Line01*/ DisplayStr(80,row(LineVar),"IMAGE");
       //   /* Line04*/ LineVar++;  ips114_show_binary_image(0,row(LineVar),BinaryImg[0],MT9V03X_W,MT9V03X_H,MT9V03X_W,MT9V03X_H);  //图像显示
       //                           ips114_show_gray_image(70,row(LineVar),mt9v03x_image[0],MT9V03X_W,MT9V03X_H,MT9V03X_W,MT9V03X_H,0);  //图像显示
         // LineVar++; ips114_show_binary_image (0, row(LineVar), BinaryImg_CDM[0], MT9V03X_W,MT9V03X_H, MT9V03X_W, MT9V03X_H);
      }

  }

    break;
    /*显示--状态机信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_11:
  {
      LineVar = LINE1;
    /* Line01*/ DisplayStr(0,row(LineVar),"#STATE#");
    if(Manual_Flag_Inf.State_Show_Mode==0)
   {
       /* Line01*/ DisplayStr(80,row(LineVar),"PAGE1");
       for(int i=0;i<StateSet.Element_Num;i++)
       {
           LineVar++;DisplayInt(0,row(LineVar),i,1);
           DisplayStr(6,row(LineVar),":");
           switch(StateSet.Status_Order[i])
           {
               case HILL_NUM:
                   DisplayStr(12,row(LineVar),"HILL");
                   DisplayInt(80,row(LineVar),StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]],3);
                   break;
               case BUMPY_NUM:
                   DisplayStr(12,row(LineVar),"BUMPY");
                   DisplayInt(80,row(LineVar),StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]],3);
                   break;
               case BRIDGE_NUM:
                   DisplayStr(12,row(LineVar),"BRIDGE");
                   DisplayInt(80,row(LineVar),StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]],3);
                   break;
               case LAWN_NUM:
                   DisplayStr(12,row(LineVar),"LAWN");
                   DisplayInt(80,row(LineVar),StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]],3);
                   break;
               case SHARP_NUM:
                   DisplayStr(12,row(LineVar),"SHARP");
                   DisplayInt(80,row(LineVar),StateSet.sharp_data.Sharp_Count,3);
                   break;
               case WRAP_NUM:
                   DisplayStr(12,row(LineVar),"WRAP");
                   DisplayInt(80,row(LineVar),StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]],3);
                   break;
               case S_SHAPE_NUM:
                   DisplayStr(12,row(LineVar),"S_SHAPE");
                   DisplayInt(80,row(LineVar),StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]],3);
                   break;
           }
       }
       LineVar++; DisplayStr(0,row(LineVar),"End_Count");        DisplayInt(80,row(LineVar),StateSet.End_Count,5);
   }
    else if(Manual_Flag_Inf.State_Show_Mode==1)
    {
        /* Line01*/ DisplayStr(80,row(LineVar),"PAGE2");
        /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Road_State");           Show_State(LineVar,80);
        /*直道*/////////////////////////////////////////////////////////////////////////////////////////////////////
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"STR_Speed");            DisplayFloat(80,row(LineVar),Basic[STRAIGHT_ROAD].expect_speed,4,1);
        /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"STR_CPD");              DisplayFloat(80,row(LineVar),Basic[STRAIGHT_ROAD].Change_Point_Distance,1,1);
        /*坡道*/////////////////////////////////////////////////////////////////////////////////////////////////////
        /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"HILL_Speed");           DisplayFloat(80,row(LineVar),Basic[HILL].expect_speed,4,1);
        /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"HILL_JudgeRoll");       DisplayFloat(80,row(LineVar),Basic[HILL].Hill_JudgeRoll,3,1);
        /*急转弯*/////////////////////////////////////////////////////////////////////////////////////////////////////
        /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"SHARP_Speed");          DisplayFloat(80,row(LineVar),Basic[SHARP_TURN].expect_speed,4,1);
        /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"SHARP_CPD");            DisplayFloat(80,row(LineVar),Basic[SHARP_TURN].Change_Point_Distance,1,1);
        /*绕桶*/////////////////////////////////////////////////////////////////////////////////////////////////////
        /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Wrap_Speed");           DisplayFloat(80,row(LineVar),Basic[WRAPPING_BARREL].expect_speed,4,1);
        /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Wrap_R");               DisplayFloat(80,row(LineVar),Basic[WRAPPING_BARREL].SetRadius,1,1);
        /*避障*/////////////////////////////////////////////////////////////////////////////////////////////////////
        /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"S_Speed");              DisplayFloat(80,row(LineVar),Basic[S_SHAPE_ROAD].expect_speed,4,1);
        /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"S_CPD");                DisplayFloat(80,row(LineVar),Basic[S_SHAPE_ROAD].Change_Point_Distance,1,1);
        /* Line13*/ LineVar++; DisplayStr(0,row(LineVar),"S_GapYaw");             DisplayFloat(80,row(LineVar),Basic[S_SHAPE_ROAD].Judge_GapYaw,2,1);
    }else if(Manual_Flag_Inf.State_Show_Mode==2)
    {
        /* Line01*/ DisplayStr(80,row(LineVar),"PAGE3");
        /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Road_State");           Show_State(LineVar,80);

        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_HILL_Count");       DisplayInt(80,row(LineVar),Basic[PRE_HILL].Reduction_Count,1);
        /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_HILL_Speed");       DisplayFloat(80,row(LineVar),Basic[PRE_HILL].expect_speed,4,1);
        /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_HILL_CPD");         DisplayFloat(80,row(LineVar),Basic[PRE_HILL].Change_Point_Distance,1,1);

        /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_SHARP_Count");       DisplayInt(80,row(LineVar),Basic[PRE_SHARP].Reduction_Count,1);
        /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_SHARP_Speed");      DisplayFloat(80,row(LineVar),Basic[PRE_SHARP].expect_speed,4,1);
        /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_SHARP_CPD");        DisplayFloat(80,row(LineVar),Basic[PRE_SHARP].Change_Point_Distance,1,1);

        /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_WRAP_Count");       DisplayInt(80,row(LineVar),Basic[PRE_WRAPPING].Reduction_Count,1);
        /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_WRAP_Speed");       DisplayFloat(80,row(LineVar),Basic[PRE_WRAPPING].expect_speed,4,1);
        /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_WRAP_CPD");         DisplayFloat(80,row(LineVar),Basic[PRE_WRAPPING].Change_Point_Distance,1,1);

        /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_S_Count");          DisplayInt(80,row(LineVar),Basic[PRE_S_SHAPE].Reduction_Count,1);
        /* Line13*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_S_Speed");          DisplayFloat(80,row(LineVar),Basic[PRE_S_SHAPE].expect_speed,4,1);
        /* Line14*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_S_CPD");            DisplayFloat(80,row(LineVar),Basic[PRE_S_SHAPE].Change_Point_Distance,1,1);
    }
    else if(Manual_Flag_Inf.State_Show_Mode==3)
        {
            /* Line01*/ DisplayStr(80,row(LineVar),"PAGE4");
            /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Road_State");           Show_State(LineVar,80);

            /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"BUMPY_Count");       DisplayInt(80,row(LineVar),Basic[BUMPY_ROAD].Reduction_Count,1);
            /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"BUMPY_Speed");       DisplayFloat(80,row(LineVar),Basic[BUMPY_ROAD].expect_speed,4,1);
            /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"BUMPY_CPD");         DisplayFloat(80,row(LineVar),Basic[BUMPY_ROAD].Change_Point_Distance,1,1);

            /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"BRIDGE_Count");       DisplayInt(80,row(LineVar),Basic[BRIDGE].Reduction_Count,1);
            /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"BRIDGE_Speed");      DisplayFloat(80,row(LineVar),Basic[BRIDGE].expect_speed,4,1);
            /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"BRIDGE_CPD");        DisplayFloat(80,row(LineVar),Basic[BRIDGE].Change_Point_Distance,1,1);

            /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"LAWN_Count");       DisplayInt(80,row(LineVar),Basic[LAWN].Reduction_Count,1);
            /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"LAWN_Speed");       DisplayFloat(80,row(LineVar),Basic[LAWN].expect_speed,4,1);
            /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"LAWN_CPD");         DisplayFloat(80,row(LineVar),Basic[LAWN].Change_Point_Distance,1,1);
        }

    else if(Manual_Flag_Inf.State_Show_Mode==4)
        {
            /* Line01*/ DisplayStr(80,row(LineVar),"PAGE5");
            /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Road_State");           Show_State(LineVar,80);

            /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_BUMPY_Count");       DisplayInt(80,row(LineVar),Basic[PRE_BUMPY_ROAD].Reduction_Count,1);
            /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_BUMPY_Speed");       DisplayFloat(80,row(LineVar),Basic[PRE_BUMPY_ROAD].expect_speed,4,1);
            /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_BUMPY_CPD");         DisplayFloat(80,row(LineVar),Basic[PRE_BUMPY_ROAD].Change_Point_Distance,1,1);

            /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_BRIDGE_Count");       DisplayInt(80,row(LineVar),Basic[PRE_BRIDGE].Reduction_Count,1);
            /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_BRIDGE_Speed");      DisplayFloat(80,row(LineVar),Basic[PRE_BRIDGE].expect_speed,4,1);
            /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_BRIDGE_CPD");        DisplayFloat(80,row(LineVar),Basic[PRE_BRIDGE].Change_Point_Distance,1,1);

            /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_LAWN_Count");       DisplayInt(80,row(LineVar),Basic[PRE_LAWN].Reduction_Count,1);
            /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_LAWN_Speed");       DisplayFloat(80,row(LineVar),Basic[PRE_LAWN].expect_speed,4,1);
            /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"PRE_LAWN_CPD");         DisplayFloat(80,row(LineVar),Basic[PRE_LAWN].Change_Point_Distance,1,1);
        }
  }
    break;
    /*显示--强制执行信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_12:
  {
      LineVar = LINE1;
      /* Line01*/ DisplayStr(0,row(LineVar),"#FORCED#");
      /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"heng_YofsR-");          DisplayFloat(80,row(LineVar),CarStatusNode.sharp_offsety,2,1);//回程偏移量
      /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"ANGLE_OFF_ALL");        DisplayFloat(80,row(LineVar),CarStatusNode.yaw__offset,2,1);//本来用于面向结果的编程
      /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"ANGLE_OFF");            DisplayFloat(80,row(LineVar),CarStatusNode.yaw__offset_clock,2,1);//本来用于面向结果的编程
      /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"GPSIMUYaw_CorK");       DisplayFloat(80,row(LineVar),CarStatusNode.GPSIMUYaw_CorK,2,2);//gps补偿imu权重比
      /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"zong_XofH-");           DisplayFloat(80,row(LineVar),CarStatusNode.sharp_offsetx,2,1);//回程偏移量
      /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"imu_offset");           DisplayFloat(80,row(LineVar),CarStatusNode.imu_offset,2,3);//陀螺仪回程补偿
      /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"S_SHAPE_ofs");          DisplayFloat(80,row(LineVar),CarStatusNode.s_sharp_last_offset,2,1);//s弯偏移量
      /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Bra_Dis");              DisplayInt(80,row(LineVar),CarStatusNode.brake_distance,2);//刹车距离控制
 //     /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Get_dis_Mode");         DisplayInt(80,row(LineVar),Get_Dots_Distance_Mode,1);
//      /* Line01*/ DisplayStr(0,row(LineVar),"#FORCED#");
//      /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"RClosedFlag");          DisplayInt(80,row(LineVar),CarStatusNode.Radius_ClosedFlag,1);
//      /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Set_Dot_Flag");         DisplayInt(80,row(LineVar),CarStatusNode.Set_Dot_flag,1);
//      /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Dots_GPSx");            DisplayFloat(80,row(LineVar),CarStatusNode.Dots_GPSx,3,6);
//      /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Dots_GPSy");            DisplayFloat(80,row(LineVar),CarStatusNode.Dots_GPSy,3,6);
//      /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Dots_x");               DisplayFloat(80,row(LineVar),CarStatusNode.Dots_x,2,3);
//      /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Dots_y");               DisplayFloat(80,row(LineVar),CarStatusNode.Dots_y,2,3);
//      /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Radius");               DisplayFloat(80,row(LineVar),CarStatusNode.Dots_Radius,2,3);
//      /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"SetRadius");            DisplayFloat(80,row(LineVar),CarStatusNode.Dots_SetRadius,2,3);
//      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Get_dis_Mode");         DisplayInt(80,row(LineVar),Get_Dots_Distance_Mode,1);
//      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"L_Distance");           DisplayInt(80,row(LineVar),dl1a_l_distance_mm,4);
//      /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"M_Distance");           DisplayInt(80,row(LineVar),dl1a_m_distance_mm,4);
//      /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"R_Distance");           DisplayInt(80,row(LineVar),dl1a_r_distance_mm,4);
  }
    break;
    /*显示--估计信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_13:
  {
      LineVar = LINE1;
      /* Line01*/ DisplayStr(0,row(LineVar),"#Estmate#");
      /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Ins_Deltax");           DisplayFloat(80,row(LineVar),EstmateNode.Ins_Deltax,3,6);
      /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Ins_Deltay");           DisplayFloat(80,row(LineVar),EstmateNode.Ins_Deltay,3,6);
      /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"Ins_Gpsx");             DisplayFloat(80,row(LineVar),EstmateNode.Ins_Gpsx,3,6);
      /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Ins_Gpsy");             DisplayFloat(80,row(LineVar),EstmateNode.Ins_Gpsy,3,6);
      /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Last_Ins_Gpsx");        DisplayFloat(80,row(LineVar),EstmateNode.Last_Ins_Gpsx,3,6);
      /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Last_Ins_Gpsy");        DisplayFloat(80,row(LineVar),EstmateNode.Last_Ins_Gpsy,3,6);
      /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Est_Gpsx");             DisplayFloat(80,row(LineVar),EstmateNode.Estimate_gpsX,3,6);
      /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Est_Gpsy");             DisplayFloat(80,row(LineVar),EstmateNode.Estimate_gpsY,3,6);
      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Var_GNSS");             DisplayFloat(80,row(LineVar),EstmateNode.Var_GNSS,1,2);
      /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"GPS_length/v");         DisplayFloat(80,row(LineVar),EstmateNode.delta_GpsDistance,2,2);
      /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"Mean_length/v");        DisplayFloat(80,row(LineVar),EstmateNode.Mean_Distance,2,2);

  }
    break;//REMOTE
    /*显示--遥控及模式信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_14:
  {
      LineVar = LINE1;
      /* Line`01*/ DisplayStr(0,row(LineVar),"#REMOTE&MODE#");
      /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Depart_Flag");          DisplayInt(80,row(LineVar),Manual_Flag_Inf.Depart_flag,1);
      /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"RemoteControl");
      switch(Manual_Flag_Inf.remotecontrol)
        {//Stop_Stop
            case 0:DisplayStr(80,row(LineVar),"Navigate");
                break;
            case 1:DisplayStr(80,row(LineVar),"Remote");
                break;
            case 2:DisplayStr(80,row(LineVar),"TEST");
                break;
            case 3:DisplayStr(80,row(LineVar),"Stop");
                break;
            default:
                DisplayStr(80,row(LineVar),"default");
                break;
        }
      /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"To_North");             DisplayInt(80,row(LineVar),Manual_Flag_Inf.IMU_To_Forth_Flag,1);
      /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Navigate_init");        DisplayInt(80,row(LineVar),Manual_Flag_Inf.Navigation_init_flag,1);
      /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"Motor_Control");        DisplayInt(80,row(LineVar),Manual_Flag_Inf.Motor_Control_Mode,1);
      /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"INS_DNS_Flg");           DisplayInt(80,row(LineVar),Manual_Flag_Inf.INS_DNS_Flag,2);
      /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"Uart_En");              DisplayInt(80,row(LineVar),Manual_Flag_Inf.uart_enable,2);
      /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Fixed_yaw_mode");       DisplayInt(80,row(LineVar),Manual_Flag_Inf.Fixed_expyaw_mode,1);
      /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Fixed_yaw");            DisplayFloat(80,row(LineVar),CarStatusNode.fixed_yaw,3,3);
      /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"Servo_Mode");
      /* Line12*/ LineVar++; DisplayStr(0,row(LineVar),"Subject_Mode");         DisplayInt(80,row(LineVar),Manual_Flag_Inf.subject_mode,1);
     /* Line13*/ LineVar++; DisplayStr(0,row(LineVar),"Remote_DisEn");     DisplayInt(80,row(LineVar),Manual_Flag_Inf.Remote_DisEnable,1);
      if(Manual_Flag_Inf.Servo_Control_Mode==0)                                   DisplayStr(80,row(LineVar),"IMUControl");
      else if(Manual_Flag_Inf.Servo_Control_Mode==1) DisplayStr(80,row(LineVar),"FuzzyPid");//"Cascade");
      else DisplayStr(80,row(LineVar),"NETpid");


  }
    break;
    /*显示--FATFS信息*/////////////////////////////////////////////////////////////////////////////////////////////////////
  case PAGE_15:
  {
      LineVar = LINE1;
    /* Line01*/ DisplayStr(0,row(LineVar),"#FATFS#");
    /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Recording");           DisplayInt(80,row(LineVar),FATFSStateNode.Recording,1);
    if(TrackInfNode.Read_Flag)
    {
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"HAD READ");
        DisplayStr(80,row(LineVar)," ");
    }else if(FATFSStateNode.Empty_Flag)
    {
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"EMPTY FILE");
        DisplayStr(80,row(LineVar)," ");
    }else
    {
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Reading    ");
        DisplayInt(80,row(LineVar),FATFSStateNode.Reading,1);
    }
    /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"File_Delete");
    /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"FlashPath");
    if(TrackInfNode.Read_Flag&&!FATFSStateNode.Empty_Flag)
   {
        if(StateSet.Flash_Path==Right)
            DisplayStr(80,row(LineVar),"RIGHT");
        else
            DisplayStr(80,row(LineVar),"LEFT");
   }else
   {
       DisplayStr(80,row(LineVar),"NULL");
   }
    /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"FileName");            DisplayStr(80,row(LineVar),FATFSStateNode.FileName);

    /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"FlashWrite");
    /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"FlashRead");
    /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"FlashData");           DisplayStr(80,row(LineVar),FATFSStateNode.FlashData);
  }
    break;
  default :
      break;
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
*  Function Name : DebugParameter
*  Author : LinXiaozhu
*  Function Brief : 各项参数的调节
*/
void DebugParameter(void)
{
  switch(DataShowVar.DataMenuValue)
  {
    /*主菜单*/////////////////////////////////////////////////////////////////////////////////////////////////////
    case PAGE_1:
      {
        default: break;
      }
      break;
  case PAGE_2:
      if(!Manual_Flag_Inf.Pwm_Show_Mode)//随变数据
      {
          switch(DataShowVar.LineValue)
          {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.Pwm_Show_Mode);break;
              default: break;
          }
       }else
       {
           switch(DataShowVar.LineValue)
           {
               case LINE1:Change_PageMode(&Manual_Flag_Inf.Pwm_Show_Mode);break;
               case LINE2:DebugF(&PwmInfNode.ServoMax,1);break;
               case LINE3:DebugF(&PwmInfNode.ServoMid,1);break;
               case LINE4:DebugF(&PwmInfNode.ServoMin,1);break;
               default: break;
           }
       }
    break;
  case PAGE_3:
    if(!Manual_Flag_Inf.Imu_Show_Mode)
    {
        switch(DataShowVar.LineValue)
        {
            case LINE1:Change_PageMode(&Manual_Flag_Inf.Imu_Show_Mode);break;
            case LINE2:DebugI(&Manual_Flag_Inf.IMU_To_Forth_Flag,1);break;

            default: break;
        }
    }else
    {
        switch(DataShowVar.LineValue)
        {
            case LINE1:Change_PageMode(&Manual_Flag_Inf.Imu_Show_Mode);break;
            case LINE2:DebugI(&Manual_Flag_Inf.Gyro_Getzerodrift_Flag,1);break;
            case LINE3:DebugI(&Manual_Flag_Inf.Acc_GetCalibration_Flag,1);break;
            default: break;
        }
    }

    break;
  case PAGE_4:

      if(!Manual_Flag_Inf.Gps_Show_Mode)
      {
          switch(DataShowVar.LineValue)
          {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.Gps_Show_Mode);break;
              default: break;
          }
      }else
      {
          switch(DataShowVar.LineValue)
          {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.Gps_Show_Mode);break;
              case LINE8:DebugI(&Manual_Flag_Inf.Point_Corret_Flag,1);break;
              case LINE9:DebugI(&Manual_Flag_Inf.Start_Get_startpoint,1);break;
              default: break;
          }
      }
      break;
    case PAGE_5:
      switch(DataShowVar.LineValue)
      {
          case LINE11:DebugI(&CarStatusNode.Cal_Rotation_Angle_flag,1);break;
          case LINE13:DebugI(&CarStatusNode.Cal_Rotation_yaw_flag,1);break;
          case LINE15:DebugF(&CarStatusNode.GPSIMUYaw_CorK,0.01);break;
          default: break;
      }
      break;

  case PAGE_6:
    switch(DataShowVar.LineValue)
    {
        default: break;
    }
    break;
  case PAGE_7:
    switch(DataShowVar.LineValue)
    {
        case LINE2:
            if(KeyMessage.KeyValue==KEY_RIGHT)
            {
                DisplayCls(BLACK);
                if(RecordNode.direction==Random_Direciton)
                {
                    RecordNode.direction=North;
                    RecordNode.DirectionInt=3;
                }
                else
                {
                    RecordNode.direction++;
                    RecordNode.DirectionInt++;
                }
            }
            if(KeyMessage.KeyValue==KEY_LEFT)
            {
                DisplayCls(BLACK);
                if(RecordNode.direction==East)
                {
                    RecordNode.direction=Random_Direciton;
                    RecordNode.DirectionInt=4;
                }
                else
                {
                    RecordNode.direction--;
                    RecordNode.DirectionInt--;
                }
            }
            break;
        default: break;
    }
    break;
  case PAGE_8:
    switch(DataShowVar.LineValue)
    {
        case LINE1:Change_PageMode(&Manual_Flag_Inf.Special_Show_Mode);break;
        case LINE2:DebugI(&CarStatusNode.special_point_write_flag,1);break;
        case LINE3:DebugI(&CarStatusNode.forced_write_count,1);break;

        default: break;
    }
    break;
  case PAGE_9:
     if(!Manual_Flag_Inf.Servo_Control_Mode)
     {
         switch(DataShowVar.LineValue)
         {
             case LINE2:DebugF(&StraightPID.kp,0.5);DebugF(&pid_vector[0]->kp,0.05);break;
             case LINE3:DebugF(&StraightPID.kd,0.5);DebugF(&pid_vector[0]->kd,0.05);break;
             case LINE4:DebugF(&S_ShapePID.kp,0.5);break;
             case LINE5:DebugF(&S_ShapePID.kd,0.5);break;
             case LINE6:DebugF(&Radius_Closed_PID.kp,1);break;
             case LINE7:DebugF(&Radius_Closed_PID.kd,1);break;
             case LINE8:DebugF(&LP_2Order_Filter_struct.omega_c,1);break;
             case LINE9:DebugF(&twoKp,0.1);break;
             case LINE10:DebugF(&twoKi,0.1);break;
             default: break;
         }
     }else
     {
         switch(DataShowVar.LineValue)
         {
             case LINE2:DebugF(&Cascade_inner_PID.kp,1);break;
             case LINE3:DebugF(&Cascade_inner_PID.kd,1);break;
             case LINE4:DebugF(&Cascade_outer_PID.kp,1);break;
             case LINE5:DebugF(&Cascade_outer_PID.kd,1);break;
             case LINE6:DebugF(&Radius_Closed_PID.kp,1);break;
             case LINE7:DebugF(&Radius_Closed_PID.kd,1);break;
             case LINE8:DebugF(&LP_2Order_Filter_struct.omega_c,1);break;
             case LINE9:DebugF(&twoKp,0.1);break;
             case LINE10:DebugF(&twoKi,0.1);break;
             default: break;
         }
     }
    break;

  case PAGE_10:
      if(Manual_Flag_Inf.State_Show_Mode==0)
           {
               switch(DataShowVar.LineValue)
               {
                   case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);
                   if(Manual_Flag_Inf.State_Show_Mode==-1) Manual_Flag_Inf.State_Show_Mode=0;
                   break;
                   default: break;
               }
           }
      else if(Manual_Flag_Inf.State_Show_Mode==1)
           { switch(DataShowVar.LineValue)
              {
               case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);
                    if(Manual_Flag_Inf.State_Show_Mode==2) Manual_Flag_Inf.State_Show_Mode=1;//截止功能break;
               default: break;
              }
           }

    break;
  case PAGE_11:
      if(Manual_Flag_Inf.State_Show_Mode==0)
      {
          switch(DataShowVar.LineValue)
          {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);
              if(Manual_Flag_Inf.State_Show_Mode==-1) Manual_Flag_Inf.State_Show_Mode=0;
              break;
              default: break;
          }
      }
      else if(Manual_Flag_Inf.State_Show_Mode==1)
      {

          switch(DataShowVar.LineValue)
          {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);break;

              case LINE3:DebugF(&Basic[STRAIGHT_ROAD].expect_speed,100);break;
              case LINE4:DebugF(&Basic[STRAIGHT_ROAD].Change_Point_Distance,0.1);break;

              case LINE5:DebugF(&Basic[HILL].expect_speed,100);break;
              case LINE6:DebugF(&Basic[HILL].Hill_JudgeRoll,1);break;

              case LINE7:DebugF(&Basic[SHARP_TURN].expect_speed,100);break;
              case LINE8:DebugF(&Basic[SHARP_TURN].Change_Point_Distance,0.1);break;

              case LINE9:DebugF(&Basic[WRAPPING_BARREL].expect_speed,100);break;
              case LINE10:DebugF(&Basic[WRAPPING_BARREL].SetRadius,0.1);break;

              case LINE11:DebugF(&Basic[S_SHAPE_ROAD].expect_speed,100);break;
              case LINE12:DebugF(&Basic[S_SHAPE_ROAD].Change_Point_Distance,0.1);break;
              case LINE13:DebugF(&Basic[S_SHAPE_ROAD].Judge_GapYaw,1);break;

              default: break;
          }
      }else if(Manual_Flag_Inf.State_Show_Mode==2)
      {
          switch(DataShowVar.LineValue)
        {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);
                  if(Manual_Flag_Inf.State_Show_Mode==5) Manual_Flag_Inf.State_Show_Mode=4;
                  break;
              case LINE3:DebugI(&Basic[PRE_HILL].Reduction_Count,1);break;
              case LINE4:DebugF(&Basic[PRE_HILL].expect_speed,100);break;
              case LINE5:DebugF(&Basic[PRE_HILL].Change_Point_Distance,0.1);break;

              case LINE6:DebugI(&Basic[PRE_SHARP].Reduction_Count,1);break;
              case LINE7:DebugF(&Basic[PRE_SHARP].expect_speed,100);break;
              case LINE8:DebugF(&Basic[PRE_SHARP].Change_Point_Distance,0.1);break;

              case LINE9:DebugI(&Basic[PRE_WRAPPING].Reduction_Count,1);break;
              case LINE10:DebugF(&Basic[PRE_WRAPPING].expect_speed,100);break;
              case LINE11:DebugF(&Basic[PRE_WRAPPING].Change_Point_Distance,0.1);break;

              case LINE12:DebugI(&Basic[PRE_S_SHAPE].Reduction_Count,1);break;
              case LINE13:DebugF(&Basic[PRE_S_SHAPE].expect_speed,100);break;
              case LINE14:DebugF(&Basic[PRE_S_SHAPE].Change_Point_Distance,0.1);break;
              default: break;

        }
      }else if(Manual_Flag_Inf.State_Show_Mode==3)
      {
          switch(DataShowVar.LineValue)
        {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);
                  if(Manual_Flag_Inf.State_Show_Mode==5) Manual_Flag_Inf.State_Show_Mode=4;
                  break;
              case LINE3:DebugI(&Basic[BUMPY_ROAD].Reduction_Count,1);break;
              case LINE4:DebugF(&Basic[BUMPY_ROAD].expect_speed,100);break;
              case LINE5:DebugF(&Basic[BUMPY_ROAD].Change_Point_Distance,0.1);break;

              case LINE6:DebugI(&Basic[BRIDGE].Reduction_Count,1);break;
              case LINE7:DebugF(&Basic[BRIDGE].expect_speed,100);break;
              case LINE8:DebugF(&Basic[BRIDGE].Change_Point_Distance,0.1);break;

              case LINE9:DebugI(&Basic[LAWN].Reduction_Count,1);break;
              case LINE10:DebugF(&Basic[LAWN].expect_speed,100);break;
              case LINE11:DebugF(&Basic[LAWN].Change_Point_Distance,0.1);break;
              default: break;

        }
      }else if(Manual_Flag_Inf.State_Show_Mode==4)
      {
          switch(DataShowVar.LineValue)
        {
              case LINE1:Change_PageMode(&Manual_Flag_Inf.State_Show_Mode);
                  if(Manual_Flag_Inf.State_Show_Mode==5) Manual_Flag_Inf.State_Show_Mode=4;//截止功能
                  break;
              case LINE3:DebugI(&Basic[PRE_BUMPY_ROAD].Reduction_Count,1);break;
              case LINE4:DebugF(&Basic[PRE_BUMPY_ROAD].expect_speed,100);break;
              case LINE5:DebugF(&Basic[PRE_BUMPY_ROAD].Change_Point_Distance,0.1);break;

              case LINE6:DebugI(&Basic[PRE_BRIDGE].Reduction_Count,1);break;
              case LINE7:DebugF(&Basic[PRE_BRIDGE].expect_speed,100);break;
              case LINE8:DebugF(&Basic[PRE_BRIDGE].Change_Point_Distance,0.1);break;

              case LINE9:DebugI(&Basic[PRE_LAWN].Reduction_Count,1);break;
              case LINE10:DebugF(&Basic[PRE_LAWN].expect_speed,100);break;
              case LINE11:DebugF(&Basic[PRE_LAWN].Change_Point_Distance,0.1);break;
              default: break;

        }
      }
    break;
  case PAGE_12:
    switch(DataShowVar.LineValue)
    {   case LINE2:DebugD(&CarStatusNode.sharp_offsety,1);break;
        case LINE3:DebugF(&CarStatusNode.yaw__offset,1);break;
        case LINE4:DebugF(&CarStatusNode.yaw__offset_clock,1);break;
        case LINE5:DebugF(&CarStatusNode.GPSIMUYaw_CorK,0.1);break;
       // case LINE6:DebugF(&CarStatusNode.sub1_turn_angle,1);break;
        //CarStatusNode.sharp_offsetx   CarStatusNode.imu_offset  CarStatusNode.s_sharp_last_offset
        case LINE6:DebugD(&CarStatusNode.sharp_offsetx,1);break;
        case LINE7:DebugF(&CarStatusNode.imu_offset,0.03);break;
        case LINE8:DebugD(&CarStatusNode.s_sharp_last_offset,1);break;//CarStatusNode.brake_distance
        case LINE9:DebugI(&CarStatusNode.brake_distance,1);break;
        default: break;
    }
    break;
    case PAGE_13:
      switch(DataShowVar.LineValue)
      {
          default: break;
      }
      break;

  case PAGE_14:
    switch(DataShowVar.LineValue)
    {
        case LINE2://下次试下！符号
            if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {
                if(!Manual_Flag_Inf.Depart_flag) Manual_Flag_Inf.Depart_flag=1;
                else Manual_Flag_Inf.Depart_flag=0;
            }
            break;
        case LINE3:DebugI(&Manual_Flag_Inf.remotecontrol,1);break;
        case LINE4:DebugI(&Manual_Flag_Inf.IMU_To_Forth_Flag,1);break;
        case LINE6:DebugI(&Manual_Flag_Inf.Motor_Control_Mode,1);break;
        case LINE7:DebugI(&Manual_Flag_Inf.INS_DNS_Flag,1);break;
        case LINE8:DebugI(&Manual_Flag_Inf.uart_enable,1);break;
        case LINE9:DebugI(&Manual_Flag_Inf.Fixed_expyaw_mode,1);break;
        case LINE10:DebugF(&CarStatusNode.fixed_yaw,90);Unify_YawPoint(&CarStatusNode.fixed_yaw);break;
        case LINE11:DebugI(&Manual_Flag_Inf.Servo_Control_Mode,1);break;
        case LINE12:DebugI(&Manual_Flag_Inf.subject_mode,1);
                    if(Manual_Flag_Inf.subject_mode<0)Manual_Flag_Inf.subject_mode=0;
                    else if(Manual_Flag_Inf.subject_mode>4)Manual_Flag_Inf.subject_mode=Manual_Flag_Inf.subject_mode%5;break;
                    //因为只有4个科目，5种模式，因此%5
        case LINE13:
        if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
        {
            Manual_Flag_Inf.Remote_DisEnable=!Manual_Flag_Inf.Remote_DisEnable;
        }
        break;
        default: break;
    }
    break;
  case PAGE_15:
    switch(DataShowVar.LineValue)
    {
        case LINE2:
            if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {
                if(!TrackInfNode.Read_Flag)
               {
                   FATFSStateNode.Recording = !FATFSStateNode.Recording;
                   FATFSStateNode.Empty_Flag=0;
               }
            }
            break;
        case LINE3:if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {
                if(!TrackInfNode.Read_Flag&&!FATFSStateNode.Empty_Flag)
               {
                   FATFSStateNode.Reading = !FATFSStateNode.Reading;
               }
            }
            break;
        case LINE4:
            if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {
                f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_CREATE_ALWAYS);  //格式化文件
                f_close(file);
                f_open(file,FATFSStateNode.SubsidiaryFileName,FA_WRITE|FA_CREATE_ALWAYS);  //格式化文件
                f_close(file);
            }
            break;
        case LINE6:DebugC(&FATFSStateNode.FileName[0],1);
            if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {
                FATFSStateNode.Empty_Flag=0;
                FATFSStateNode.SubsidiaryFileName[0]=FATFSStateNode.FileName[0];
            }
            break;
        case LINE7:if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {Parameters_FlashInit();
            Parameters_FlashWrite();}
            break;
        case LINE8:if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            {Parameters_FlashInit();
            Parameters_FlashRead();}
            break;
        case LINE9:
            if(KeyMessage.KeyValue==KEY_RIGHT)
            {
                if(FATFSStateNode.FlashData[0]=='L')
                {
                    FATFSStateNode.FlashData[0]='M';
                }else if(FATFSStateNode.FlashData[0]=='M')
                {
                    FATFSStateNode.FlashData[0]='H';
                }else if(FATFSStateNode.FlashData[0]=='H')
                {
                    FATFSStateNode.FlashData[0]='L';
                }
            }else if(KeyMessage.KeyValue==KEY_LEFT)
            {
                if(FATFSStateNode.FlashData[0]=='L')
                {
                    FATFSStateNode.FlashData[0]='H';
                }else if(FATFSStateNode.FlashData[0]=='M')
                {
                    FATFSStateNode.FlashData[0]='L';
                }else if(FATFSStateNode.FlashData[0]=='H')
                {
                    FATFSStateNode.FlashData[0]='M';
                }
            }
            break;
        default: break;
    }
  }

}
void Simple_UI(void)
{
    LineStatusNode LineVar;
    LineVar=LINE1;
    /* Line01*/ DisplayStr(0,row(LineVar),"Road_State");                 Show_State(LineVar,80);
    /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"Lati_cored");      DisplayFloat(80,row(LineVar),CarStatusNode.gpsX,3,6);
    /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Long_cored");      DisplayFloat(80,row(LineVar),CarStatusNode.gpsY,3,6);
    /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"ImuYaw");          DisplayFloat(80,row(LineVar),CarStatusNode.imuYaw,3,3);
    /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"ExpYaw");          DisplayFloat(80,row(LineVar),CarStatusNode.expyaw,3,3);
    /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"RClosedFlag");    DisplayInt(80,row(LineVar),CarStatusNode.Radius_ClosedFlag,1);
    /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"Wrap_pattern");
    switch(RadiusClosed_pattern)
    {
      case Clockwise:
          DisplayStr(80,row(LineVar),"Clock");
          break;
      case Counterclockwise:
          DisplayStr(80,row(LineVar),"Counterclock");
          break;
    }
    /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"X");                    DisplayFloat(80,row(LineVar),CarStatusNode.x,5,2);
    /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"Y");                    DisplayFloat(80,row(LineVar),CarStatusNode.y,5,2);
    /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"Read_count");           DisplayInt(80,row(LineVar),CarStatusNode.Read_count,4);
}
/*
*  Function Name : UserInterfaceOled
*  Author : LinXiaozhu
*  Function Brief : 所有函数的集合，用于在main函数中更新用户界面
*/
void AppDataShowFunction(void)
{
    //SwitchFunction();
    FunctionSelection();
    static int last_mode=0;
    switch(Manual_Flag_Inf.Overall_Show_Mode)
    {
        case 0:
            if(last_mode!=Manual_Flag_Inf.Overall_Show_Mode)
            {
                DisplayCls(BLACK);
                last_mode=Manual_Flag_Inf.Overall_Show_Mode;
            }
            OledDisplay();
            DebugParameter();
            break;
        case 1:
            if(last_mode!=Manual_Flag_Inf.Overall_Show_Mode)
            {
                DisplayCls(BLACK);
                last_mode=Manual_Flag_Inf.Overall_Show_Mode;
            }
            Simple_UI();
            break;
        case 2:
            if(last_mode!=Manual_Flag_Inf.Overall_Show_Mode)
            {
                DisplayCls(BLACK);
                DataShowVar.LineValue=LINE1;
                last_mode=Manual_Flag_Inf.Overall_Show_Mode;
            }
            Preset_State();
            break;
        case 3:
            if(last_mode!=Manual_Flag_Inf.Overall_Show_Mode)
            {
                DisplayCls(BLACK);
                DataShowVar.LineValue=LINE1;
                last_mode=Manual_Flag_Inf.Overall_Show_Mode;
            }
            show_bcg();
            //Manual_Flag_Inf.tft180_disable_flag=0;
            break;
        case 4:
            if(last_mode!=Manual_Flag_Inf.Overall_Show_Mode)
            {
                DisplayCls(BLACK);
                DataShowVar.LineValue=LINE1;
                last_mode=Manual_Flag_Inf.Overall_Show_Mode;
            }
            //Manual_Flag_Inf.tft180_disable_flag=0;
            break;
        case 5://显示模式的选择模式
            if(last_mode!=Manual_Flag_Inf.Overall_Show_Mode)
            {
                DisplayCls(BLACK);
                DataShowVar.LineValue=LINE1;
                last_mode=Manual_Flag_Inf.Overall_Show_Mode;
            }
           //Manual_Flag_Inf.tft180_disable_flag=0;
            UniDisplay();
            break;
    }

}
