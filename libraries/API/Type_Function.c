/*
 * Type_Function.c
 *
 *  Created on: 2023年6月2日
 *      Author: 13687
 */
#include<Type_Function.h>

void Get_Comma(const char *data,unsigned char index[]) // 定义一个名为Get_Comma的函数，接受一个字符串指针data和一个无符号字符数组index作为参数
{
    u8 data_p=0; // 定义一个无符号8位整数data_p，初始化为0，用于遍历字符串data
    int index_p=0; // 定义一个整数index_p，初始化为0，用于记录index数组的索引
    while(data[data_p]!='\0') // 当data字符串未到达结束符\0时，执行循环
    {
        if(data[data_p]==',') // 如果当前字符是逗号
        {
            index[index_p]=data_p; // 将当前字符的索引存储到index数组中
            index_p++; // index数组的索引递增
        }
        data_p++; // 移动到字符串data的下一个字符
    }
} // 函数结束
int u8_to_int(unsigned char char_num)
{
    return char_num-'1'+1;
}
double string_to_double(const char *data,u8 index[],int num)
{
    int comma_num=num-1;
    int type=0;
    comma_num=index[comma_num];//第一个，符号位置
    int data_p=comma_num+1;
    double number=0;
    int dived_num=10;
    while(data[data_p]!=',')//
    {
        if(data[data_p]=='.')//小数点识别
        {
            type=1;
            data_p++;
        }
        if(data[data_p]!='.')
        {
            if(type==0) number=number*10+u8_to_int(data[data_p]);//小数点前
            else
            {
                number=number+(double)u8_to_int(data[data_p])/dived_num;//小数点后
                dived_num*=10;
            }
        }
        data_p++;
    }
    return number;
}
void double_to_string(double num, char *str,int integer_num, int precision) {
    int integer_part = (int) num;
    double decimal_part = fabs(num - integer_part);

    int i = 0, j, is_negative = 0;
    char temp;

    /* 处理负数情况 */
    if (integer_part < 0) {
        is_negative = 1;
        integer_part = -integer_part;
    }

    /* 逆序生成数字字符串 */
    do {
        str[i++] = integer_part % 10 + '0';
        integer_part /= 10;
    } while (integer_part);

    /* 添加负号 */
    if (is_negative) {
        str[i++] = '-';
    }

    /* 翻转字符串 */
    for (j = 0; j < i / 2; j++) {
        temp = str[j];
        str[j] = str[i - j - 1];
        str[i - j - 1] = temp;
    }

    // Reverse integer part in string
    j = i - 1;
    while (i < j) {
        char temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
    int k;
    // Add decimal point and decimal part to string
    if (precision > 0) {
        str[i++] = '.';
        for (k = 0; k < precision; k++) {
            decimal_part *= 10;
            str[i++] = (int) decimal_part % 10 + '0';
        }
    }

    // Add null terminator to string
    str[i] = '\0';
}
void float_to_string(float num, char *str,int integer_num, int precision) {
    int integer_part = (int) num;
    float decimal_part = fabs(num - integer_part);

    int i = 0, j, is_negative = 0;
    char temp;

    /* 处理负数情况 */
    if (integer_part < 0) {
        is_negative = 1;
        integer_part = -integer_part;
    }

    /* 逆序生成数字字符串 */
    do {
        str[i++] = integer_part % 10 + '0';
        integer_part /= 10;
    } while (integer_part);

    /* 添加负号 */
    if (is_negative) {
        str[i++] = '-';
    }

    /* 翻转字符串 */
    for (j = 0; j < i / 2; j++) {
        temp = str[j];
        str[j] = str[i - j - 1];
        str[i - j - 1] = temp;
    }

    // Reverse integer part in string
    j = i - 1;
    while (i < j) {
        char temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
    int k;
    // Add decimal point and decimal part to string
    if (precision > 0) {
        str[i++] = '.';
        for (k = 0; k < precision; k++) {
            decimal_part *= 10;
            str[i++] = (int) decimal_part % 10 + '0';
        }
    }

    // Add null terminator to string
    str[i] = '\0';
}

/**
 * @description: GPS数据处理函数
 * @Author: Aoiiix && Young
 * @param: {type} u8* buf     位置数组
 *                char* line  信息指针
 * @return: NULL
 *  buf[n] : 第n个','位置
 */

void FindComma(u8 *buf, char *line)
{
    const char *p = line;
    u8 times = 0;
    buf++;
    while (*(p + times) != '\0')
    {
        if (*(p + times) == ',')
        {
            *buf = times;
            buf++;
            times++;
        }
        else
            times++;
    }
}
/**
 * @description: 字符串转浮点型数据,整散分离
 * @Author: Aoiiix && Young
 * @param: {type} char* buf     信息指针
 *                u8* index   逗号下标数组
 *                u8  第几个逗号后的数据
 *                bool intflag 整型或浮点型
 *                int* num     数据接收数组 0为整数 1为小数
 * @return:      void
 *
 */
void GetNumberSeparate(char *buf, u8 *index, u8 n ,int* num)
{
    u8 data[20];
    u8 count = 0;
    u8 i;
    u8 point;
    for (i = 0; i <*(index + n + 1) - *(index + n); i++)
    {
        if (i == 0)
            while (*(buf + *(index + n) + i + 1) == '0') //去掉高位补位0
                i++;
        *(data + count) = *(buf + *(index + n) + i + 1);
        if (*(data + count) == '.')
            point = count;
        count++;
    }
    for (i = 0; i < count-1; i++)
    {
        if (i < point)
            *num = *num * 10 + (*(data + i) - '0');
        if (i>point)
            *(num+1) = *(num+1) * 10 + (*(data + i) - '0');
    }

}
/**
 * @description: 字符串转浮点型
 * @Author: Aoiiix && Young
 * @param: {type} char* buf     信息指针
 *                u8* index   逗号下标数组
 *                u8  第几个逗号后的数据
 * @return:      num
 *
 */
float GetNumber(char *buf, u8 *index, u8 n)
{
    u8 data[10];
    u8 count = 0;
    volatile u8 i;
    int point = 0;
    bool flag = 0;
    float num = 0;
    for (i = 0; i < *(index + n + 1) - *(index + n); i++)
    {
        if (i == 0)
        {while (*(buf + *(index + n) + i + 1) == '0'&&*(buf + *(index + n) + i + 2)!='.') //去掉高位补位0
                i++;
            if (*(buf + *(index + n) + i + 1) == '-')
            {
                i++;
                flag = 1;
            }
        }
        *(data + count) = *(buf + *(index + n) + i + 1);
        if (*(data + count) == '.')
            point = count;
        count++;
    }
    if (point == 0)  //没有小数点.
    {
         point = 255;
    }
    for (i = 0; i < count-1; i++)
    {
        if (i < point)
            num = num * 10 + (*(data + i) - '0');
        if (i > point)
            num += (*(data + i) - '0') * myMath_power(0.1, i - point);
    }
    if (flag)
    return -num;
    else
        return num;
}
