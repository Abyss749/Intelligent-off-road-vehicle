 #include "motionplanning.h"

/*
*定义结构体
*/
CarStatusInf CarStatusNode;
TrackInf TrackInfNode;
EstmateInf EstmateNode;
Manual_Flag Manual_Flag_Inf;
WARD Ward;
/*
*根据误差实现对舵机的控制
*根据浮点数误差（自动取绝对值）计算速度，0 误差返回 0，50 误差返回最大速度变化量，指数递增特性。
*/
int calculate_speed(int deltaspeed) {
    // 处理错误输入
    //PwmInfNode.MotoDuty=
    float error;
    error=Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw);

    if (deltaspeed <= 0) return 0;

        // 计算误差绝对值
        float abs_error = fabs(error);

        // 误差为0时返回0
        if (abs_error < 1e-6) return 0;

        // 限制最大误差为45
        if (abs_error > 45.0f) abs_error = 45.0f;

        // 优化的指数模型参数
        const float scale = deltaspeed / 7.389f;  // e^2 ≈ 7.389
        const float k = 0.1f;                     // 指数增长率

        // 指数递增计算
        int speed = (int)(scale * (exp(k * abs_error) - 1));
        if (speed > deltaspeed) speed = deltaspeed;
        //PwmInfNode.MotoDuty-=speed;
        // 确保不超过最大速度
        return 0;;
}
/*
 * 归一化角度(只计算结果）
 */
float Unify_Yaw(float yaw)
{
    if(yaw<0) yaw+=360;
    else if(yaw>360) yaw-=360;
    return yaw;
}
/*
 * 归一化角度(改变本身值）
 */
void Unify_YawPoint(float *yawp)
{
    if(*yawp<0) *yawp+=360;
    else if(*yawp>360) *yawp-=360;
}
void Reverse_RadiusClosed_pattern(void)
{
    if(RadiusClosed_pattern==Clockwise)
    {
        RadiusClosed_pattern=Counterclockwise;
    }else
    {
        RadiusClosed_pattern=Clockwise;
    }
}
void Get_tangential_angle(void)
{
    if(CarStatusNode.Cal_DotYawFlag)
    {
        CarStatusNode.Dots_Radius=sqrt(CarStatusNode.Dots_x*CarStatusNode.Dots_x+CarStatusNode.Dots_y*CarStatusNode.Dots_y);
        CarStatusNode.Centripetal_yaw=atan2(CarStatusNode.Dots_y,CarStatusNode.Dots_x);  //由坐标求当前点与期望点的打角
        CarStatusNode.Centripetal_yaw=Rad2Angle(CarStatusNode.Centripetal_yaw);
        Unify_YawPoint(&CarStatusNode.Centripetal_yaw);
        switch(RadiusClosed_pattern)
        {
            case Clockwise:
                CarStatusNode.expwrapyaw = CarStatusNode.Centripetal_yaw-90;
                break;
            case Counterclockwise:
                CarStatusNode.expwrapyaw = CarStatusNode.Centripetal_yaw+90;
                break;
        }
        Unify_YawPoint(&CarStatusNode.expwrapyaw);
    }

}
void Get_Dots_Distance(int mode)
{
    if(!mode)
    {
        /*
         * 1.根据当前的gpsx,y算一次x,y,然后拿编码器累积
         */
        CarStatusNode.Dots_x=-GetDistant(CarStatusNode.gpsX,CarStatusNode.gpsY,CarStatusNode.Dots_GPSx,CarStatusNode.gpsY);
        CarStatusNode.Dots_y=-GetDistant(CarStatusNode.gpsX,CarStatusNode.gpsY,CarStatusNode.gpsX,CarStatusNode.Dots_GPSy);
    }else if(mode==1)
    {
        /*
         * 2.根据当前的x,y加上exp与dot的点的距离算距离圆心的x,y，然后拿编码器累积
         */
        CarStatusNode.Dots_x=CarStatusNode.x-GetDistant(CarStatusNode.expx,CarStatusNode.expy,CarStatusNode.Dots_GPSx,CarStatusNode.expy);
        CarStatusNode.Dots_y=CarStatusNode.y-GetDistant(CarStatusNode.expx,CarStatusNode.expy,CarStatusNode.expx,CarStatusNode.Dots_GPSy);
    }
}
/*
 *同步gps的方位角
 */
