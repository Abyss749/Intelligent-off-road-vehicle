/*
 * Flash_Data_Function.c
 *
 *  Created on: 2023年6月30日
 *      Author: oldartist
 */
#include"Flash_Data_Function.h"
/*
 * 往sd卡写入数据
 */
void SD_Data_Record(FIL *file)
{
    FATFSStateNode.Res = f_write(file,"$A,",3,&bw); // 写入文件头标识 "$A,"，长度为3字节
    u8 i;
    char data[100] = {0}; // 定义一个长度为100的字符数组，用于存储数据
    for (i=0;i<LineNum;i++) // 遍历每一行数据
    {
      if (RowNode[i].logflag==1) // 检查当前行是否需要记录（logflag为1表示需要记录）
      {
          memset(data,0,sizeof data); // 初始清空data数组
          if (RowNode[i].floatflag == 1) // 如果当前行数据为单精度浮点数
              sprintf(data,"%.3f",*(float *)RowNode[i].data); // 格式化为保留3位小数的浮点数字符串
          else if (RowNode[i].floatflag==2) // 如果当前行数据为双精度浮点数
          {
              double_to_string(*(double *)RowNode[i].data,data,RowNode[i].intlenth,RowNode[i].floatlenth); // 转换为字符串
          }
          else // 如果当前行数据为整数
              sprintf(data,"%d",*(int *)RowNode[i].data); // 格式化为整数字符串

          f_write(ftemp,data,strlen(data),&bw); // 将数据写入临时文件
          f_write(ftemp,",",1,&bw); // 写入分隔符 ","
      }

    }
}
void Sd_WriteIntdata(FIL *File,int data)
{
    char str[100];
    sprintf(str,"%d",data);
    f_write(file,str,strlen(str),&bw);
}
void Sd_WriteDoubledata(FIL *File,double data)
{
    char str[100];
    double_to_string(data,str,3,6);
    f_write(File,str,strlen(str),&bw);
}
/*
 * sd数据读入单片机
 */
void SD_Data_Read(void)
{
    char str[200];
    volatile u8 i;
    u8 index[LineNum];

    for (i = 0;i < 20 && TrackInfNode.endflag == 0 ;)
    {
        f_gets(str,200,file,1);
        FATFSStateNode.UploadRes =  f_eof (file);
        if (FATFSStateNode.UploadRes != 0)
        {
            //到达文件结尾,读取停止
            FATFSStateNode.Reading = 0;
            TrackInfNode.endflag = 1;  //赛道数据读取完毕
            if(i==0)
            {
                TrackInfNode.endx = TrackInfNode.expect[!CarStatusNode.refreshflag][19][1];  //说明赛道终点在上个数组末尾
                TrackInfNode.endy = TrackInfNode.expect[!CarStatusNode.refreshflag][19][2];  //说明赛道终点在上个数组末尾
            }else
            {
                TrackInfNode.endx = TrackInfNode.expect[CarStatusNode.refreshflag][i-1][1];
                TrackInfNode.endy = TrackInfNode.expect[CarStatusNode.refreshflag][i-1][2];
            }
            i=20;
            f_close(file);
            break;
        }
        if (str[0] == '$')  //判断是否有效
        {
            Get_Comma(str,index);

            TrackInfNode.expect[CarStatusNode.refreshflag][i][1] =  string_to_double(str,index,1);
            TrackInfNode.expect[CarStatusNode.refreshflag][i][2] =  string_to_double(str,index,2);
            TrackInfNode.expect_count[CarStatusNode.refreshflag][i]=string_to_double(str,index,3);
            i++;
        }
    }
    FATFSStateNode.Reading = 0;
}
/*
 * sd数据操作
 */
