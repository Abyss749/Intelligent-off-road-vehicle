/**
 * @file BMI088.c
 * @author your name (you@domain.com)
 * @brief Bosch BMI088
 * @version 0.1
 * @date 2022-03-23
 *
 * @copyright Copyright (c) 2022
 *
 */
#include "BMI088.h"
//          x
//          |
//      y———.z

BMI088 BMI;

double BMI088_ACCEL_SEN = BMI088_ACCEL_12G_SEN;
double BMI088_GYRO_SEN = BMI088_GYRO_2000_SEN;

#define angle_to_rad 0.017453293f    /* 度转弧度 π/180 */
#define rad_to_angle 57.2957795
/**
 * @brief SPI读写数据及长度
 * @param buff 数据指针
 * @param len 长度
 * @note 读写操作时，最高位表示读/写
 */
void BMI088Gyr_ReadWriteNbyte(uint8_t *buff, int len,int mode)//0 读 1 写
{
    BMI088_Gyr_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, buff, buff, len, 1);
    if(mode==0)
    {
        spi_read_8bit_array(SPI_BMI088,buff,len);
    }else
    {
        spi_write_8bit_array(SPI_BMI088,buff,len);
    }

    BMI088_Gyr_ED;

}

void BMI088Acc_ReadWriteNbyte(uint8_t *buff, int len,int mode)
{
    BMI088_Acc_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, buff, buff, len, 1);
    if(mode==0)
    {
        spi_read_8bit_array(SPI_BMI088,buff,len);
    }else
    {
        spi_write_8bit_array(SPI_BMI088,buff,len);
    }

    BMI088_Acc_ED;
}

/**
 * @brief 读取单个寄存器的值
 * @param reg 寄存器地址
 * @return 当前寄存器地址的值
 * @note 使用SPI读取寄存器时要注意:最高位为读写位，详见datasheet page50.
 */
uint8 BMI088Gyr_ReadRegister(uint8_t reg)
{
    uint8 dat[1];
    dat[0] = reg | 0x80;
    BMI088_Gyr_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, dat, dat, 2, 1);
    spi_read_8bit_registers(SPI_BMI088,reg | 0x80,dat,1);

    BMI088_Gyr_ED;
    return dat[0];
}

uint8 BMI088Acc_ReadRegister(uint8_t reg)
{
    uint8 dat[2];
    dat[0] = reg | 0x80;
    dat[1] = 0;

    BMI088_Acc_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, dat, dat, 3, 1);
    spi_read_8bit_registers(SPI_BMI088,reg | 0x80,dat,2);

    BMI088_Acc_ED;

    return dat[1];
}

/**
 * @brief 读取多个寄存器的值
 * @param reg  起始寄存器地址
 * @param buf  数据指针
 * @param len  长度
 */
void BMI088Gyr_ReadRegisters(uint8_t reg,uint8_t *buf, int len)
{
    BMI088_Gyr_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, buf, buf, len, 1);
    spi_read_8bit_registers(SPI_BMI088,reg,buf,len);

    BMI088_Gyr_ED;
}

void BMI088Acc_ReadRegisters(uint8_t reg,uint8_t *buf, int len)
{
    BMI088_Acc_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, buf, buf, len, 1);
    spi_read_8bit_registers(SPI_BMI088,reg,buf,len);

    BMI088_Acc_ED;
}

/**
 * @brief 向单个寄存器写数据
 * @param reg   寄存器地址
 * @param value 数据
 */
uint8 BMI088Gyr_WriteRegister(uint8_t reg, uint8_t value)
{

    BMI088_Gyr_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, dat, dat, 2, 1);
    spi_write_8bit_register(SPI_BMI088,reg,value);

    BMI088_Gyr_ED;

    return 0;
}

uint8 BMI088Acc_WriteRegister(uint8_t reg, uint8_t value)
{

    BMI088_Acc_BG;

    //spi_mosi(SPI_BMI088, SPI_CS_NOT_USE, dat, dat, 2, 1);
    spi_write_8bit_register(SPI_BMI088,reg,value);

    BMI088_Acc_ED;

    return 0;
}

/**
 * @brief 初始化BMI088陀螺仪
 */