void Synchronized_Gpsyaw(void)
{

}
/*
 * 换点判断
 */
int ChangeP_Judege(void)
{
    switch(Road_state)
    {
        case STRAIGHT_ROAD:
            if(CarStatusNode.Interrupt_Change_Point)
            {
                CarStatusNode.Interrupt_Change_Point--;
                return 1;
            }else if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 && fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&  fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
            {
                return 1;
            }
            break;
        case PRE_SHARP:
            if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 && fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&  fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
            {
                return 1;
            }
            break;
        case SHARP_TURN:
            if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 && fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&  fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
            {
                return 1;
            }
            break;
        case PRE_S_SHAPE:
            if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 && fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&  fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
            {
                return 1;
            }
            break;
        case S_SHAPE_ROAD:
           if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 &&
              fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&
              fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance
              //||CarStatusNode.exp_distance<((EncoderData.Roll-EncoderData.Last_Point_Roll)*EN_Length)//编码器距离限幅
              )
           {
              if(CarStatusNode.Interrupt_Change_Point)
                    {
                   CarStatusNode.Interrupt_Change_Point--;//车子达到某个状态就变1
                        return 1;
                     }
                    }
           break;
//        case S_SHAPE_ROAD: // 当前道路类型为 S 形道路
//            // 判断车辆是否在强制变道点范围内
//            // 条件1：车辆的 x 和 y 坐标绝对值之和大于 0.001
//            // 条件2：车辆的 x 坐标绝对值小于等于强制变道点距离
//            // 条件3：车辆的 y 坐标绝对值小于等于强制变道点距离
//            if (fabs(CarStatusNode.x) + fabs(CarStatusNode.y) > 0.001 && //和目标点的误差
//                fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance && //强制换点距离
//                fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
//            {
//                // 如果车辆处于强制变道点范围内，并且中断标志位被设置
//                if (CarStatusNode.Interrupt_Change_Point)
//                {
//                    // 减少中断标志位的值（可能是用于计数或状态切换）
//                    CarStatusNode.Interrupt_Change_Point--;
//                    return 1;
//                }
//            }
//            break; // 结束当前 case 分支
        case PRE_WRAPPING:
            if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 && fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&  fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
            {
                if(CarStatusNode.Interrupt_Change_Point)
                {
                    CarStatusNode.Interrupt_Change_Point--;
                    return 1;
                }
            }
            break;
        case WRAPPING_BARREL:
            if(CarStatusNode.Interrupt_Change_Point)
            {
                CarStatusNode.Interrupt_Change_Point--;
                return 1;
            }
            break;
        default:
            if(fabs(CarStatusNode.x)+fabs(CarStatusNode.y) > 0.001 && fabs(CarStatusNode.x) <= CarStatusNode.forced_changed_point_distance &&  fabs(CarStatusNode.y) <= CarStatusNode.forced_changed_point_distance)
            {
                return 1;
            }
            break;
    }
    return 0;
}
/*
 * 计算yaw_Variable往左或者往右多少度能与yaw_based对齐 偏差值0° 360°，左右不同
 * Yaw_Ward表示向左还是向右
 */
float Get_ErrorYaw(float yaw_based,float yaw_Variable,WARD Yaw_Ward)
{
    float result;
    if(yaw_Variable>=yaw_based) result=yaw_Variable-yaw_based;
    else result=yaw_Variable+360-yaw_based;
    if(Yaw_Ward==Leftward)
    {
        return result;
    }else if(Yaw_Ward==Rightward)
    {
        return (360-result);
    }
    return 0;
}
/*
 * 计算yaw_Variable往左或者往右多少度能与yaw_based对齐 把原函数转为偏差值-180° 180°
 * return:向右为正 向左为负
 */
