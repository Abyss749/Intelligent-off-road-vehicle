/*
 * Math_Function.c
 *
 *  Created on: 2023年6月15日
 *      Author: Oldartist
 */
#include"Math_Function.h"
int Round_FloatToInt(float nun)
{
    float Decimal=nun-(int)nun;
    if(Decimal>=0.5) Decimal=1;
    else Decimal=0;
    return (int)(nun+Decimal);
}
int judege_doublezero(double *number)
{
    if(*number<0.000001&&*number>-0.000001)
    {
        *number=0;
        return 1;
    }
    else return 0;
}
Double_number double_div(double num1,double num2)
{
    Double_number num_temp;
    if(judege_doublezero(&num2))
    {
        num_temp.Double_state=INFINITYNUM;
    }
    else if(judege_doublezero(&num1))
    {
        num_temp.Double_state=ZERONUM;
    }else
    {
        num_temp.num=num1/num2;
        num_temp.Double_state=NORMAL_DOUBLENUM;
    }
    return num_temp;
}
double numerator;
double denominator;
Line leastSquaresFit(double x[], double y[], int n) {
    Line temp_l;
    double sum_x = 0.0;
    double sum_y = 0.0;
    double sum_xy = 0.0;
    double sum_xx = 0.0;
    int i;
    // 计算各项和
    for (i = 0; i < n; i++) {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_xx += x[i] * x[i];
    }
    // 计算斜率和截距
    double mean_x = sum_x / n;
    double mean_y = sum_y / n;
    /*double */numerator = sum_xy - n * mean_x * mean_y;
    /*double */denominator = sum_xx - n * mean_x * mean_x;
    Double_number double_slope;
    double_slope=double_div(numerator,denominator);
    if(double_slope.Double_state==ZERONUM)
    {
        temp_l.line_state=ZEROSLOPE;
        temp_l.intercept = mean_y;
    }
    else if(double_slope.Double_state==INFINITYNUM)
    {
        temp_l.line_state=OVERSLOPE;
        temp_l.intercept = mean_x;
    }
    else
    {
        temp_l.line_state=NORMALSLOPE;
        temp_l.slope=double_slope.num;
        temp_l.intercept = mean_y - temp_l.slope * mean_x;
    }
    return temp_l;
}
Point Get_Intersection_of_line(Line Line1,Line Line2)//求取两条直线的交点
{
    Point p;
    if(Line1.line_state==Line2.line_state&&!(Line1.line_state==NORMALSLOPE&&Line2.line_state==NORMALSLOPE&&Line1.slope!=Line2.slope))
    {
        p.Point_state=NONEPOINT;
    }
    else if(Line1.line_state==OVERSLOPE&&Line2.line_state==ZEROSLOPE)
    {
        p.x=Line1.intercept;
        p.y=Line2.intercept;
        p.Point_state=NORMALPOINT;
    }else if(Line1.line_state==ZEROSLOPE&&Line2.line_state==OVERSLOPE)
    {
        p.x=Line2.intercept;
        p.y=Line1.intercept;
        p.Point_state=NORMALPOINT;
    }else if(Line1.line_state==OVERSLOPE&&Line2.line_state==NORMALSLOPE)
    {
        p.x=Line1.intercept;
        p.y=(Line1.intercept-Line2.intercept)/Line2.slope;
        p.Point_state=NORMALPOINT;
    }else if(Line1.line_state==NORMALSLOPE&&Line2.line_state==OVERSLOPE)
    {
        p.x=Line2.intercept;
        p.y=(Line2.intercept-Line1.intercept)/Line1.slope;
        p.Point_state=NORMALPOINT;
    }else
    {
        p.x=(Line2.intercept-Line1.intercept)/(Line1.slope-Line2.slope);
        p.y=Line1.slope*p.x+Line1.intercept;
        p.Point_state=NORMALPOINT;
    }
    return p;
}
Point Get_Sagging_point(Line line,Point point)//已知一条直线和一个线外的点，求该点与线的垂点
{
    Point p;
    if(line.line_state==OVERSLOPE)
    {
        if(line.intercept==point.x) p=point;
        else
        {
            p.x=line.intercept;
            p.y=point.y;
            p.Point_state=NORMALPOINT;
        }
    }else if(line.line_state==ZEROSLOPE)
    {
        if(line.intercept==point.y) p=point;
        else
        {
            p.x=point.x;
            p.y=line.intercept;
            p.Point_state=NORMALPOINT;
        }
    }
    else if(line.slope*point.x+line.intercept==point.y)
    {
        p= point;
    }else
    {
        Line temp_line;
        temp_line.slope=-1/line.slope;
        temp_line.intercept=point.y+point.x/line.slope;
        p=Get_Intersection_of_line(line,temp_line);
    }
    return p;
}