void BMI088_Init()
{
    //uint8 val = 0;
    gpio_init(SPI_BMI088_Gyr_CS, GPO, GPIO_HIGH,GPO_PUSH_PULL);
    gpio_init(SPI_BMI088_Acc_CS, GPO, GPIO_HIGH,GPO_PUSH_PULL);
    //spi_init(SPI_BMI088,SPI_BMI088_SPEED, SPI_BMI088_SCK, SPI_BMI088_MOSI, SPI_BMI088_MISO, SPI_CS_NOT_USE, 3,);
    spi_init(SPI_BMI088,SPI_BMI088_MODE,SPI_BMI088_SPEED, SPI_BMI088_SCK, SPI_BMI088_MOSI, SPI_BMI088_MISO, SPI_CS_NOT_USE);

    BMI088_Acc_BG;
    BMI088_Acc_ED;

    //----------加速度初始化
    //检查连接
    while (BMI088Acc_ReadRegister(BMI088_ACC_CHIP_ID) != BMI088_ACC_CHIP_ID_VALUE)
        system_delay_ms(1);

    //软重启
    BMI088Acc_WriteRegister(BMI088_ACC_SOFTRESET, BMI088_ACC_SOFTRESET_VALUE);
    system_delay_ms(BMI088_LONG_DELAY_TIME);

    //检查连接
    while (BMI088Acc_ReadRegister(BMI088_ACC_CHIP_ID) != BMI088_ACC_CHIP_ID_VALUE)
        system_delay_ms(1);

    BMI088Acc_WriteRegister(BMI088_ACC_PWR_CTRL, BMI088_ACC_ENABLE_ACC_ON);
    system_delay_ms(1);

    BMI088Acc_WriteRegister(BMI088_ACC_PWR_CONF, BMI088_ACC_PWR_ACTIVE_MODE);
    system_delay_ms(1);

    BMI088Acc_WriteRegister(BMI088_ACC_CONF, BMI088_ACC_NORMAL | BMI088_ACC_800_HZ | BMI088_ACC_CONF_MUST_Set);
    system_delay_ms(1);

    //设置加速度量程
    BMI088Acc_WriteRegister(BMI088_ACC_RANGE, BMI088_ACC_RANGE_12G);
    system_delay_ms(1);

    BMI088Acc_WriteRegister(BMI088_INT1_IO_CTRL, BMI088_ACC_INT1_IO_ENABLE | BMI088_ACC_INT1_GPIO_PP | BMI088_ACC_INT1_GPIO_LOW);
    system_delay_ms(1);

    BMI088Acc_WriteRegister(BMI088_INT_MAP_DATA, BMI088_ACC_INT1_DRDY_INTERRUPT);
    system_delay_ms(1);

    BMI088_Gyr_BG;
    BMI088_Gyr_ED;

    //--------陀螺仪初始化
    //检查连接
    while (BMI088Gyr_ReadRegister(BMI088_GYRO_CHIP_ID) != BMI088_GYRO_CHIP_ID_VALUE)
        system_delay_ms(1);

    //软重启
    BMI088Gyr_WriteRegister(BMI088_GYRO_SOFTRESET, BMI088_GYRO_SOFTRESET_VALUE);
    system_delay_ms(BMI088_LONG_DELAY_TIME);

    //检查连接
    while (BMI088Gyr_ReadRegister(BMI088_GYRO_CHIP_ID) != BMI088_GYRO_CHIP_ID_VALUE)
        system_delay_ms(1);

    //设置陀螺仪量程
    BMI088Gyr_WriteRegister(BMI088_GYRO_RANGE, BMI088_GYRO_2000);
    system_delay_ms(1);

    BMI088Gyr_WriteRegister(BMI088_GYRO_BANDWIDTH, BMI088_GYRO_1000_116_HZ | BMI088_GYRO_BANDWIDTH_MUST_Set);
    system_delay_ms(1);

    BMI088Gyr_WriteRegister(BMI088_GYRO_LPM1, BMI088_GYRO_NORMAL_MODE);
    system_delay_ms(1);

    BMI088Gyr_WriteRegister(BMI088_GYRO_CTRL, BMI088_DRDY_ON);
    system_delay_ms(1);

    BMI088Gyr_WriteRegister(BMI088_GYRO_INT3_INT4_IO_CONF, BMI088_GYRO_INT3_GPIO_PP | BMI088_GYRO_INT3_GPIO_LOW);
    system_delay_ms(1);

    BMI088Gyr_WriteRegister(BMI088_GYRO_INT3_INT4_IO_MAP, BMI088_GYRO_DRDY_IO_INT3);
    system_delay_ms(1);

}
/*
 * 陀螺仪获取零偏
 */
