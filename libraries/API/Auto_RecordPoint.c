/*
 * Auto_RecordPoint.c
 *
 *  Created on: 2023年6月29日
 *      Author: 13687
 */
#include"Auto_RecordPoint.h"
RecordInf RecordNode;
/*特殊点
 * start
 * hill_in*n
 * hill_out*n
 * sharp_r
 * sharp_l
 * wrap_side*2n
 * s_shape*n
 */
#define Average_num 50
int startinit_flag=0;
void Record_SpecialPoint(void)
{
    if(CarStatusNode.special_point_write_flag)
    {
        static int count=0;
        static double Sum_GPS_X=0,Sum_GPS_Y=0;

        static int hill_count=0;
        static int hill_sidecount=0;//出还是入

        static int bumpy_count=0;
        static int bumpy_sidecount=0;

        static int bridge_count=0;
        static int bridge_sidecount=0;

        static int lawn_count=0;
        static int lawn_sidecount=0;

        static int sharp_sidecount=0;

        static int wrap_count=0;
        static int wrap_sidecount=0;

        static int S_count=0;
        static int S_barrelcount=0;

        if(CarStatusNode.forced_write_count<StateSet.Element_Num)
        {
            if(count<Average_num)//取50次
            {
                Sum_GPS_X+=CarStatusNode.gpsX;
                Sum_GPS_Y+=CarStatusNode.gpsY;
                count++;
            }else if(count==Average_num)
            {
                if(!startinit_flag)
                {
                    TrackInfNode.startx=Sum_GPS_X/Average_num;
                    TrackInfNode.starty=Sum_GPS_Y/Average_num;
                    startinit_flag=1;
                    hill_count=0;
                    wrap_count=0;
                    S_count=0;
                    bumpy_count=0;
                    bridge_count=0;
                    lawn_count=0;
                }else
                {
                    switch(StateSet.Status_Order[CarStatusNode.forced_write_count])
                    {
                        case HILL_NUM:
                            StateSet.hill_data.Hill_Point[hill_count][hill_sidecount][0]=Sum_GPS_X/Average_num;
                            StateSet.hill_data.Hill_Point[hill_count][hill_sidecount][1]=Sum_GPS_Y/Average_num;
                            if(!hill_sidecount)
                                hill_sidecount++;
                            else
                            {
                                hill_sidecount=0;
                                hill_count++;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                       ////////////////////////////////////////////////////////////////////
                       //                     20届新增元素                                 //
                       ///////////////////////////////////////////////////////////////////
                        case BUMPY_NUM:
                            StateSet.bumpy_data.BUMPY_Point[bumpy_count][bumpy_sidecount][0]=Sum_GPS_X/Average_num;
                            StateSet.bumpy_data.BUMPY_Point[bumpy_count][bumpy_sidecount][1]=Sum_GPS_Y/Average_num;
                            if(!bumpy_sidecount)
                                bumpy_sidecount++;
                            else
                            {
                                bumpy_sidecount=0;
                                bumpy_count++;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                        case BRIDGE_NUM:
                            StateSet.bridge_data.BRIDGE_Point[bridge_count][bridge_sidecount][0]=Sum_GPS_X/Average_num;
                            StateSet.bridge_data.BRIDGE_Point[bridge_count][bridge_sidecount][1]=Sum_GPS_Y/Average_num;
                            if(!bridge_sidecount)
                                bridge_sidecount++;
                            else
                            {
                                bridge_sidecount=0;
                                bridge_count++;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                        case LAWN_NUM:
                            StateSet.lawn_data.LAWN_Point[lawn_count][lawn_sidecount][0]=Sum_GPS_X/Average_num;
                            StateSet.lawn_data.LAWN_Point[lawn_count][lawn_sidecount][1]=Sum_GPS_Y/Average_num;
                            if(!lawn_sidecount)
                                lawn_sidecount++;
                            else
                            {
                                lawn_sidecount=0;
                                lawn_count++;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                        case SHARP_NUM:
                            StateSet.sharp_data.Sharp_Point[sharp_sidecount][0]=Sum_GPS_X/Average_num;
                            StateSet.sharp_data.Sharp_Point[sharp_sidecount][1]=Sum_GPS_Y/Average_num;
                            if(!sharp_sidecount)
                                sharp_sidecount++;
                            else
                            {
                                sharp_sidecount=0;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                        case WRAP_NUM:
                            StateSet.wrap_data.Wrap_Point[wrap_count][wrap_sidecount][0]=Sum_GPS_X/Average_num;
                            StateSet.wrap_data.Wrap_Point[wrap_count][wrap_sidecount][1]=Sum_GPS_Y/Average_num;
                            if(!wrap_sidecount)
                                wrap_sidecount++;
                            else
                            {
                                wrap_sidecount=0;
                                wrap_count++;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                        case S_SHAPE_NUM:
                            StateSet.s_shape_data.S_Shape_Point[S_count][S_barrelcount][0]=Sum_GPS_X/Average_num;
                            StateSet.s_shape_data.S_Shape_Point[S_count][S_barrelcount][1]=Sum_GPS_Y/Average_num;
                            if(S_barrelcount<StateSet.s_shape_data.Barrel_Num[S_count]-1)
                                S_barrelcount++;
                            else
                            {
                                S_barrelcount=0;
                                S_count++;
                                CarStatusNode.forced_write_count++;
                            }
                            break;
                    }
                }
                count=0;
                Sum_GPS_X=0;
                Sum_GPS_Y=0;
                CarStatusNode.special_point_write_flag=0;
            }
        }
    }
}
void Auto_Data_Write(double Record_x,double Record_y)
{
    char data[20] = {0};

    CarStatusNode.Write_count++;
    f_write(file,"$A,",3,&bw);

    memset(data,0,sizeof data);
    double_to_string(Record_x,data,3,6);
    f_write(file,data,strlen(data),&bw);
    f_write(file,",",1,&bw);

    memset(data,0,sizeof data);
    double_to_string(Record_y,data,3,6);
    f_write(file,data,strlen(data),&bw);
    f_write(file,",",1,&bw);

    memset(data,0,sizeof data);
    sprintf(data,"%d",CarStatusNode.Write_count);
    f_write(file,data,strlen(data),&bw);
    f_write(file,",",1,&bw);

    f_write(file,"\n",1,&bw);
}
void Arc_Fitting(Departure_Path path,int part_num)//转弯补点函数
{
    double radius =_abs(GetDistant(StateSet.sharp_data.Sharp_Point[0][0],StateSet.sharp_data.Sharp_Point[0][1],StateSet.sharp_data.Sharp_Point[1][0],StateSet.sharp_data.Sharp_Point[1][1]))/2;
    double centerX=(StateSet.sharp_data.Sharp_Point[0][0]+StateSet.sharp_data.Sharp_Point[1][0])/2;
    double centerY=(StateSet.sharp_data.Sharp_Point[0][1]+StateSet.sharp_data.Sharp_Point[1][1])/2;
    double part_angle=180/(double)part_num;
    switch(RecordNode.direction)
    {
        case North://北:
            if(path==Right)
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX+get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)),centerY+get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)));
                }
            }else
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX+get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)),centerY-get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)));
                }
            }
            break;
        case South://南
            if(path==Right)
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX-get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)),centerY-get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)));
                }
            }else
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX-get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)),centerY+get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)));
                }
            }
            break;
        case East://东
            if(path==Right)
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX-get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)),centerY+get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)));
                }
            }else
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX+get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)),centerY+get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)));
                }
            }
            break;
        case West://西
            if(path==Right)
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX+get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)),centerY-get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)));
                }
            }else
            {
                for(int i=1;i<=part_num;i++)
                {
                    Auto_Data_Write(centerX-get_angle(radius,EARTH_RADIUS)*cos(Angle2Rad(i*part_angle)),centerY-get_angle(radius,EARTH_RADIUS)*sin(Angle2Rad(i*part_angle)));
                }
            }
            break;
        default:
            break;
    }
}
void Auto_Degree_Create(void)//已踩完特殊点 左边道右边道赋值
{
    if(RecordNode.direction==North||RecordNode.direction==South)
    {
        if(StateSet.Path==Left)
        {
            RecordNode.degree_right=StateSet.sharp_data.Sharp_Point[1][1];
            RecordNode.degree_left=TrackInfNode.starty;
            RecordNode.Start_degree=TrackInfNode.startx;
            RecordNode.Sharp_degree=(StateSet.sharp_data.Sharp_Point[0][0]+StateSet.sharp_data.Sharp_Point[1][0])/2;
        }else{
            RecordNode.degree_right=TrackInfNode.starty;
            RecordNode.degree_left=StateSet.sharp_data.Sharp_Point[1][1];
            RecordNode.Start_degree=TrackInfNode.startx;
            RecordNode.Sharp_degree=(StateSet.sharp_data.Sharp_Point[0][0]+StateSet.sharp_data.Sharp_Point[1][0])/2;
        }
    }else
    {
        if(StateSet.Path==Left)
        {
            RecordNode.degree_right=StateSet.sharp_data.Sharp_Point[1][0];
            RecordNode.degree_left=TrackInfNode.startx;
            RecordNode.Start_degree=TrackInfNode.starty;
            RecordNode.Sharp_degree=(StateSet.sharp_data.Sharp_Point[0][1]+StateSet.sharp_data.Sharp_Point[1][1])/2;
        }else{
            RecordNode.degree_right=TrackInfNode.startx;
            RecordNode.degree_left=StateSet.sharp_data.Sharp_Point[1][0];
            RecordNode.Start_degree=TrackInfNode.starty;
            RecordNode.Sharp_degree=(StateSet.sharp_data.Sharp_Point[0][1]+StateSet.sharp_data.Sharp_Point[1][1])/2;
        }
    }
}
void Sub1_Auto_Record_Create(void){//科目一专属点生成法

    CarStatusNode.Write_count=0;
    double temp_degree;
    f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
    char str[]="#Latitude,Longitude,Write_count";
    f_write(file,str,strlen(str),&bw);
    f_write(file,"\n",1,&bw);
    double cutin_degree,cutout_degree;
    //int i=0; 没用到？
    double First_roads,Second_roads;
    if(StateSet.Path==Right)
    {
        First_roads=RecordNode.degree_right;
        Second_roads=RecordNode.degree_left;
    }else
    {
        First_roads=RecordNode.degree_left;
        Second_roads=RecordNode.degree_right;
    }
    switch(RecordNode.direction)
    {
        case North:  //这里暂时就写朝北发车，其他方向后续补

        cutin_degree=RecordNode.Sharp_degree;
//Start_degree为30.000
        for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
       {
            Auto_Data_Write(temp_degree,First_roads);
        }

    //急转弯拟合
       Auto_Data_Write(RecordNode.Sharp_degree,First_roads);
       StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
       Arc_Fitting(StateSet.Path,8);
       cutout_degree=RecordNode.Sharp_degree;//出度赋值为0
       for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)//冲刺赋值
       {
           Auto_Data_Write(temp_degree,Second_roads);
       }
       Auto_Data_Write(RecordNode.Start_degree-0.00003,Second_roads);//结束点
       StateSet.End_Count=CarStatusNode.Write_count;
       Auto_Data_Write(RecordNode.Start_degree-0.00003,Second_roads);
         break;
        case South:
                cutin_degree=RecordNode.Sharp_degree;
        //Start_degree为30.000
                for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
               {
                    Auto_Data_Write(temp_degree,First_roads);
                }

            //急转弯拟合
               Auto_Data_Write(RecordNode.Sharp_degree,First_roads);
               StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
               Arc_Fitting(StateSet.Path,8);
               cutout_degree=RecordNode.Sharp_degree;//出度赋值为0
               for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)//冲刺赋值
               {
                   Auto_Data_Write(temp_degree,Second_roads);
               }
               Auto_Data_Write(RecordNode.Start_degree+0.00003,Second_roads);//结束点
               StateSet.End_Count=CarStatusNode.Write_count;
               Auto_Data_Write(RecordNode.Start_degree+0.00003,Second_roads);
               break;
        case East:  //这里暂时就写朝北发车，其他方向后续补

                cutin_degree=RecordNode.Sharp_degree;//这里可能会出现问题cutin_degree=StateSet.sharp_data.Sharp_Point[0][1];
                for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                      {
                          Auto_Data_Write(First_roads,temp_degree);
                      }

            //急转弯拟合
                Auto_Data_Write(First_roads,RecordNode.Sharp_degree);
                StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
                Arc_Fitting(StateSet.Path,8);
                cutout_degree=RecordNode.Sharp_degree;//出度赋值为0
               for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
                   {
                       Auto_Data_Write(Second_roads,temp_degree);
                   }
                   Auto_Data_Write(Second_roads,RecordNode.Start_degree-0.00001);
                   StateSet.End_Count=CarStatusNode.Write_count;
                   Auto_Data_Write(Second_roads,RecordNode.Start_degree-0.00001);
                 break;
        case West:  //这里暂时就写朝北发车，其他方向后续补

                cutin_degree=RecordNode.Sharp_degree;
        //Start_degree为30.000
                for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                    {
                        Auto_Data_Write(First_roads,temp_degree);
                    }
            //急转弯拟合
               Auto_Data_Write(First_roads,RecordNode.Sharp_degree);
               StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
               Arc_Fitting(StateSet.Path,8);
               cutout_degree=RecordNode.Sharp_degree;//出度赋值为0
               for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
                   {
                       Auto_Data_Write(Second_roads,temp_degree);
                   }
                   Auto_Data_Write(Second_roads,RecordNode.Start_degree+0.00003);
                   StateSet.End_Count=CarStatusNode.Write_count;
                   Auto_Data_Write(Second_roads,RecordNode.Start_degree+0.00003);
                 break;

        default:
            break;
    }
    f_close(file);
}
void Sub2_Auto_Record_Create(void){//科目二专属点生成法 这里不增加科三的元素 一律按照default处理
    //这里也暂时用朝北发车，同时对于麻花我们将暂时使用学长的掉头方式，对First_roads和second进行复杂转化
    CarStatusNode.Write_count=0;
       double temp_degree;
       f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
       char str[]="#Latitude,Longitude,Write_count";
       f_write(file,str,strlen(str),&bw);
       f_write(file,"\n",1,&bw);
       double cutin_degree,cutout_degree;
       int i=0,member;//member用来记录去时候的全局特殊点位置;
       member=0;
       double s_shape_err=0;//用于纠正回来时的点的偏差
       double First_roads,Second_roads,barrel_radius;barrel_radius=0;
       //Get_Dot_ManualPoint();////在轨道中值处进行生成
       //mid_roads=CarStatusNode.Dots_GPSy;//用于计算桶宽
       //mid_roads=(120.313214+120.313174)/2;//数据测试代码PATH
       s_shape_err=TrackInfNode.starty-StateSet.sharp_data.Sharp_Point[1][1];
       if(StateSet.Path==Right)
       {
           First_roads=RecordNode.degree_right;//TrackInfNode.starty
           Second_roads=RecordNode.degree_left;
       }else
       {
           First_roads=RecordNode.degree_left;
           Second_roads=RecordNode.degree_right;
       }
          switch(RecordNode.direction)
          {
              case North:
               //起点到第一个元素
               switch(StateSet.Status_Order[0])
               {
                   case SHARP_NUM:
                       cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                       break;
                   case WRAP_NUM:
                       cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][0];
                       break;
                   case S_SHAPE_NUM:
                       cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                       break;
                   default:break;
               }
               for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
               {
                   Auto_Data_Write(temp_degree,First_roads);
               }//到第一个cutin前打直线
               //急转弯前的拟合
               for(;i<StateSet.Element_Num;i++)//遍历转弯前的特殊点
               {
                   if(StateSet.Status_Order[i]==SHARP_NUM)
                   {
                       break;
                   }
                   switch(StateSet.Status_Order[i])
                   {
                       case SHARP_NUM:
                           break;
                       case S_SHAPE_NUM:
                           member=i;
                           for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                           {
                               if(j==0)
                               {
                                   Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                   StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                               }else
                               {
                                   Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                   Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                   if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                       cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                               }
                           }
                           break;
                       default: break;
                   }
                   switch(StateSet.Status_Order[i+1])//一个特殊要素后的下一个特殊要素
                   {
                       case SHARP_NUM:
                           cutin_degree=RecordNode.Sharp_degree;
                           break;
                       case S_SHAPE_NUM:
                           cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                           break;
                       default: break;
                   }
                   for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                   {
                       Auto_Data_Write(temp_degree,First_roads);//first，在第一段结尾处应该用Second_roads
                   }
               }
               //急转弯拟合
               Auto_Data_Write(RecordNode.Sharp_degree,First_roads);////first，在第一段结尾处应该用Second_roads
               StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
//               int temp_path;//仅作用于科目二的麻花掉头
//               if(StateSet.Path==Left)temp_path=Right;else temp_path=Left;
               Arc_Fitting(Right,8);
               i++;
//First_roadsSecond_roads
               //急转弯后的第一个元素
               switch(StateSet.Status_Order[i])
               {
                   case SHARP_NUM:
                       cutin_degree=RecordNode.Sharp_degree;
                       break;
                   case S_SHAPE_NUM:
                       cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1][0];
                       break;
                   default: break;
               }
               for(temp_degree=RecordNode.Sharp_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
               {
                   Auto_Data_Write(temp_degree,Second_roads);//这里也是一样的，进行反转
               }
               for(;i<StateSet.Element_Num;i++)
               {
                   switch(StateSet.Status_Order[i])
                   {

                       case SHARP_NUM:
                           break;
                       case S_SHAPE_NUM:
                           for(int j=StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1;j>=0;j--)//j表示锥桶位置，倒着来
                           {
                               if(j==(StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1))
                               {//x进行反向继承，y进行mid计算
                                   Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j-1][1]);
                                   StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;//这个是正常的
                               }else
                               {   barrel_radius=-barrel_radius;//好习惯按时取反
                                   Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][1])/2);
                                   Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]);
                                   if(j==0)
                                       cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0];//出度
                               }
                           }
                           break;
                       default: break;
                   }
                   if(i+1==StateSet.Element_Num)
                       break;
                   switch(StateSet.Status_Order[i+1])
                   {
                       case SHARP_NUM:
                           break;
                       case S_SHAPE_NUM:
                           cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                           break;
                       default: break;
                   }//特殊元素和特殊元素之间的
                   for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                   {
                       Auto_Data_Write(temp_degree,Second_roads);
                   }
               }
               //结尾段直道拟合，可以取消
               for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
               {
                   Auto_Data_Write(temp_degree,Second_roads);
               }
               Auto_Data_Write(RecordNode.Start_degree-0.00001,Second_roads);//-0.00003
               StateSet.End_Count=CarStatusNode.Write_count;
               Auto_Data_Write(RecordNode.Start_degree-0.00001,Second_roads);//-0.00003
                     break;
                   case South:
                            //起点到第一个元素
                            switch(StateSet.Status_Order[0])
                            {
                                case SHARP_NUM:
                                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                                    break;
                                case S_SHAPE_NUM:
                                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                                    break;
                                default:break;
                            }
                            for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                            {
                                Auto_Data_Write(temp_degree,First_roads);
                            }//到第一个cutin前打直线
                            //急转弯前的拟合
                            for(;i<StateSet.Element_Num;i++)//遍历转弯前的特殊点
                            {
                                if(StateSet.Status_Order[i]==SHARP_NUM)
                                {
                                    break;
                                }
                                switch(StateSet.Status_Order[i])
                                {
                                    case SHARP_NUM:
                                        break;
                                    case S_SHAPE_NUM:
                                        member=i;
                                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                                        {
                                            if(j==0)
                                            {
                                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                                            }else
                                            {
                                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                                            }
                                        }
                                        break;
                                    default: break;
                                }
                                switch(StateSet.Status_Order[i+1])//一个特殊要素后的下一个特殊要素
                                {
                                    case SHARP_NUM:
                                        cutin_degree=RecordNode.Sharp_degree;break;
                                    case S_SHAPE_NUM:
                                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                                        break;
                                    default: break;
                                }
                                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                                {
                                    Auto_Data_Write(temp_degree,First_roads);//first，在第一段结尾处应该用Second_roads
                                }
                            }
                            //急转弯拟合
                            Auto_Data_Write(RecordNode.Sharp_degree,First_roads);////first，在第一段结尾处应该用Second_roads
                            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
                           // if(StateSet.Path==Left)temp_path=Right;else temp_path=Left;//First_roads//Second_roads
                            Arc_Fitting(Right,8);
                            i++;
                            switch(StateSet.Status_Order[i])
                            {
                                case SHARP_NUM:
                                    cutin_degree=RecordNode.Sharp_degree;
                                    break;
                                case S_SHAPE_NUM:
                                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1][0];
                                    break;
                                default: break;
                            }
                            for(temp_degree=RecordNode.Sharp_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                            {
                                Auto_Data_Write(temp_degree,Second_roads);//这里也是一样的，进行反转
                            }
                            for(;i<StateSet.Element_Num;i++)
                            {
                                switch(StateSet.Status_Order[i])
                                {

                                    case SHARP_NUM:
                                        break;
                                    case S_SHAPE_NUM:
                                        for(int j=StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1;j>=0;j--)//j表示锥桶位置，倒着来
                                        {
                                            if(j==(StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1))
                                            {//x进行反向继承，y进行mid计算
                                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j-1][1]);
                                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;//这个是正常的
                                            }else
                                            {   barrel_radius=-barrel_radius;//好习惯按时取反
                                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][1])/2);
                                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]);
                                                if(j==0)
                                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0];//出度
                                            }
                                        }
                                        break;
                                    default: break;
                                }
                                if(i+1==StateSet.Element_Num)
                                    break;
                                switch(StateSet.Status_Order[i+1])
                                {
                                    case SHARP_NUM:
                                        break;
                                    case S_SHAPE_NUM:
                                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                                        break;
                                    default: break;
                                }//特殊元素和特殊元素之间的
                                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                                {
                                    Auto_Data_Write(temp_degree,Second_roads);
                                }
                            }
                            //结尾段直道拟合，可以取消
                            for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
                                    {
                                        Auto_Data_Write(temp_degree,Second_roads);
                                    }
                            Auto_Data_Write(RecordNode.Start_degree+0.00001,Second_roads);
                            StateSet.End_Count=CarStatusNode.Write_count;
                            Auto_Data_Write(RecordNode.Start_degree+0.00001,Second_roads);
                            break;
                   default:
                       break;
          }
               f_close(file);
}
void Sub2_2Auto_Record_Create(void){//科目二专属点生成法 这里不增加科三的元素 一律按照default处理 中线取点法
    //这里也暂时用朝北发车，同时对于麻花我们将暂时使用学长的掉头方式，对First_roads和second进行复杂转化
    CarStatusNode.Write_count=0;
    double temp_degree;
    f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
    char str[]="#Latitude,Longitude,Write_count";
    f_write(file,str,strlen(str),&bw);
    f_write(file,"\n",1,&bw);
    double cutin_degree,cutout_degree;
    int i=0,member;//member用来记录去时候的全局特殊点位置;
    member=0;
    double s_shape_err=0;//用于纠正回来时的点的偏差
    double First_roads,Second_roads,barrel_radius;barrel_radius=0;
    //Get_Dot_ManualPoint();////在轨道中值处进行生成
    //mid_roads=CarStatusNode.Dots_GPSy;//用于计算桶宽
    //mid_roads=(120.313214+120.313174)/2;//数据测试代码PATH
    s_shape_err=TrackInfNode.starty-StateSet.sharp_data.Sharp_Point[1][1];
    if(StateSet.Path==Right)
    {
        First_roads=RecordNode.degree_right;//TrackInfNode.starty
        Second_roads=StateSet.sharp_data.Sharp_Point[0][1];
    }else
    {
        First_roads=StateSet.sharp_data.Sharp_Point[0][1];
        Second_roads=RecordNode.degree_right;
    }
       switch(RecordNode.direction)
       {
           case North:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                    break;
                default:break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,First_roads);
            }//到第一个cutin前打直线
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)//遍历转弯前的特殊点
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case SHARP_NUM:
                        break;
                    case S_SHAPE_NUM:
                        member=i;
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                    default: break;
                }
                switch(StateSet.Status_Order[i+1])//一个特殊要素后的下一个特殊要素
                {
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(temp_degree,Second_roads);//first，在第一段结尾处应该用Second_roads
                }
            }
            //急转弯拟合
            Auto_Data_Write(RecordNode.Sharp_degree,Second_roads);////first，在第一段结尾处应该用Second_roads
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            int temp_path;//仅作用于科目二的麻花掉头
            if(StateSet.Path==Left)temp_path=Right;else temp_path=Left;
            Arc_Fitting(temp_path,8);
            i++;

            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1][0];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(temp_degree,First_roads);//这里也是一样的，进行反转
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {

                    case SHARP_NUM:
                        break;
                    case S_SHAPE_NUM:
                        for(int j=StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1;j>=0;j--)//j表示锥桶位置，倒着来
                        {
                            if(j==(StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1))
                            {//x进行反向继承，y进行mid计算
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j-1][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;//这个是正常的
                            }else
                            {   barrel_radius=-barrel_radius;//好习惯按时取反
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]);
                                if(j==0)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0];//出度
                            }
                        }
                        break;
                    default: break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case SHARP_NUM:
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    default: break;
                }//特殊元素和特殊元素之间的
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(temp_degree,Second_roads);
                }
            }
            //结尾段直道拟合，可以取消
            for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            Auto_Data_Write(RecordNode.Start_degree-0.00001,Second_roads);//-0.00003
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(RecordNode.Start_degree-0.00001,Second_roads);//-0.00003
                  break;
                case South:
                         //起点到第一个元素
                         switch(StateSet.Status_Order[0])
                         {
                             case SHARP_NUM:
                                 cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                                 break;
                             case S_SHAPE_NUM:
                                 cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                                 break;
                             default:break;
                         }
                         for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                         {
                             Auto_Data_Write(temp_degree,First_roads);
                         }//到第一个cutin前打直线
                         //急转弯前的拟合
                         for(;i<StateSet.Element_Num;i++)//遍历转弯前的特殊点
                         {
                             if(StateSet.Status_Order[i]==SHARP_NUM)
                             {
                                 break;
                             }
                             switch(StateSet.Status_Order[i])
                             {
                                 case SHARP_NUM:
                                     break;
                                 case S_SHAPE_NUM:
                                     member=i;
                                     for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                                     {
                                         if(j==0)
                                         {
                                             Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                             StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                                         }else
                                         {
                                             Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                             Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                             if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                                 cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                                         }
                                     }
                                     break;
                                 default: break;
                             }
                             switch(StateSet.Status_Order[i+1])//一个特殊要素后的下一个特殊要素
                             {
                                 case SHARP_NUM:
                                     cutin_degree=RecordNode.Sharp_degree;break;
                                 case S_SHAPE_NUM:
                                     cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                                     break;
                                 default: break;
                             }
                             for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                             {
                                 Auto_Data_Write(temp_degree,Second_roads);//first，在第一段结尾处应该用Second_roads
                             }
                         }
                         //急转弯拟合
                         Auto_Data_Write(RecordNode.Sharp_degree,Second_roads);////first，在第一段结尾处应该用Second_roads
                         StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
                         if(StateSet.Path==Left)temp_path=Right;else temp_path=Left;
                         Arc_Fitting(temp_path,8);
                         i++;
                         switch(StateSet.Status_Order[i])
                         {
                             case SHARP_NUM:
                                 cutin_degree=RecordNode.Sharp_degree;
                                 break;
                             case S_SHAPE_NUM:
                                 cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1][0];
                                 break;
                             default: break;
                         }
                         for(temp_degree=RecordNode.Sharp_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                         {
                             Auto_Data_Write(temp_degree,First_roads);//这里也是一样的，进行反转
                         }
                         for(;i<StateSet.Element_Num;i++)
                         {
                             switch(StateSet.Status_Order[i])
                             {

                                 case SHARP_NUM:
                                     break;
                                 case S_SHAPE_NUM:
                                     for(int j=StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1;j>=0;j--)//j表示锥桶位置，倒着来
                                     {
                                         if(j==(StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[member]]-1))
                                         {//x进行反向继承，y进行mid计算
                                             Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j-1][1]);
                                             StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;//这个是正常的
                                         }else
                                         {   barrel_radius=-barrel_radius;//好习惯按时取反
                                             Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][1])/2);
                                             Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j+1][1]);
                                             if(j==0)
                                                 cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[member]][j][0];//出度
                                         }
                                     }
                                     break;
                                 default: break;
                             }
                             if(i+1==StateSet.Element_Num)
                                 break;
                             switch(StateSet.Status_Order[i+1])
                             {
                                 case SHARP_NUM:
                                     break;
                                 case S_SHAPE_NUM:
                                     cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                                     break;
                                 default: break;
                             }//特殊元素和特殊元素之间的
                             for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                             {
                                 Auto_Data_Write(temp_degree,Second_roads);
                             }
                         }
                         //结尾段直道拟合，可以取消
                         for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
                                 {
                                     Auto_Data_Write(temp_degree,Second_roads);
                                 }
                         Auto_Data_Write(RecordNode.Start_degree+0.00001,Second_roads);
                         StateSet.End_Count=CarStatusNode.Write_count;
                         Auto_Data_Write(RecordNode.Start_degree+0.00001,Second_roads);
                         break;
                default:
                    break;
       }
            f_close(file);
}
void Sub3_Auto_Record_Create(void)//科目三专属点生成法
{
    CarStatusNode.Write_count=0;
    double temp_degree,temp_x;
    f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
    //f_open(file,"2.txt",FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
    char str[]="#Latitude,Longitude,Write_count";
    f_write(file,str,strlen(str),&bw);
    f_write(file,"\n",1,&bw);
    double cutin_degree,cutout_degree;
    int i=0;
    double First_roads,Second_roads;
    if(StateSet.Path==Right)
    {
        First_roads=RecordNode.degree_right;
        Second_roads=RecordNode.degree_left;
    }else
    {
        First_roads=RecordNode.degree_left;
        Second_roads=RecordNode.degree_right;
    }
    switch(RecordNode.direction)
    {
        case North:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][0];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[0][0][0];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[0][0][0];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[0][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                    break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,First_roads);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        //写入特殊点的起始点
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        //坡的个数【坡在特殊点中第几次出现】——》当前坡在坡中的位置=0 Hill_Count用于hill中的位置——》所有点包括特殊点中的位置映射
                        //CarStatusNode.Write_count在data——write中会递增
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        //写入特殊点的结束点
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        //出度设置为特殊点的结束点
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                }
                for(temp_degree=cutout_degree+0.00001;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(temp_degree,First_roads);
                }
            }
            //急转弯拟合
            Auto_Data_Write(RecordNode.Sharp_degree,First_roads);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {   //这里的写入发生问题
               Auto_Data_Write(temp_degree,Second_roads);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                }
                for(temp_degree=cutout_degree-0.00001;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(temp_degree,Second_roads);
                }
            }
            //结尾段直道拟合，可以取消
            for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            Auto_Data_Write(RecordNode.Start_degree-0.00001,Second_roads);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(RecordNode.Start_degree-0.00001,Second_roads);
            break;
        case South:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][0];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[0][0][0];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[0][0][0];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[0][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                    break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(temp_degree,First_roads);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                }
                for(temp_degree=cutout_degree-0.00001;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(temp_degree,First_roads);
                }
            }
            //急转弯拟合
            Auto_Data_Write(RecordNode.Sharp_degree,First_roads);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                }
                for(temp_degree=cutout_degree+0.00001;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(temp_degree,Second_roads);
                }
            }
            for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            Auto_Data_Write(RecordNode.Start_degree+0.00001,Second_roads);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(RecordNode.Start_degree+0.00001,Second_roads);
            break;
        case East:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][1];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[0][0][1];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[0][0][1];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[0][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][1];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][1];
                    break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(First_roads,temp_degree);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(First_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(First_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(First_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(First_roads,temp_degree);
                }
            }
            //急转弯拟合
            Auto_Data_Write(First_roads,RecordNode.Sharp_degree);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(Second_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(Second_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(Second_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                }
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(Second_roads,temp_degree);
                }
            }
            for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            Auto_Data_Write(Second_roads,RecordNode.Start_degree-0.00003);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(Second_roads,RecordNode.Start_degree-0.00003);
            break;
        case West:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][1];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[0][0][1];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[0][0][1];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[0][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][1];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][1];
                    break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(First_roads,temp_degree);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(First_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(First_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(First_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                }
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(First_roads,temp_degree);
                }
            }
            //急转弯拟合
            Auto_Data_Write(First_roads,RecordNode.Sharp_degree);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case BUMPY_NUM:
                    cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case BRIDGE_NUM:
                    cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case LAWN_NUM:
                    cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BUMPY_NUM:
                        Auto_Data_Write(Second_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case BRIDGE_NUM:
                        Auto_Data_Write(Second_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case LAWN_NUM:
                        Auto_Data_Write(Second_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BUMPY_NUM:
                        cutin_degree=StateSet.bumpy_data.BUMPY_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case BRIDGE_NUM:
                        cutin_degree=StateSet.bridge_data.BRIDGE_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case LAWN_NUM:
                        cutin_degree=StateSet.lawn_data.LAWN_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(Second_roads,temp_degree);
                }
            }
            for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            Auto_Data_Write(Second_roads,RecordNode.Start_degree+0.00001);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(Second_roads,RecordNode.Start_degree+0.00001);
            break;
        case Random_Direciton:
            break;
    }

    f_close(file);
}
void Auto_Record_Create(void)//一般生成轨迹  可以供学习 对于科三的特殊点，一律default处理
{
    CarStatusNode.Write_count=0;
    double temp_degree;
    f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
    //f_open(file,"2.txt",FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
    char str[]="#Latitude,Longitude,Write_count";
    f_write(file,str,strlen(str),&bw);
    f_write(file,"\n",1,&bw);
    double cutin_degree,cutout_degree;
    int i=0;
    double First_roads,Second_roads;
    if(StateSet.Path==Right)
    {
        First_roads=RecordNode.degree_right;
        Second_roads=RecordNode.degree_left;
    }else
    {
        First_roads=RecordNode.degree_left;
        Second_roads=RecordNode.degree_right;
    }
    switch(RecordNode.direction)
    {
        case North:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,First_roads);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        //写入特殊点的起始点
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        //坡的个数【坡在特殊点中第几次出现】——》当前坡在坡中的位置=0 Hill_Count用于hill中的位置——》所有点包括特殊点中的位置映射
                        //CarStatusNode.Write_count在data——write中会递增
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        //写入特殊点的结束点
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        //出度设置为特殊点的结束点
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                    default: break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(temp_degree,First_roads);
                }
            }
            //急转弯拟合
            Auto_Data_Write(RecordNode.Sharp_degree,First_roads);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {   //这里的写入发生问题
               Auto_Data_Write(temp_degree,Second_roads);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
//                    case LAWN_NUM:
//                        Auto_Data_Write(StateSet.lawn_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
//                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
//                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
//                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
//                        break;

                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                    default: break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(temp_degree,Second_roads);
                }
            }
            //结尾段直道拟合，可以取消
            for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            Auto_Data_Write(RecordNode.Start_degree-0.00003,Second_roads);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(RecordNode.Start_degree-0.00003,Second_roads);
            break;
        case South:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][0];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][0];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(temp_degree,First_roads);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],First_roads);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],First_roads);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                    default: break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(temp_degree,First_roads);
                }
            }
            //急转弯拟合
            Auto_Data_Write(RecordNode.Sharp_degree,First_roads);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][0];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0],Second_roads);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0],Second_roads);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0];
                            }
                        }
                        break;
                    default: break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][0];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(temp_degree,Second_roads);
                }
            }
            for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(temp_degree,Second_roads);
            }
            Auto_Data_Write(RecordNode.Start_degree+0.00003,Second_roads);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(RecordNode.Start_degree+0.00003,Second_roads);
            break;
        case East:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][1];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][1];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(First_roads,temp_degree);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                    default: break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(First_roads,temp_degree);
                }
            }
            //急转弯拟合
            Auto_Data_Write(First_roads,RecordNode.Sharp_degree);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                    default: break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(Second_roads,temp_degree);
                }
            }
            for(temp_degree=cutout_degree;temp_degree>=RecordNode.Start_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            Auto_Data_Write(Second_roads,RecordNode.Start_degree-0.00003);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(Second_roads,RecordNode.Start_degree-0.00003);
            break;
        case West:
            //起点到第一个元素
            switch(StateSet.Status_Order[0])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[0][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=StateSet.sharp_data.Sharp_Point[0][1];
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[0][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[0][0][1];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Start_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
            {
                Auto_Data_Write(First_roads,temp_degree);
            }
            //急转弯前的拟合
            for(;i<StateSet.Element_Num;i++)
            {
                if(StateSet.Status_Order[i]==SHARP_NUM)
                {
                    break;
                }
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][0]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(First_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][0]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                    default: break;
                }
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        cutin_degree=RecordNode.Sharp_degree;
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree>=cutin_degree;temp_degree-=0.00001)
                {
                    Auto_Data_Write(First_roads,temp_degree);
                }
            }
            //急转弯拟合
            Auto_Data_Write(First_roads,RecordNode.Sharp_degree);
            StateSet.sharp_data.Sharp_Count=CarStatusNode.Write_count;
            Arc_Fitting(StateSet.Path,8);
            i++;
            //急转弯后的第一个元素
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case SHARP_NUM:
                    cutin_degree=RecordNode.Sharp_degree;
                    break;
                case WRAP_NUM:
                    cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                case S_SHAPE_NUM:
                    cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][0][1];
                    break;
                default: break;
            }
            for(temp_degree=RecordNode.Sharp_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            for(;i<StateSet.Element_Num;i++)
            {
                switch(StateSet.Status_Order[i])
                {
                    case HILL_NUM:
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(Second_roads,StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i]][1][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1]);
                        StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                        Auto_Data_Write(StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][0],StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][1][1]);
                        cutout_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        for(int j=0;j<StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]];j++)
                        {
                            if(j==0)
                            {
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[i]]=CarStatusNode.Write_count;
                            }else
                            {
                                Auto_Data_Write((StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][0]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0])/2,(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j-1][1]+StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1])/2);
                                Auto_Data_Write(StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][0],StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1]);
                                if(j==StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]-1)
                                    cutout_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i]][j][1];
                            }
                        }
                        break;
                    default: break;
                }
                if(i+1==StateSet.Element_Num)
                    break;
                switch(StateSet.Status_Order[i+1])
                {
                    case HILL_NUM:
                        cutin_degree=StateSet.hill_data.Hill_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case SHARP_NUM:
                        break;
                    case WRAP_NUM:
                        cutin_degree=StateSet.wrap_data.Wrap_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    case S_SHAPE_NUM:
                        cutin_degree=StateSet.s_shape_data.S_Shape_Point[StateSet.StatusOrder_Count[i+1]][0][1];
                        break;
                    default: break;
                }
                for(temp_degree=cutout_degree;temp_degree<=cutin_degree;temp_degree+=0.00001)
                {
                    Auto_Data_Write(Second_roads,temp_degree);
                }
            }
            for(temp_degree=cutout_degree;temp_degree<=RecordNode.Start_degree;temp_degree+=0.00001)
            {
                Auto_Data_Write(Second_roads,temp_degree);
            }
            Auto_Data_Write(Second_roads,RecordNode.Start_degree+0.00003);
            StateSet.End_Count=CarStatusNode.Write_count;
            Auto_Data_Write(Second_roads,RecordNode.Start_degree+0.00003);
            break;
        case Random_Direciton:
            break;
    }

    f_close(file);
}
void Auto_Create(void)
{
    if (FATFSStateNode.Recording==1)  //开始离线数据
    {
        Auto_Degree_Create();//踩完特殊点，进行区域边线经纬度赋值
        if(RecordNode.degree_right>30&&RecordNode.degree_left>30)
        {   //这里进行科目点位分支判断
            switch(Manual_Flag_Inf.subject_mode){
                case 1://科目一
                    Sub1_Auto_Record_Create();break;
                case 2://科目二
                    Sub2_Auto_Record_Create();break;
                case 3://科目三
                    Sub3_Auto_Record_Create();break;
                case 4://科目四
                    Sub2_2Auto_Record_Create();break;
                default ://默认 18届
                    Auto_Record_Create();break;
            }
            //Auto_Record_Create();//根据特殊点与边线进行自动生成点
            Special_Point_Function(0);
        }
        FATFSStateNode.Recording=0;
    }
}
