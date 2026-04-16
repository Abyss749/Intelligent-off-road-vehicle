/*
 * Math_Function.h
 *
 *  Created on: 2023年6月15日
 *      Author: Oldartist
 */

#ifndef LIBRARIES_API_MATH_FUNCTION_H_
#define LIBRARIES_API_MATH_FUNCTION_H_
#include "zf_common_headfile.h"
typedef enum
{
    ZERONUM,
    INFINITYNUM,
    NORMAL_DOUBLENUM,
}Double_State;
typedef struct
{
    double num;
    Double_State Double_state;
}Double_number;

typedef enum
{
    NORMALPOINT,
    NONEPOINT
}Point_State;
typedef struct
{
    double x;
    double y;
    Point_State Point_state;
}Point;

typedef enum
{
    NORMALSLOPE,
    OVERSLOPE,
    ZEROSLOPE
}Line_State;
typedef struct
{
    double slope;
    double intercept;
    Line_State line_state;
}Line;
int Round_FloatToInt(float nun);
int judege_doublezero(double *number);
Line leastSquaresFit(double x[], double y[], int n);
Point Get_Intersection_of_line(Line Line1,Line Line2);//求取两条直线的交点
Point Get_Sagging_point(Line line,Point point);//已知一条直线和一个线外的点，求该点与线的垂点

extern double numerator;
extern double denominator;


#endif /* LIBRARIES_API_MATH_FUNCTION_H_ */