float Get_MinErrorYaw(float yaw_based,float yaw_Variable)
{
    float left_error =Get_ErrorYaw(yaw_based,yaw_Variable,Leftward);
    if(left_error<=180) return -left_error;
    else return 360-left_error;
}
void UpdatePosition (void)//更新位置
{
//    if(Manual_Flag_Inf.ComPassImu_ArrayFilledFlag)
//        CarStatusNode.compassYaw=ComPass_ImuArray[Round_FloatToInt(HMC.cmps_Angle)];
//    else CarStatusNode.compassYaw=0;
    CarStatusNode.compassYaw=HMC.cmps_Angle+HMC.correction_value;
	//角度信息更新 以及 补偿
    static float imu_offset=0;
    if(CarStatusNode.TURN_over==1){imu_offset = (CarStatusNode.imu_offset);}
    CarStatusNode.yaw = CarStatusNode.imuYaw;
    CarStatusNode.yaw =  Unify_Yaw(CarStatusNode.imuYaw - imu_offset);
    //CarStatusNode.yaw =  Unify_Yaw(CarStatusNode.to_south+CarStatusNode.yaw);
    // if(RecordNode.direction==South)CarStatusNode.to_south=1;
    //if(CarStatusNode.to_south)CarStatusNode.yaw  =  Unify_Yaw(180+CarStatusNode.imuYaw-imu_offset);
    //else Unify_Yaw(CarStatusNode.imuYaw-imu_offset);
    //CarStatusNode.yaw =  Unify_Yaw(CarStatusNode.imuYaw - imu_offset);
    //	/*估计点更新*/
    EstmateNode.Ins_Deltax += cos(Angle2Rad(CarStatusNode.yaw))*EncoderData.Encoder/PULSE * EN_Length;
    EstmateNode.Ins_Deltay += sin(Angle2Rad(CarStatusNode.yaw))*EncoderData.Encoder/PULSE * EN_Length;

    EstmateNode.Ins_Gpsx = get_angle(EstmateNode.Ins_Deltax,EARTH_RADIUS)+EstmateNode.Last_Ins_Gpsx;
    EstmateNode.Ins_Gpsy = get_angle(EstmateNode.Ins_Deltay,EARTH_RADIUS)+EstmateNode.Last_Ins_Gpsy;
	/*获取距离目标点的间距*/
//    CarStatusNode.x -= cos(Angle2Rad(CarStatusNode.yaw))*EncoderData.Encoder/PULSE * EN_Length;
//    CarStatusNode.y -= sin(Angle2Rad(CarStatusNode.yaw))*EncoderData.Encoder/PULSE * EN_Length;
    //////////////////////////////////////////////////////////////////////////
    static int lock=0;
    if(lock==1||Manual_Flag_Inf.Depart_flag==1){
              lock=1;
              float temp=GetDistant(CarStatusNode.expx,0,CarStatusNode.gpsX,0);
              //if(temp<CarStatusNode.x)
                  CarStatusNode.x  = temp;
              temp=GetDistant(0,CarStatusNode.expy,0,CarStatusNode.gpsY);
              //if(temp<CarStatusNode.y)
                  CarStatusNode.y  = temp;}
    //////////////////////////////////////////////
    CarStatusNode.Dots_x -= cos(Angle2Rad(CarStatusNode.yaw))*EncoderData.Encoder/PULSE * EN_Length;
    CarStatusNode.Dots_y -= sin(Angle2Rad(CarStatusNode.yaw))*EncoderData.Encoder/PULSE * EN_Length;

}
void get_expect_angle(void){
                   if(!Manual_Flag_Inf.Fixed_expyaw_mode){
                    if(Manual_Flag_Inf.subject_mode==1)//冲刺！
                        {//Unify_Yaw(CarStatusNode.start_yaw-180)//科目一的航向只以掉头为准
                        sub1_get_expect_angle();//也就是说科目一是以航向作为状态
                     }else
                         ApprochAimPoint();}//获取期望角度
                    else//CarStatusNode.fixed_yaw
                        CarStatusNode.expyaw=CarStatusNode.fixed_yaw;
}
void sub1_get_expect_angle(void){//科目一的期望角更多为强制性
    endpoint_judge();
    //CarStatusNode.TURN_over=1;
//    if(CarStatusNode.TURN_over==0){
//        CarStatusNode.expyaw=Unify_Yaw(CarStatusNode.start_yaw);
//    }
    if(TrackInfNode.endflag&&Road_state==PRE_END){
        //Unify_Yaw(CarStatusNode.start_yaw-180)//科目一的航向只以掉头为准
         CarStatusNode.expyaw=Unify_Yaw(CarStatusNode.start_yaw-180+CarStatusNode.imu_offset);
         Unify_YawPoint(&CarStatusNode.expyaw);
         if(PwmInfNode.MotoDuty<Basic[STRAIGHT_ROAD].expect_speed){PwmInfNode.MotoDuty+=6;}//回程梯度
         else{PwmInfNode.MotoDuty=Basic[STRAIGHT_ROAD].expect_speed;}
    }
    else if(Road_state==SHARP_TURN){
       // CarStatusNode.TURN_over=1;
        if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[SHARP_TURN].expect_speed;
        if(abs(Get_MinErrorYaw(CarStatusNode.yaw,Unify_Yaw(CarStatusNode.start_yaw-180)))>15){//用于防止右转
            if(abs(Get_MinErrorYaw(Unify_Yaw(CarStatusNode.expyaw-9),Unify_Yaw(CarStatusNode.start_yaw-180)))>13)
             {CarStatusNode.expyaw = Unify_Yaw(CarStatusNode.expyaw-9);}else
             {CarStatusNode.expyaw = Unify_Yaw(CarStatusNode.start_yaw-180+CarStatusNode.imu_offset);}
             Unify_YawPoint(&CarStatusNode.expyaw);
            // CarStatusNode.TURN_over=1;
             CarStatusNode.TURN_over=1;
        }
        else{
        //强制状态转换
        CarStatusNode.TURN_over=1;
        //TrackInfNode.endflag=1;
        TrackInfNode.endflag=1;
        Road_state=PRE_END;
        PwmInfNode.MotoDuty = 1000;
        CarStatusNode.expyaw = Unify_Yaw(CarStatusNode.start_yaw-180+CarStatusNode.imu_offset);
//        struct PID **subpid_vector =
//                fuzzy_pid_vector_init(fuzzy_pid_params, 4.0f, 4, 1, 0, mf_params, rule_base, 1);
//        //上面参数自己搞
//        pid_vector = subpid_vector;
//        pid_vector[0]->kp=0.12;
        //Manual_Flag_Inf.Servo_Control_Mode=0;
        }
    }
    else ApprochAimPoint();
}
void TEST(void){
    static u16 clock=0;static u8 return_flag=0;static u8 depature=0;
    //CarStatusNode.forced_changed_point_distance=1000;

    if(RecordNode.direction==South)CarStatusNode.expyaw=180;
    else if(RecordNode.direction==North)CarStatusNode.expyaw=0;
    else return;

    if(Manual_Flag_Inf.Depart_flag)//发车标志位
    {
        if(depature==0){
        system_delay_ms(1000);
        PwmInfNode.MotoDir=1;
        depature=1;}
        else if(clock<80&&return_flag==0){
        PwmInfNode.MotoDuty=900;
        clock++;
        }
        else if(clock==80){
           return_flag=1;
           PwmInfNode.MotoDuty=0;
           system_delay_ms(1000);
           PwmInfNode.MotoDir=0;
           clock--;
        }
        else{
            if(clock==0){PwmInfNode.MotoDuty=0;PwmInfNode.MotoDir=1;Manual_Flag_Inf.Depart_flag=0;clock=0;return_flag=0;depature=0;return;}
            PwmInfNode.MotoDuty=950;
            clock--;
        }
    }

    gpio_set(MotorDirPin,PwmInfNode.MotoDir);  //调节方向
    MotoPWMSet(PwmInfNode.MotoDuty);  //设置占空比
}
void ApprochAimPoint (void)//计算expyaw和nextexpyaw
{
	volatile double xdistant,ydistant;
	if (fabs(CarStatusNode.x)+fabs(CarStatusNode.y)>0.001 && CarStatusNode.x!=0)
	{
	    CarStatusNode.expyaw = atan2(CarStatusNode.y,CarStatusNode.x);  //由坐标求当前点与期望点的打角
	    CarStatusNode.expyaw = Rad2Angle(CarStatusNode.expyaw);
	    Unify_YawPoint(&CarStatusNode.expyaw);
        if (CarStatusNode.usethisX*CarStatusNode.usethisY != 0)
        {
            xdistant = GetDistant(CarStatusNode.nextexpx,CarStatusNode.expy,CarStatusNode.expx,CarStatusNode.expy);
            ydistant = GetDistant(CarStatusNode.expx,CarStatusNode.nextexpy,CarStatusNode.expx,CarStatusNode.expy);
            if(fabs(xdistant)+fabs(ydistant)>=0.001)
            {
                CarStatusNode.nextexpyaw = atan2(ydistant+CarStatusNode.y,xdistant+CarStatusNode.x);
                CarStatusNode.nextexpyaw = Rad2Angle(CarStatusNode.nextexpyaw);
                Unify_YawPoint(&CarStatusNode.nextexpyaw);

                CarStatusNode.exp_nextexpyaw_error=_abs(Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.nextexpyaw));
                CarStatusNode.expyaw_error=Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw);
                CarStatusNode.nextexpyaw_error=Get_MinErrorYaw(CarStatusNode.nextexpyaw,CarStatusNode.yaw);
//                if(CarStatusNode.exp_nextexpyaw_error>50&& xdistant<30 && ydistant<30)
//                    CarStatusNode.Interrupt_Change_Point=1;
            }
        }
        else
            CarStatusNode.expyaw = CarStatusNode.yaw;
	}
	 Unify_YawPoint(&CarStatusNode.expyaw);
	 Unify_YawPoint(&CarStatusNode.nextexpyaw);
	}

	/*判断是否换点*/
	void CheckAimPoint(void)
	{
	    static int i = 0;
	static u8 times = 0;
	static int trackinit_count=0;
	double currentx,currenty,nextx,nexty;//每次进入都进行初始化
	volatile float tempx,tempy;//每次进入都进行初始化

	if(Manual_Flag_Inf.Navigation_init_flag)
	{
	    i=0;
	    times=0;
	    trackinit_count=0;
	    Manual_Flag_Inf.Navigation_init_flag=0;
	}
	if (i == 0 &&!trackinit_count)//初始化
	{
		i=1;
		CarStatusNode.expx = TrackInfNode.expect[times][i][1];
		CarStatusNode.expy = TrackInfNode.expect[times][i][2];

		CarStatusNode.nextexpx = TrackInfNode.expect[times][i+1][1];
		CarStatusNode.nextexpy = TrackInfNode.expect[times][i+1][2];

		CarStatusNode.Read_count=TrackInfNode.expect_count[times][i];

		trackinit_count++;
	}
	//接近下一个点后换点

	if (ChangeP_Judege())
	{   //编码器更新
	    EncoderData.Last_Point_Roll=EncoderData.Roll;//Last_Point_Roll记录的是上一个
		i++;
		if (i==20)
		{
			i = 0;
			times = !times;
		}
		currentx  = TrackInfNode.expect[times][i-1][1];  //当前gpsx
		currenty  = TrackInfNode.expect[times][i-1][2];  //当前gpsy


		nextx = TrackInfNode.expect[times][i][1]; //下一个期望gpsx
		nexty = TrackInfNode.expect[times][i][2]; //下一个期望gpsy

		CarStatusNode.Read_count=TrackInfNode.expect_count[times][i];//当前在读的那个点

		if(CarStatusNode.Read_count>=CarStatusNode.Last_Read_count)
		{
		    CarStatusNode.Last_Read_count=CarStatusNode.Read_count;
		    //计算当前目标后下个目标
            if ((int)((i+1)/20))//当i等于19，则下一个期望为下一行的第一个
            {
                CarStatusNode.nextexpx = TrackInfNode.expect[!times][(i+1)%20][1];
                CarStatusNode.nextexpy = TrackInfNode.expect[!times][(i+1)%20][2];
            }
            else
            {
                CarStatusNode.nextexpx = TrackInfNode.expect[times][i+1][1];
                CarStatusNode.nextexpy = TrackInfNode.expect[times][i+1][2];
            }
            //这里需要说明,不管是正常检测到达目标位置,还是发生强制换点,到达该处时,目标和下一目标不会因为不同情况不同
            CarStatusNode.expx = nextx;
            CarStatusNode.expy = nexty;

            tempx = GetDistant(nextx,currenty,currentx,currenty);
            tempy = GetDistant(currentx,nexty,currentx,currenty);
            // CarStatusNode.exp_distance = abs(GetDistant(nextx,nexty,currentx,currenty));//新增期望距离，仅绕锥桶实验

            if (fabs(tempx)<CarStatusNode.forced_changed_point_distance)
                CarStatusNode.x += tempx;  //换点后防止GPS更新滞后，直接更新坐标位置
            if (fabs(tempy)<CarStatusNode.forced_changed_point_distance)
                CarStatusNode.y += tempy;
		}

    if (i==12)  //开始下一组赛道数组更新
		{
			FATFSStateNode.Reading = 1;
			FATFSStateNode.ReadingFlag = 1;
			CarStatusNode.refreshflag = !CarStatusNode.refreshflag;
		}
	}
}
int Sharp_Judge(void)//判断是否到急转弯
{
    switch(Manual_Flag_Inf.subject_mode){
          case 1://科目一
              CarStatusNode.usethisX=CarStatusNode.gpsX;
              CarStatusNode.usethisY=CarStatusNode.gpsY;//除去惯导
              break;
          default ://
               break;
              }
    switch(RecordNode.direction)
    {
        case East://东
            if(CarStatusNode.usethisY>=RecordNode.Sharp_degree)
                return 1;
            break;
        case South://南
            if(CarStatusNode.usethisX<=RecordNode.Sharp_degree)
                return 1;
            break;
        case West://西
            if(CarStatusNode.usethisY<=RecordNode.Sharp_degree)
                return 1;
            break;
        case North://北
            if(CarStatusNode.usethisX>=RecordNode.Sharp_degree)
                return 1;
            break;
        default:
            break;
    }
    return 0;
}
//static lock=0;
//if(lock==1||Manual_Flag_Inf.Depart_flag==1){
//          lock=1;
//          float temp=GetDistant(CarStatusNode.expx,0,CarStatusNode.gpsX,0);
//          if(temp<CarStatusNode.x)CarStatusNode.x  = temp;
//          temp=GetDistant(0,CarStatusNode.expy,0,CarStatusNode.gpsY);
//          if(temp<CarStatusNode.y)CarStatusNode.y  = temp;}
int endpoint_judge(void)//判断是否到达终点
{   u8 roll_max;static int clock=0;
    int distance = 2;

    distance = CarStatusNode.brake_distance;
    if(Road_state==PRE_END&&(100000*fabs(CarStatusNode.usethisX-RecordNode.Start_degree)<=distance)){
        Manual_Flag_Inf.remotecontrol = 3;
        return 1;}
    if(Road_state==SHARP_TURN)clock=1;
    roll_max=3;//表示一次至少得开多少米，我们是2。5米一个roll
    if (TrackInfNode.endflag&&(EncoderData.Roll>roll_max||clock==1))
    {   CarStatusNode.usethisX=CarStatusNode.gpsX;
        CarStatusNode.usethisY=CarStatusNode.gpsY;//除去惯导

        float xdistant,ydistant;
        xdistant = GetDistant(TrackInfNode.endx,CarStatusNode.usethisY,CarStatusNode.usethisX,CarStatusNode.usethisY);
        ydistant = GetDistant(TrackInfNode.endx,TrackInfNode.endy,TrackInfNode.endx,CarStatusNode.usethisY);//这里也是大改
        //if(_abs(xdistant)<= distance && _abs(ydistant)<= distance)
        if(_abs(xdistant)<= distance||100000*fabs(CarStatusNode.usethisX-TrackInfNode.endx)<=distance )
        {
            Manual_Flag_Inf.remotecontrol = 3;
            return 1;
        }
        switch(RecordNode.direction)
        {
            case East://东
                if(CarStatusNode.usethisY<=RecordNode.Start_degree)
                {
                    Manual_Flag_Inf.remotecontrol = 3;
                    return 1;
                }
                break;
            case South://南
                if(CarStatusNode.usethisX>=RecordNode.Start_degree)
                {
                    Manual_Flag_Inf.remotecontrol = 3;
                    return 1;
                }
                break;
            case West://西
                if(CarStatusNode.usethisY>=RecordNode.Start_degree)
                {
                    Manual_Flag_Inf.remotecontrol = 3;
                    return 1;
                }
                break;
            case North://北
                if(CarStatusNode.usethisX<=RecordNode.Start_degree)
                {
                    Manual_Flag_Inf.remotecontrol = 3;
                    return 1;

                }
                break;
            default:
                break;
        }
    }
    return 0;
}
extern float gyro_Z_before;
extern float gyro_Z_after;
void Selective_Function(void)//选择性（ui功能选择） 功能函数
{   //if(RecordNode.direction==South)CarStatusNode.s_sharp_last_offset=-CarStatusNode.s_sharp_last_offset;
    if(Manual_Flag_Inf.position_init_flag) position_init();//位置初始化
    if(Manual_Flag_Inf.IMU_To_Forth_Flag)//对北
    {
        q0 = 1.0f, q1 = 0.0f, q2 = 0.0f, q3 = 0.0f;//四元数初始化
        HMC.correction_value=-HMC.cmps_Angle;
        Manual_Flag_Inf.IMU_To_Forth_Flag=0;
        if(RecordNode.direction==South){CarStatusNode.to_south=180;}
    }
    if(Manual_Flag_Inf.Start_Get_startpoint)
    {
        Delay_enable.Delay_cc60_ch1_Enable=1;//给pit中断加个延时，等待一段时间后启动
        Manual_Flag_Inf.Start_Get_startpoint=0;
    }
    if(Manual_Flag_Inf.uart_enable) VofaSendData(BMI.Raw_gyro_Z,BMI.AfterCor_Raw_gyro_Z,gyro_Z_before,gyro_Z_after,0,UART_3);
    if(Manual_Flag_Inf.uart_enable) VofaSendData(CarStatusNode.imuYaw,GPSInfNode.direction,Get_MinErrorYaw(GPSInfNode.direction,CarStatusNode.imuYaw),CarStatusNode.expyaw_error,Get_MinErrorYaw((float)CarStatusNode.Dots_Radius,CarStatusNode.Dots_SetRadius),UART_3);
//    if(Manual_Flag_Inf.Beep_Level) Beep_Set(1); else Beep_Set(0);
    if(CarStatusNode.Set_Dot_flag)  Get_Dot_ManualPoint();//手动采点
    if(!Manual_Flag_Inf.tft180_disable_flag)        AppDataShowFunction();
    static int Remote_DisEnable=0;
    if(Manual_Flag_Inf.Remote_DisEnable&&!Remote_DisEnable)
    {
        pit_disable(CCU60_CH0);
        Remote_DisEnable=1;
        //输入捕获值清零
        servo_remote_duty=0;
        motor_remote_duty=0;
        drive_remote_mode=0;
        button_remote=0;
    }
    else if(Remote_DisEnable&&!Manual_Flag_Inf.Remote_DisEnable)
    {
        pit_enable(CCU60_CH0);
        Remote_DisEnable=0;
    }
}
#define Crisis_Roll 40
void Crisis_management(void) // 危机管理函数
{
    static int crisis_state = 45; // 静态变量，用于记录危机状态，初始值为0

    // 检查横滚角是否超过危机阈值且当前未处于危机状态
    if (_abs(CarStatusNode.imuRoll) > Crisis_Roll && !crisis_state)
    {
        Delay_enable.Delay_cc61_ch0_Enable = 1; // 启用延迟计时器，准备进入危机处理
        crisis_state++; // 将危机状态标志加1，表示进入危机状态
    }

    // 检查是否需要退出危机状态
    if (!Delay_enable.Delay_cc61_ch0_Enable && crisis_state)
    {
        // 如果横滚角仍然超过危机阈值
        if (_abs(CarStatusNode.imuRoll) > Crisis_Roll)
        {
            Manual_Flag_Inf.remotecontrol = 3; // 设置遥控器模式为3，进行特殊处理
        }
        crisis_state = 0; // 重置危机状态标志，表示退出危机状态
    }
}