void IMU_Get_ZeroDrift(void)
{
    static int count=0;
    static int16 sum_x=0,sum_y=0,sum_z=0;
    static int delay_count=0,StartGet_flag=0;

    if(delay_count<500)
    {
        delay_count++;
    }
    if(delay_count==500)
    {
        delay_count=0;
        StartGet_flag=1;
    }
    if(count<500&&StartGet_flag)
    {
        sum_x+=BMI.Raw_gyro_X;
        sum_y+=BMI.Raw_gyro_Y;
        sum_z+=BMI.Raw_gyro_Z;
        count++;
    }
    if(count==500)
    {
        BMI.gyro_X_cor=-sum_x/500;
        BMI.gyro_Y_cor=-sum_y/500;
        BMI.gyro_Z_cor=-sum_z/500;
        count=0;
        sum_x=0;
        sum_y=0;
        sum_z=0;
        Manual_Flag_Inf.Gyro_Getzerodrift_Flag=0;
        Manual_Flag_Inf.Acc_GetCalibration_Flag=1;//进行下一个初始化
        StartGet_flag=0;
        if(!Manual_Flag_Inf.Attitude_Solution_Mode)
        {
            HMC.correction_value=-HMC.cmps_Angle;
            q0 = 1.0f, q1 = 0.0f, q2 = 0.0f, q3 = 0.0f;
        }
    }
}
/*
 * 加速度计校准
 */
void Acc_Calibration(void)
{
    if(BMI.acc_X_beforecor>max_x)
    {
        BMI.acc_Extreme_values[0][0]=BMI.acc_X_beforecor;
        BMI.acc_Extreme_values[0][1]=BMI.acc_Y_beforecor;
        BMI.acc_Extreme_values[0][2]=BMI.acc_Z_beforecor;
    }else if(BMI.acc_X_beforecor<min_x)
    {
        BMI.acc_Extreme_values[1][0]=BMI.acc_X_beforecor;
        BMI.acc_Extreme_values[1][1]=BMI.acc_Y_beforecor;
        BMI.acc_Extreme_values[1][2]=BMI.acc_Z_beforecor;
    }

    if(BMI.acc_Y_beforecor>max_y)
    {
        BMI.acc_Extreme_values[2][0]=BMI.acc_X_beforecor;
        BMI.acc_Extreme_values[2][1]=BMI.acc_Y_beforecor;
        BMI.acc_Extreme_values[2][2]=BMI.acc_Z_beforecor;
    }else if(BMI.acc_Y_beforecor<min_y)
    {
        BMI.acc_Extreme_values[3][0]=BMI.acc_X_beforecor;
        BMI.acc_Extreme_values[3][1]=BMI.acc_Y_beforecor;
        BMI.acc_Extreme_values[3][2]=BMI.acc_Z_beforecor;
    }

    if(BMI.acc_Z_beforecor>max_z)
    {
        BMI.acc_Extreme_values[4][0]=BMI.acc_X_beforecor;
        BMI.acc_Extreme_values[4][1]=BMI.acc_Y_beforecor;
        BMI.acc_Extreme_values[4][2]=BMI.acc_Z_beforecor;
    }else if(BMI.acc_Z_beforecor<min_z)
    {
        BMI.acc_Extreme_values[5][0]=BMI.acc_X_beforecor;
        BMI.acc_Extreme_values[5][1]=BMI.acc_Y_beforecor;
        BMI.acc_Extreme_values[5][2]=BMI.acc_Z_beforecor;
    }
    Manual_Flag_Inf.Acc_GetCalibration_Flag=0;
}

/*
 * 平滑滤波
 */