void DataOperate(void)
{

    /*
    sd卡解析数据
    */
    if (FATFSStateNode.Reading==1&&FATFSStateNode.ReadingFlag==0)//reading
    {
        Special_Point_Function(1);
        char str[200];
        FATFSStateNode.Res=f_open(file,FATFSStateNode.FileName,FA_READ|FA_OPEN_ALWAYS);
        f_gets(str,200,file,1);
        FATFSStateNode.UploadRes =  f_eof (file);
        if (FATFSStateNode.UploadRes != 0)//检查文件是否结束，结果存储在UploadRes中
        {
            //到达文件结尾,读取停止
            FATFSStateNode.Reading=0;
            FATFSStateNode.Empty_Flag=1;
            f_close(file);
        }else
        {
            TrackInfNode.Read_Flag=1;
            FATFSStateNode.ReadingFlag=1;
        }
    }
    else if (FATFSStateNode.Reading==1&&FATFSStateNode.Res==FR_OK )
    {
        SD_Data_Read();
    }
    else if (FATFSStateNode.Reading==0&&FATFSStateNode.ReadingFlag==1)
    {
        FATFSStateNode.ReadingFlag=0;
        FATFSStateNode.Reading = 0;
        CarStatusNode.trackinf = 1;
    }
}

/*特殊点的读写操作
 * mode0:record时在结尾单开一个txt文件来写入特殊点
 * mode1:read时在开头读入mode0写的特殊点
 * mode2:log模式在文本最后写入一些特殊点
 */
