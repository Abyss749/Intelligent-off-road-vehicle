#ifndef __INTERATION_H
#define __INTERATION_H
#include "zf_common_headfile.h"
#include "isr.h"
#define LineNum 15

#define Row (row*8)
typedef struct
{
  char*  label;
	void*  data;
	u8     intlenth;
	u8     floatlenth;
	u8     floatflag;
	bool   logflag;
}RowInf;

extern RowInf RowNode[LineNum];
extern bool Fatfs[LineNum];

#endif