#define BMI088_FILTER_NUM   15//平滑滤波数组长度 10
void IMU_Filter(void)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    float FILT_TMP= 0;
    static float FILT_BUF[BMI088_FILTER_NUM] = {0};
    for(i=BMI088_FILTER_NUM - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = BMI.gyro_Z;//新数据放最左端
    for(i=0; i<BMI088_FILTER_NUM; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    BMI.gyro_Z= (float)(FILT_TMP)/(float)BMI088_FILTER_NUM;   /* 滑动滤波 */
}
/**
 * @brief 读取陀螺仪数据
 */
void BMI088_ReadData()
{
    struct
    {
        uint8 reg;
        uint8 dat[10];
    } buf;

    buf.reg = BMI088_ACCEL_XOUT_L | 0x80;

    BMI088Acc_ReadRegisters(buf.reg,buf.dat,8);

    BMI.Raw_acc_X = ((int16_t)buf.dat[2] << 8) | buf.dat[1];
    BMI.Raw_acc_Y = ((int16_t)buf.dat[4] << 8) | buf.dat[3];
    BMI.Raw_acc_Z = ((int16_t)buf.dat[6] << 8) | buf.dat[5];

    BMI.acc_X_beforecor = BMI.Raw_acc_X * BMI088_ACCEL_SEN;
    BMI.acc_Y_beforecor = BMI.Raw_acc_Y * BMI088_ACCEL_SEN;
    BMI.acc_Z_beforecor = BMI.Raw_acc_Z * BMI088_ACCEL_SEN;
    if(Manual_Flag_Inf.Acc_GetCalibration_Flag) Acc_Calibration();
    if(!CarStatusNode.Acc_Calibration_Flag)
    {
        BMI.acc_X = BMI.Raw_acc_X * BMI088_ACCEL_SEN;
        BMI.acc_Y = BMI.Raw_acc_Y * BMI088_ACCEL_SEN;
        BMI.acc_Z = BMI.Raw_acc_Z * BMI088_ACCEL_SEN;
    }else
    {
        BMI.acc_X=BMI.Raw_acc_X*BMI.kx+BMI.bx;
        BMI.acc_Y=BMI.Raw_acc_Y*BMI.ky+BMI.by;
        BMI.acc_Z=BMI.Raw_acc_Z*BMI.kz+BMI.bz;
    }
    buf.reg = BMI088_GYRO_CHIP_ID | 0x80;
    BMI088Gyr_ReadRegisters(buf.reg,buf.dat, 9);

    if (buf.dat[0] == BMI088_GYRO_CHIP_ID_VALUE)
    {
        BMI.Raw_gyro_X = ((int16_t)buf.dat[3] << 8) | buf.dat[2];
        BMI.Raw_gyro_Y = ((int16_t)buf.dat[5] << 8) | buf.dat[4];
        BMI.Raw_gyro_Z = ((int16_t)buf.dat[7] << 8) | buf.dat[6];

        if(Manual_Flag_Inf.Gyro_Getzerodrift_Flag) IMU_Get_ZeroDrift();//获取零偏
        BMI.AfterCor_Raw_gyro_X=BMI.Raw_gyro_X+BMI.gyro_X_cor;
        BMI.AfterCor_Raw_gyro_Y=BMI.Raw_gyro_Y+BMI.gyro_Y_cor;
        BMI.AfterCor_Raw_gyro_Z=BMI.Raw_gyro_Z+BMI.gyro_Z_cor;
        //去个位，使得其在静止放置时角速度输出基本为0
        BMI.AfterCor_Raw_gyro_X=BMI.AfterCor_Raw_gyro_X/10*10;
        BMI.AfterCor_Raw_gyro_Y=BMI.AfterCor_Raw_gyro_Y/10*10;
        BMI.AfterCor_Raw_gyro_Z=BMI.AfterCor_Raw_gyro_Z/10*10;

        BMI.gyro_X = BMI.AfterCor_Raw_gyro_X * BMI088_GYRO_SEN;
        BMI.gyro_Y = BMI.AfterCor_Raw_gyro_Y * BMI088_GYRO_SEN;
        BMI.gyro_Z = BMI.AfterCor_Raw_gyro_Z * BMI088_GYRO_SEN;
    }
}
#define half_yaw   CarStatusNode.imuYaw/2*angle_to_rad
#define half_pitch CarStatusNode.imuPitch/2*angle_to_rad
#define half_roll  CarStatusNode.imuRoll/2*angle_to_rad
/*
 * 四元数初始化
 */
void Quaternion_init(void)
{
    q0=cosf(half_yaw)*cosf(half_pitch)*cosf(half_roll)+sinf(half_yaw)*sinf(half_pitch)*sinf(half_roll);
    q1=cosf(half_yaw)*cosf(half_pitch)*sinf(half_roll)-sinf(half_yaw)*sinf(half_pitch)*cosf(half_roll);
    q2=cosf(half_yaw)*sinf(half_pitch)*cosf(half_roll)+sinf(half_yaw)*cosf(half_pitch)*sinf(half_roll);
    q3=sinf(half_yaw)*cosf(half_pitch)*cosf(half_roll)-cosf(half_yaw)*sinf(half_pitch)*sinf(half_roll);
}
/*
 * 四元数更新
 */
void Quaternion_update(float yaw,float pitch,float roll)
{
    q0=cosf(yaw/2*angle_to_rad)*cosf(pitch/2*angle_to_rad)*cosf(roll/2*angle_to_rad)+sinf(yaw/2*angle_to_rad)*sinf(pitch/2*angle_to_rad)*sinf(roll/2*angle_to_rad);
    q1=cosf(yaw/2*angle_to_rad)*cosf(pitch/2*angle_to_rad)*sinf(roll/2*angle_to_rad)-sinf(yaw/2*angle_to_rad)*sinf(pitch/2*angle_to_rad)*cosf(roll/2*angle_to_rad);
    q2=cosf(yaw/2*angle_to_rad)*sinf(pitch/2*angle_to_rad)*cosf(roll/2*angle_to_rad)+sinf(yaw/2*angle_to_rad)*cosf(pitch/2*angle_to_rad)*sinf(roll/2*angle_to_rad);
    q3=sinf(yaw/2*angle_to_rad)*cosf(pitch/2*angle_to_rad)*cosf(roll/2*angle_to_rad)-cosf(yaw/2*angle_to_rad)*sinf(pitch/2*angle_to_rad)*sinf(roll/2*angle_to_rad);
}
float gyro_Z_before;
float gyro_Z_after;
void attitude_Solution(void) // 姿态解算函数
{
    // 读取BMI088传感器的数据
    BMI088_ReadData();
    // 保存读取到的陀螺仪Z轴原始数据（左转为正，右转为负）
    gyro_Z_before = BMI.gyro_Z;
    // 对陀螺仪Z轴数据进行二阶低通滤波
    BMI.gyro_Z = LP_2Order_Filter(BMI.gyro_Z, LP_2Order_Filter_struct.omega_c, LP_2Order_Filter_struct.epsilon, LP_2Order_Filter_struct.Tsw);
    // 保存滤波后的陀螺仪Z轴数据
    gyro_Z_after = BMI.gyro_Z;
    // 使用Mahony AHRS算法更新IMU（惯性测量单元）的姿态信息
    // 输入参数包括陀螺仪的X、Y、Z轴数据和加速度计的X、Y、Z轴数据
    MahonyAHRSupdateIMU(BMI.gyro_X, BMI.gyro_Y, BMI.gyro_Z, BMI.acc_X, BMI.acc_Y, BMI.acc_Z);
    // 计算俯仰角（Pitch），使用四元数解算公式
    // asin函数计算反正弦值，结果单位为弧度，乘以rad_to_angle转换为角度
    CarStatusNode.imuPitch = asin(2 * (q0 * q2 - q1 * q3)) * rad_to_angle;
    // 计算横滚角（Roll），使用四元数解算公式
    // atan2函数计算反正切值，结果单位为弧度，乘以rad_to_angle转换为角度
    CarStatusNode.imuRoll = atan2(2 * (q0 * q1 + q2 * q3), (1 - 2 * (q1 * q1 + q2 * q2))) * rad_to_angle;
    // 计算偏航角（Yaw），使用四元数解算公式
    float yaw = atan2(2 * (q0 * q3 + q1 * q2), (1 - 2 * (q2 * q2 + q3 * q3))) * rad_to_angle;
    // 对偏航角进行归一化处理，确保其值在0到360度之间
    Unify_YawPoint(&yaw);
    // 将偏航角转换为从0到360度的范围
    CarStatusNode.imuYaw = 360 - yaw;
    // 调用函数计算旋转航向角
    Cal_YawRotation();
}
/*
 * 解释
 * 通俗解释旋转航向角函数的功能
想象你正在驾驶一辆小车，车头的方向会随着你的操作而不断变化。这个函数的作用就是帮助我们计算小车车头方向（航向角）的变化情况，即小车车头总共旋转了多少角度。具体来说，它会记录每次车头方向的变化，并把这些变化累加起来，最终得到一个总的旋转角度。如果不需要计算了，它会把所有记录清空，重新开始。
和之前计算质点旋转角度函数的区别
之前那个函数（Cal_PlasmidsRotation）是计算某个质点（可以理解为小车上的一个关键点）的旋转角度。而这个函数（Cal_YawRotation）是计算小车车头方向（航向角）的旋转角度。两者的区别在于：
计算对象不同：
质点旋转角度：计算的是小车上某个特定点的旋转情况，可能和小车的整体运动方向不完全一致。
航向角旋转：计算的是小车车头方向的变化，更直观地反映了小车的转向情况。
数据来源不同：
质点旋转角度：使用的是CarStatusNode.Centripetal_yaw（向心偏航角），这个角度可能和小车的运动轨迹有关。
航向角旋转：使用的是CarStatusNode.imuYaw（IMU航向角），这个角度是由惯性测量单元（IMU）直接测量得到的，更准确地反映了小车车头的方向。
 * */
void Cal_YawRotation(void) // 计算旋转航向角
{
    static int init_flag = 0; // 初始化标志，用于判断是否是第一次进入函数
    float d_yaw; // 用于存储当前时刻与上一时刻的航向角差值
    static float last_imuYaw; // 上一次的IMU（惯性测量单元）航向角，用于计算角度差

    // 判断是否需要计算旋转航向角
    if (CarStatusNode.Cal_Rotation_yaw_flag)
    {
        // 如果是第一次进入函数
        if (!init_flag)
        {
            init_flag++; // 将初始化标志置为1，表示已经初始化过
            last_imuYaw = CarStatusNode.imuYaw; // 记录当前的IMU航向角
            CarStatusNode.rotation_yaw = 0; // 初始化旋转航向角为0
        }
        else
        {
            // 计算当前IMU航向角与上一次航向角之间的最小误差角度
            d_yaw = Get_MinErrorYaw(CarStatusNode.imuYaw, last_imuYaw);
            last_imuYaw = CarStatusNode.imuYaw; // 更新上一次的IMU航向角为当前值
            CarStatusNode.rotation_yaw += d_yaw; // 将角度差累加到总旋转航向角中
        }
    }

    // 如果不需要计算旋转航向角，并且之前已经初始化过
    if (!CarStatusNode.Cal_Rotation_yaw_flag && init_flag)
    {
        init_flag = 0; // 将初始化标志置为0，表示未初始化
        CarStatusNode.rotation_yaw = 0; // 重置旋转航向角为0
    }
}
/*
 * 解释
    想象你手里拿着一个陀螺，让它在桌子上旋转。我们想计算这个陀螺总共转了多少圈（或者说旋转了多少角度）。
    初始化：第一次开始观察陀螺的时候，我们把陀螺的旋转角度记为0，并且记录下陀螺当前的方向（偏航角）。
    计算旋转角度：过一会儿，我们再看陀螺，发现它的方向变了。我们计算一下这个方向变化了多少角度（d_yaw），然后把这个角度加到之前的总旋转角度上。
    重复计算：每次观察陀螺的时候，我们都重复上面的步骤，直到我们不想再观察了。
    结束计算：当我们决定不再观察陀螺的时候，我们把所有记录都清空，准备下一次观察。
*/
void Cal_PlasmidsRotation(void) // 计算质点的旋转角度（可以不用）
{
    static int init_flag = 0; // 初始化标志，用于判断是否是第一次进入函数
    static float Last_Centripetal_yaw; // 上一次的向心偏航角，用于计算角度差
    float d_yaw; // 当前时刻与上一时刻的偏航角差值

    // 判断是否需要计算旋转角度
    if (CarStatusNode.Cal_Rotation_Angle_flag)
    {
        // 如果是第一次进入函数
        if (!init_flag)
        {
            init_flag++; // 将初始化标志置为1，表示已经初始化过
            CarStatusNode.Plasmids_rotation = 0; // 初始化质点旋转角度为0
            Last_Centripetal_yaw = CarStatusNode.Centripetal_yaw; // 记录当前的向心偏航角
        }
        else
        {
            // 计算当前时刻与上一时刻的偏航角差值
            d_yaw = Get_MinErrorYaw(CarStatusNode.Centripetal_yaw, Last_Centripetal_yaw);
            Last_Centripetal_yaw = CarStatusNode.Centripetal_yaw; // 更新上一次的向心偏航角
            CarStatusNode.Plasmids_rotation += d_yaw; // 累加质点的旋转角度
        }
    }
    // 如果不需要计算旋转角度，并且之前已经初始化过
    if (!CarStatusNode.Cal_Rotation_Angle_flag && init_flag)
    {
        init_flag = 0; // 将初始化标志置为0，表示未初始化
        Last_Centripetal_yaw = 0; // 将上一次的向心偏航角置为0
        CarStatusNode.Plasmids_rotation = 0; // 将质点旋转角度置为0
    }
}