void Special_Point_Function(int mode)
{
    char Subsidiary_data[200];
    char temp[100];
    u8 index[20];

    switch(mode)
    {
        case 0:
            f_open(file,FATFSStateNode.SubsidiaryFileName,FA_WRITE|FA_CREATE_ALWAYS);  //格式化文件
            f_close(file);
            f_open(file,FATFSStateNode.SubsidiaryFileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件
            char str[]="#Start_gpsX,Start_gpsY,Degree_right,Degree_left,Start_degree,Degree_Sharp,";
            f_write(file,str,strlen(str),&bw);
            f_write(file,"\n",1,&bw);
            f_write(file,",",1,&bw);//以，为开头

            Sd_WriteDoubledata(file,TrackInfNode.startx);
            f_write(file,",",1,&bw);

            Sd_WriteDoubledata(file,TrackInfNode.starty);
            f_write(file,",",1,&bw);

            Sd_WriteDoubledata(file,RecordNode.degree_right);
            f_write(file,",",1,&bw);

            //Sd_WriteDoubledata(file,RecordNode.degree_Barrel);
            Sd_WriteDoubledata(file,RecordNode.degree_left);
            f_write(file,",",1,&bw);

            Sd_WriteDoubledata(file,RecordNode.Start_degree);
            f_write(file,",",1,&bw);

            Sd_WriteDoubledata(file,RecordNode.Sharp_degree);
            f_write(file,",",1,&bw);

            f_write(file,"\n",1,&bw);
            //发车车道
            f_write(file,"PATH",4,&bw);
            f_write(file,"\n",1,&bw);
            if(StateSet.Path==Right){
                f_write(file,"$A,1",4,&bw);
                 f_write(file,",",1,&bw);
                 f_write(file,"\n",1,&bw);}//
            else{
                f_write(file,"$A,0",4,&bw);
                f_write(file,",",1,&bw);
                f_write(file,"\n",1,&bw);}


            f_write(file,"COUNT",5,&bw);
            f_write(file,"\n",1,&bw);
            //hill_count
            f_write(file,"$A,",3,&bw);
            for(int i=0;i<StateSet.hill_data.Hill_Num;i++)
            {
                Sd_WriteIntdata(file,StateSet.hill_data.Hill_Count[i]);
                f_write(file,",",1,&bw);
            }
            f_write(file,"\n",1,&bw);
            //sharp_count
            f_write(file,"$A,",3,&bw);
            Sd_WriteIntdata(file,StateSet.sharp_data.Sharp_Count);
            f_write(file,",",1,&bw);
            f_write(file,"\n",1,&bw);
            //wrap_count
            f_write(file,"$A,",3,&bw);
            for(int i=0;i<StateSet.wrap_data.Wrap_Num;i++)
            {
                Sd_WriteIntdata(file,StateSet.wrap_data.Wrap_Count[i]);
                f_write(file,",",1,&bw);
            }
            f_write(file,"\n",1,&bw);
            //s_count
            f_write(file,"$A,",3,&bw);
            for(int i=0;i<StateSet.s_shape_data.S_SHAPE_Num;i++)
            {
                Sd_WriteIntdata(file,StateSet.s_shape_data.S_SHAPE_Count[i]);
                f_write(file,",",1,&bw);
            }
            f_write(file,"\n",1,&bw);
            //end
            f_write(file,"$A,",3,&bw);
            Sd_WriteIntdata(file,StateSet.End_Count);
            f_write(file,",",1,&bw);
            f_write(file,"\n",1,&bw);
            //bumpy
            f_write(file,"$A,",3,&bw);
            for(int i=0;i<StateSet.bumpy_data.BUMPY_Num;i++)
            {
                Sd_WriteIntdata(file,StateSet.bumpy_data.BUMPY_Count[i]);
                f_write(file,",",1,&bw);
            }
            f_write(file,"\n",1,&bw);
            //lawn
            f_write(file,"$A,",3,&bw);
            for(int i=0;i<StateSet.lawn_data.LAWN_Num;i++)
            {
                Sd_WriteIntdata(file,StateSet.lawn_data.LAWN_Count[i]);
                f_write(file,",",1,&bw);
            }
            f_write(file,"\n",1,&bw);
            //bridge
            f_write(file,"$A,",3,&bw);
            for(int i=0;i<StateSet.bridge_data.BRIDGE_Num;i++)
            {
                Sd_WriteIntdata(file,StateSet.bridge_data.BRIDGE_Count[i]);
                f_write(file,",",1,&bw);
            }
            f_write(file,"\n",1,&bw);

            f_close(file);  //关闭文件
            break;
        case 1:
            f_open(file,FATFSStateNode.SubsidiaryFileName,FA_READ|FA_OPEN_ALWAYS);  //打开文件
            f_gets(temp,100,file,1);//把第一行文本读了
            f_gets(Subsidiary_data,200,file,1);
            //f_gets(Subsidiary_data,200,file,2);
            Get_Comma(Subsidiary_data,index);//index为逗号所在位置索引
            //int read_count=1;
            int read_count=1;
            TrackInfNode.Record_startx=string_to_double(Subsidiary_data,index,read_count);read_count++;
            TrackInfNode.Record_starty=string_to_double(Subsidiary_data,index,read_count);read_count++;
            RecordNode.degree_right=string_to_double(Subsidiary_data,index,read_count);read_count++;
            RecordNode.degree_left=string_to_double(Subsidiary_data,index,read_count);read_count++;
            RecordNode.Start_degree=string_to_double(Subsidiary_data,index,read_count);read_count++;
            RecordNode.Sharp_degree=string_to_double(Subsidiary_data,index,read_count);read_count++;
            //发车车道
            memset(temp,0,sizeof temp);
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(temp,100,file,1);//读PATH行
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            int path_temp=(int)string_to_double(Subsidiary_data,index,1);//有问题///////////////
            if(path_temp)
                StateSet.Flash_Path=Right;
            else
                StateSet.Flash_Path=Left;
            //读取COUNT行
            memset(temp,0,sizeof temp);
            f_gets(temp,100,file,1);//读COUNT行
            //hill_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            for(int i=0;i<StateSet.hill_data.Hill_Num;i++)
            {
                StateSet.hill_data.Hill_Count[i]=(int)string_to_double(Subsidiary_data,index,i+1);
            }
            //sharp_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            StateSet.sharp_data.Sharp_Count=(int)string_to_double(Subsidiary_data,index,1);
            //wrap_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            for(int i=0;i<StateSet.wrap_data.Wrap_Num;i++)
            {
                StateSet.wrap_data.Wrap_Count[i]=(int)string_to_double(Subsidiary_data,index,i+1);
            }
            //s_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            for(int i=0;i<StateSet.s_shape_data.S_SHAPE_Num;i++)
            {
                StateSet.s_shape_data.S_SHAPE_Count[i]=(int)string_to_double(Subsidiary_data,index,i+1);
            }
            //end
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            StateSet.End_Count=(int)string_to_double(Subsidiary_data,index,1);
            //bumpy_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            for(int i=0;i<StateSet.bumpy_data.BUMPY_Num;i++)
            {
                StateSet.bumpy_data.BUMPY_Count[i]=(int)string_to_double(Subsidiary_data,index,i+1);
            }
            //lawn_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            for(int i=0;i<StateSet.lawn_data.LAWN_Num;i++)
            {
                StateSet.lawn_data.LAWN_Count[i]=(int)string_to_double(Subsidiary_data,index,i+1);
            }
            //bridge_count
            memset(Subsidiary_data,0,sizeof Subsidiary_data);
            memset(index,0,sizeof index);
            f_gets(Subsidiary_data,200,file,1);
            Get_Comma(Subsidiary_data,index);
            for(int i=0;i<StateSet.bridge_data.BRIDGE_Num;i++)
            {
                StateSet.bridge_data.BRIDGE_Count[i]=(int)string_to_double(Subsidiary_data,index,i+1);
            }
            f_close(file);  //关闭文件
            break;
    }
}

void Single_DoubleData_Write(double data,int intlenth,int floatlenth)
{
    char buf[20];
    static int count_write=0;
    if(Manual_Flag_Inf.Single_Data_write_flag)
    {
        if(!count_write)  FATFSStateNode.Res = f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件

        count_write=1;
        double_to_string(data,buf,intlenth,floatlenth);
        f_write(file,buf,strlen(buf),&bw);
        f_write(file,",",1,&bw);
    }
    if(count_write==1&&!Manual_Flag_Inf.Single_Data_write_flag)
    {
        f_close(file);
        count_write=0;
    }
}
void Single_FloatData_Write(float data)
{
    char buf[20];
    static int count_write=0;
    if(Manual_Flag_Inf.Single_Data_write_flag)
    {
        if(!count_write)  FATFSStateNode.Res = f_open(file,FATFSStateNode.FileName,FA_WRITE|FA_OPEN_ALWAYS);  //打开文件

        count_write=1;
        sprintf(buf,"%.6f",data);
        f_write(file,buf,strlen(buf),&bw);
        f_write(file,",",1,&bw);
    }
    if(count_write==1&&!Manual_Flag_Inf.Single_Data_write_flag)
    {
        f_close(file);
        count_write=0;
    }
}
FlashDateInf FlashDatep[Flash_Data_Num];
void Parameters_FlashInit(void)//通过文件结构体赋值更清楚
{
    u8 num=0;

    FlashDatep[num].label = "StraightKp"; // 将FlashDatep数组中第num个元素的label成员设置为字符串"StraightKp"
    FlashDatep[num].intlenth = 3;        // 将FlashDatep数组中第num个元素的intlenth成员设置为整数3
    FlashDatep[num].floatlenth = 0;      // 将FlashDatep数组中第num个元素的floatlenth成员设置为整数0
    FlashDatep[num].data = &StraightPID.kp; // 将FlashDatep数组中第num个元素的data成员设置为指向StraightPID结构体中kp成员的指针
    FlashDatep[num].floatflag = 1;       // 将FlashDatep数组中第num个元素的floatflag成员设置为整数1
    num++;                               // 将num变量的值增加1，用于指向FlashDatep数组的下一个元素

    FlashDatep[num].label = "StraightKd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &StraightPID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "S_ShapeKp";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &S_ShapePID.kp;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "S_ShapeKd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &S_ShapePID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Radius_Kp";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Radius_Closed_PID.kp;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Radius_Kd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Radius_Closed_PID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Inner_Kp";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_inner_PID.kp;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Inner_Kd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_inner_PID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Outer_Kp";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_outer_PID.kp;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Outer_Kd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_outer_PID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Inner_Kd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_inner_PID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Outer_Kp";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_outer_PID.kp;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Outer_Kd";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Cascade_outer_PID.kd;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "ServoMax";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &PwmInfNode.ServoMax;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "ServoMid";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &PwmInfNode.ServoMid;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "ServoMin";
    FlashDatep[num].intlenth = 3;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &PwmInfNode.ServoMin;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "GPSIMUYaw_CorK";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 3;
    FlashDatep[num].data = &CarStatusNode.GPSIMUYaw_CorK;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "w_c";
    FlashDatep[num].intlenth = 2;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &LP_2Order_Filter_struct.omega_c;
    FlashDatep[num].floatflag = 1;
    num++;

//    FlashDatep[num].label = "Mathoy_kp";
//    FlashDatep[num].intlenth = 2;
//    FlashDatep[num].floatlenth = 2;
//    FlashDatep[num].data = &twoKp;
//    FlashDatep[num].floatflag = 1;
//    num++;
//
//    FlashDatep[num].label = "Mathoy_ki";
//    FlashDatep[num].intlenth = 2;
//    FlashDatep[num].floatlenth = 2;
//    FlashDatep[num].data = &twoKi;
//    FlashDatep[num].floatflag = 1;
//    num++;
        //模糊pid的存储
        FlashDatep[num].label = "FUZZEY_KP";
        FlashDatep[num].intlenth = 2;
        FlashDatep[num].floatlenth = 3;
        FlashDatep[num].data = &(pid_vector[0]->kp);
        FlashDatep[num].floatflag = 1;
        num++;
        FlashDatep[num].label = "FUZZEY_KD";
        FlashDatep[num].intlenth = 2;
        FlashDatep[num].floatlenth = 3;
        FlashDatep[num].data = &(pid_vector[0]->kd);
        FlashDatep[num].floatflag = 1;
        num++;

    FlashDatep[num].label = "Str_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &Basic[STRAIGHT_ROAD].Change_Point_Distance;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Str_speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[STRAIGHT_ROAD].expect_speed;
    FlashDatep[num].floatflag = 1;
    num++;
    //预备坡道
    FlashDatep[num].label = "Pre_Hill_Count";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[PRE_HILL].Reduction_Count;
    FlashDatep[num].floatflag = 0;
    num++;

    FlashDatep[num].label = "Pre_Hill_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &Basic[PRE_HILL].Change_Point_Distance;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Pre_Hill_Speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[PRE_HILL].expect_speed;
    FlashDatep[num].floatflag = 1;
    num++;
    //坡道
    FlashDatep[num].label = "Hill_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &Basic[HILL].Change_Point_Distance;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Hill_Speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[HILL].expect_speed;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Hill_JudegeRoll";
    FlashDatep[num].intlenth = 2;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[HILL].Hill_JudgeRoll;
    FlashDatep[num].floatflag = 1;
    num++;
    //急转弯预备
    FlashDatep[num].label = "Pre_Sharp_Count";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[PRE_SHARP].Reduction_Count;
    FlashDatep[num].floatflag = 0;
    num++;

    FlashDatep[num].label = "Pre_Sharp_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &(Basic[PRE_SHARP].Change_Point_Distance);
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Pre_Sharp_Speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &(Basic[PRE_SHARP].expect_speed);
    FlashDatep[num].floatflag = 1;
    num++;
    //急转弯
    FlashDatep[num].label = "Sharp_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &(Basic[SHARP_TURN].Change_Point_Distance);
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Sharp_Speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &(Basic[SHARP_TURN].expect_speed);
    FlashDatep[num].floatflag = 1;
    num++;

    //预备绕桶
    FlashDatep[num].label = "Pre_Wrap_Count";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &(Basic[PRE_WRAPPING].Reduction_Count);
    FlashDatep[num].floatflag = 0;
    num++;

//    FlashDatep[num].label = "Pre_Wrap_Cpd";
//    FlashDatep[num].intlenth = 1;
//    FlashDatep[num].floatlenth = 1;
//    FlashDatep[num].data = &Basic[PRE_WRAPPING].Change_Point_Distance;
//    FlashDatep[num].floatflag = 1;
//    num++;
//
//    FlashDatep[num].label = "Pre_Wrap_Speed";
//    FlashDatep[num].intlenth = 4;
//    FlashDatep[num].floatlenth = 0;
//    FlashDatep[num].data = &Basic[PRE_WRAPPING].expect_speed;
//    FlashDatep[num].floatflag = 1;
//    num++;
//    //绕桶
//    FlashDatep[num].label = "Wrap_R";
//    FlashDatep[num].intlenth = 1;
//    FlashDatep[num].floatlenth = 1;
//    FlashDatep[num].data = &Basic[WRAPPING_BARREL].SetRadius;
//    FlashDatep[num].floatflag = 1;
//    num++;
//
//    FlashDatep[num].label = "Wrap_Speed";
//    FlashDatep[num].intlenth = 4;
//    FlashDatep[num].floatlenth = 0;
//    FlashDatep[num].data = &Basic[WRAPPING_BARREL].expect_speed;
//    FlashDatep[num].floatflag = 1;
//    num++;
    FlashDatep[num].label = "heng";
        FlashDatep[num].intlenth = 2;
        FlashDatep[num].floatlenth = 1;
        FlashDatep[num].data = &(CarStatusNode.sharp_offsety);
        FlashDatep[num].floatflag = 2;
        num++;
        FlashDatep[num].label = "zong";
        FlashDatep[num].intlenth = 2;
        FlashDatep[num].floatlenth = 1;
        FlashDatep[num].data = &(CarStatusNode.sharp_offsetx);
        FlashDatep[num].floatflag = 2;
        num++;
        FlashDatep[num].label = "imu_offset";
        FlashDatep[num].intlenth = 1;
        FlashDatep[num].floatlenth = 3;
        FlashDatep[num].data = &CarStatusNode.imu_offset;
        FlashDatep[num].floatflag = 1;
        num++;
        FlashDatep[num].label = "Bra_Dis";
        FlashDatep[num].intlenth = 2;
        FlashDatep[num].floatlenth = 0;
        FlashDatep[num].data = &(CarStatusNode.brake_distance);
        FlashDatep[num].floatflag = 0;
        num++;

    //预备s弯道

    FlashDatep[num].label = "Pre_S_Count";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &(Basic[PRE_S_SHAPE].Reduction_Count);
    FlashDatep[num].floatflag = 0;
    num++;

    FlashDatep[num].label = "Pre_S_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &Basic[PRE_S_SHAPE].Change_Point_Distance;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "Pre_S_Speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[PRE_S_SHAPE].expect_speed;
    FlashDatep[num].floatflag = 1;
    num++;

    //s弯道
    FlashDatep[num].label = "S_Cpd";
    FlashDatep[num].intlenth = 1;
    FlashDatep[num].floatlenth = 1;
    FlashDatep[num].data = &Basic[S_SHAPE_ROAD].Change_Point_Distance;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "S_Speed";
    FlashDatep[num].intlenth = 4;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[S_SHAPE_ROAD].expect_speed;
    FlashDatep[num].floatflag = 1;
    num++;

    FlashDatep[num].label = "S_GapYaw";
    FlashDatep[num].intlenth = 2;
    FlashDatep[num].floatlenth = 0;
    FlashDatep[num].data = &Basic[S_SHAPE_ROAD].Judge_GapYaw;
    FlashDatep[num].floatflag = 1;
    num++;

    for(int i = 0;i < Flash_Data_Num;i++)
    {
        FATFSStateNode.FlashList[i] = FlashDatep[i].label;
    }
}
void Parameters_FlashWrite(void)
{
    f_open(ftemp,FATFSStateNode.FlashData,FA_WRITE|FA_CREATE_ALWAYS);  //打开文件
    f_write(ftemp,"#,",1,&bw);
    for (int i = 0;i <Flash_Data_Num;i++)
    {
      f_write(ftemp,FATFSStateNode.FlashList[i],strlen(FATFSStateNode.FlashList[i]),&bw);
      f_write(ftemp,",",1,&bw);
    }
    f_write(ftemp,"\n",1,&bw);

    f_write(ftemp,"$A,",3,&bw);
    char data[100];
    for (int i=0;i<Flash_Data_Num;i++)
    {
      memset(data,0,sizeof data);
      if (FlashDatep[i].floatflag == 1)
          float_to_string(*(float *)FlashDatep[i].data,data,FlashDatep[i].intlenth,FlashDatep[i].floatlenth);
      else if (RowNode[i].floatflag==2)
          double_to_string(*(double *)FlashDatep[i].data,data,FlashDatep[i].intlenth,FlashDatep[i].floatlenth);
      else
          sprintf(data,"%d",*(int *)FlashDatep[i].data);

      f_write(ftemp,data,strlen(data),&bw);
      f_write(ftemp,",",1,&bw);
    }
    f_close(ftemp);
}
void Parameters_FlashRead(void) // 定义一个名为Parameters_FlashRead的函数，无参数，无返回值
{
    f_open(file,FATFSStateNode.FlashData,FA_READ|FA_OPEN_ALWAYS);  // 打开文件，使用只读和始终打开的标志
    char Flash_data[200]; // 定义一个字符数组Flash_data，长度为200，用于存储从文件读取的数据
    char temp[500]; // 定义一个字符数组temp，长度为500，用于临时存储数据
    u8 index[Flash_Data_Num]; // 定义一个无符号8位整数数组index，长度为Flash_Data_Num
    f_gets(temp,500,file,1);// 从文件中读取一行文本到temp数组，最多读取500个字符
    FATFSStateNode.UploadRes =  f_eof (file); // 检查文件是否结束，结果存储在UploadRes中
    if (FATFSStateNode.UploadRes == 0) // 如果文件未结束
    {
        f_gets(Flash_data,200,file,1); // 从文件中读取一行文本到Flash_data数组，最多读取200个字符
        Get_Comma(Flash_data,index); // 调用Get_Comma函数，使用Flash_data和index作为参数
        for (int i=0;i<Flash_Data_Num;i++) // 从0开始循环，直到Flash_Data_Num
        {
          if (FlashDatep[i].floatflag == 1) // 如果FlashDatep数组中第i个元素的floatflag成员为1
              *(float *)FlashDatep[i].data=(float)string_to_double(Flash_data,index,i+1); // 将Flash_data转换为浮点数，并赋值给FlashDatep数组中第i个元素的data成员
          else if (RowNode[i].floatflag==2) // 如果RowNode数组中第i个元素的floatflag成员为2
              *(double *)FlashDatep[i].data=string_to_double(Flash_data,index,i+1); // 将Flash_data转换为双精度浮点数，并赋值给FlashDatep数组中第i个元素的data成员
          else // 否则
              *(int *)FlashDatep[i].data=(int)string_to_double(Flash_data,index,i+1); // 将Flash_data转换为整数，并赋值给FlashDatep数组中第i个元素的data成员
        }
    }
    f_close(file); // 关闭文件
}
