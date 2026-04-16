/**
* @filename: cam_preprocess[鎽勫儚澶村浘鍍忛澶勭悊]
* @filepath: /MineSrc/app/CamAlgorithm
* @function: 鎽勫儚澶村浘鍍忕殑棰勫鐞嗭紝鍖呮嫭鍘嬬缉銆佷簩鍊煎寲绛�
* @author:   CyberLab-AI_Vision
*/

#ifndef CAM_PREPROCESS
#define CAM_PREPROCESS

#include "zf_common_headfile.h"

#define BASIC_LR_JUMP_BLACK(x,y)    (CDM_TEMP_POINT_BLACK(x,y)&&(CDM_TEMP_POINT_WHITE(x+1,y)||CDM_TEMP_POINT_WHITE(x-1,y))) //妯悜榛戣壊璺冲彉鐐癸紝娉ㄦ剰鏁扮粍涓嶅彲瓒婄晫
#define BASIC_LR_JUMP_WHITE(x,y)    (CDM_TEMP_POINT_WHITE(x,y)&&(CDM_TEMP_POINT_BLACK(x+1,y)||CDM_TEMP_POINT_BLACK(x-1,y)))// 妯悜鐧借壊璺冲彉鐐癸紝娉ㄦ剰鏁扮粍涓嶅彲瓒婄晫
typedef struct
{
  int x;  //妯潗鏍�
  int y;  //绾靛潗鏍�
}_POINT_; //宸︿笂瑙掍负璧峰鐐�(0,0)

/* 鍥惧儚澶у皬瀹氫箟 */
#define	IMG_ROW		MT9V03X_H
#define	IMG_COL		MT9V03X_W

/* 鍥惧儚杈圭晫瀹氫箟 */
#define IMG_BLACK       (0) // black point
#define IMG_WHITE       (1) // white point

#define ERROR_LINE      (0)   // line<=ERROR_LINE,the image is not true

#define IMG_WIDTH      (IMG_COL)                 //鍥惧儚鐨勫
#define IMG_HEIGHT     (IMG_ROW)                  //鍥惧儚鐨勯珮
#define IMG_TOP         (5)   // 0
#define IMG_BOTTOM      (IMG_ROW-1)  // IMG_HEIGHT - 1
#define IMG_LEFT        (0)   // 0
#define IMG_RIGHT       (IMG_COL-1)  // IMG_WIDTH - 1
#define IMG_CENTER      (IMG_COL/2)  // (IMAGE_RIGHT - IMAGE_LEFT) >> 1
#define IMG_ERROR       (19)                   //杩滄柟璇樊(19)

#define IMG_BUTTOM   (IMG_BOTTOM)        //鍥惧儚搴曢儴

/* 鍥惧儚鍍忕礌鍊煎畾涔� */
#define IMG_BLACK       (0) // black point
#define IMG_WHITE       (1) // white point


#define WT0(x,y) (BinaryImg_CDM[(y)][(x)] == IMG_WHITE) //鐧斤細x涓哄垪鏁帮紝y涓鸿鏁�
#define BK0(x,y) (BinaryImg_CDM[(y)][(x)] == IMG_BLACK) //榛戯細x涓哄垪鏁帮紝y涓鸿鏁�
//鍛ㄥ洿8鐐圭殑榛戠櫧鎯呭喌鍒ゆ柇
#define WT7(x,y) (WT0(x-1,y))   //宸�7鐧�
#define WT3(x,y) (WT0(x+1,y))   //鍙�3鐧�
#define WT5(x,y) (WT0(x,y-1))   //涓�5鐧�
#define WT1(x,y) (WT0(x,y+1))   //涓�1鐧�
#define WT6(x,y) (WT0(x-1,y-1)) //宸︿笂6鐧�
#define WT8(x,y) (WT0(x-1,y+1)) //宸︿笅8鐧�
#define WT4(x,y) (WT0(x+1,y-1)) //鍙充笂4鐧�
#define WT2(x,y) (WT0(x+1,y+1)) //鍙充笅2鐧�
#define BK7(x,y) (BK0(x-1,y))   //宸�7榛�
#define BK3(x,y) (BK0(x+1,y))   //鍙�3榛�
#define BK5(x,y) (BK0(x,y-1))   //涓�5榛�
#define BK1(x,y) (BK0(x,y+1))   //涓�1榛�
#define BK6(x,y) (BK0(x-1,y-1)) //宸︿笂6榛�
#define BK8(x,y) (BK0(x-1,y+1)) //宸︿笅8榛�
#define BK4(x,y) (BK0(x+1,y-1)) //鍙充笂4榛�
#define BK2(x,y) (BK0(x+1,y+1)) //鍙充笅2榛�
//涓績鏄櫧锛岄偦鐐规槸榛�
#define WT0_BK7(x,y) (WT0(x,y) && BK7(x,y)) // 宸� 7榛�
#define WT0_BK3(x,y) (WT0(x,y) && BK3(x,y)) // 鍙� 3榛�
#define WT0_BK5(x,y) (WT0(x,y) && BK5(x,y)) // 涓� 5榛�
#define WT0_BK1(x,y) (WT0(x,y) && BK1(x,y)) // 涓� 1榛�
#define WT0_BK6(x,y) (WT0(x,y) && BK6(x,y)) //宸︿笂6榛�
#define WT0_BK8(x,y) (WT0(x,y) && BK8(x,y)) //宸︿笅8榛�
#define WT0_BK4(x,y) (WT0(x,y) && BK4(x,y)) //鍙充笂4榛�
#define WT0_BK2(x,y) (WT0(x,y) && BK2(x,y)) //鍙充笅2榛�
//涓績鏄櫧锛岄偦鐐规槸鐧�
#define WT0_WT7(x,y) (WT0(x,y) && WT7(x,y)) // 宸� 7鐧�
#define WT0_WT3(x,y) (WT0(x,y) && WT3(x,y)) // 鍙� 3鐧�
#define WT0_WT5(x,y) (WT0(x,y) && WT5(x,y)) // 涓� 5鐧�
#define WT0_WT1(x,y) (WT0(x,y) && WT1(x,y)) // 涓� 1鐧�
#define WT0_WT6(x,y) (WT0(x,y) && WT6(x,y)) //宸︿笂6鐧�
#define WT0_WT8(x,y) (WT0(x,y) && WT8(x,y)) //宸︿笅8鐧�
#define WT0_WT4(x,y) (WT0(x,y) && WT4(x,y)) //鍙充笂4鐧�
#define WT0_WT2(x,y) (WT0(x,y) && WT2(x,y)) //鍙充笅2鐧�
//涓績鏄粦锛岄偦鐐规槸鐧�
#define BK0_WT7(x,y) (BK0(x,y) && WT7(x,y)) // 宸� 7鐧�
#define BK0_WT3(x,y) (BK0(x,y) && WT3(x,y)) // 鍙� 3鐧�
#define BK0_WT5(x,y) (BK0(x,y) && WT5(x,y)) // 涓� 5鐧�
#define BK0_WT1(x,y) (BK0(x,y) && WT1(x,y)) // 涓� 1鐧�
#define BK0_WT6(x,y) (BK0(x,y) && WT6(x,y)) //宸︿笂6鐧�
#define BK0_WT8(x,y) (BK0(x,y) && WT8(x,y)) //宸︿笅8鐧�
#define BK0_WT4(x,y) (BK0(x,y) && WT4(x,y)) //鍙充笂4鐧�
#define BK0_WT2(x,y) (BK0(x,y) && WT2(x,y)) //鍙充笅2鐧�
//涓績鏄粦锛岄偦鐐规槸榛�
#define BK0_BK7(x,y) (BK0(x,y) && BK7(x,y)) // 宸� 7榛�
#define BK0_BK3(x,y) (BK0(x,y) && BK3(x,y)) // 鍙� 3榛�
#define BK0_BK5(x,y) (BK0(x,y) && BK5(x,y)) // 涓� 5榛�
#define BK0_BK1(x,y) (BK0(x,y) && BK1(x,y)) // 涓� 1榛�
#define BK0_BK6(x,y) (BK0(x,y) && BK6(x,y)) //宸︿笂6榛�
#define BK0_BK8(x,y) (BK0(x,y) && BK8(x,y)) //宸︿笅8榛�
#define BK0_BK4(x,y) (BK0(x,y) && BK4(x,y)) //鍙充笂4榛�
#define BK0_BK2(x,y) (BK0(x,y) && BK2(x,y)) //鍙充笅2榛�



//杩欎釜鏆傛椂鍏堟斁鍦ㄨ繖閲�
#define		True		1
#define		False		0

/* 杩為�氬煙鐩稿叧瀹氫箟 */
#define MAX_AREA    (255) // [杩為�氬煙閫掑綊娆℃暟鐩稿叧]娉ㄦ剰锛歶int8_t 涓嶅彲浠ュぇ浜� 255
//杩為�氬煙杈撳嚭鍥惧儚瀹忓畾涔�
#define CDM_TEMP_BINARY 						 BinaryImg_CDM
#define CDM_TEMP_POINT_WHITE(x,y)		(BinaryImg_CDM[y][x] == 1)
#define CDM_TEMP_POINT_BLACK(x,y)		(BinaryImg_CDM[y][x] == 0)
#define CDM_LAST_IMG_BLACK(x,y)                 (Last_IMG[y][x] == 0)
#define CDM_TEMP_POINT(x,y)		        (BinaryImg_CDM[y][x])
#define CDM_TEMP_POINT_SET(x,y)			(BinaryImg_CDM[y][x] = 1)
#define CDM_TEMP_POINT_RESET(x,y)		(BinaryImg_CDM[y][x] = 0)


//鍥惧儚鍒濇閰嶇疆缁撴瀯浣�
typedef struct
{
	int Threshold;       /* 闃堝�� */
	int minThres;				 /* 鏈�灏忛槇鍊� */
	int maxThres;				 /* 鏈�澶ч槇鍊� */
	float white_threshold;
}Img_Config;
extern Img_Config ImgConf;

//杩為�氬煙鐩稿叧缁撴瀯浣�
typedef struct
{
	int16_t stRun[MAX_AREA];       // 鍖哄煙璧峰鐐�
	int16_t enRun[MAX_AREA];       // 鍖哄煙缁堢偣
	int16_t rowRun[MAX_AREA];      // 鍖哄煙鎵�鍦ㄨ
	int16_t numOfRuns;             // 瀵绘壘鍒扮殑鎬诲尯鍩�

	int16_t eq_l[MAX_AREA];        // 绛変环鍖哄煙宸︽爣
	int16_t eq_r[MAX_AREA];        // 绛変环鍖哄煙鍙虫爣锛屽嵆鍚屼竴涓嬫爣鐨� eq_l 鍜� eq_r 涓鸿繛閫氬尯鍩熸爣鍙�
	int16_t peq;                   // 绛変环鍖哄煙涓暟锛屾渶鍚庝竴涓瓑浠峰尯鍩熶负	peq - 1

	int16_t equival[MAX_AREA];     // 涓昏绛変环鍖哄煙琛紝瀛樺偍渚嬶細1锛�0锛�1锛�0锛�1锛�0锛�1锛�1锛�1锛�0锛�1锛�0锛�1...
	int16_t lastSign_equival;	   	 // 绛変环琛ㄤ腑锛屾渶鍚庝竴涓瓑浠峰尯鍩熺殑鏍囧彿
}ConDomainNode;
extern ConDomainNode cdm;

extern uint8 BinaryImg[IMG_ROW][IMG_COL];				//浜屽�煎寲鍥惧儚
extern uint8 BinaryImg_CDM[IMG_ROW][IMG_COL];		//杩為�氬煙鍚庤緭鍑虹殑浜屽�煎寲鍥惧儚
extern uint8 CmpressedImg[IMG_ROW][IMG_COL];  

void Connected_Domain(ConDomainNode *cdm, int16 find_back);
void CDM_Segment(ConDomainNode *cdm);
extern void CDM_deal(void);

int16 CDM_MainStreet_Segment_LEFT_UP(ConDomainNode *cdm, int16 LEFT, int16 TOP, _POINT_ *bot, _POINT_ *top);
int16 CDM_MainStreet_Segment_RIGHT_UP(ConDomainNode *cdm, int16 RIGHT, int16 TOP, _POINT_ *bot, _POINT_ *top);

/**
 * @description: 鎵句富閬撳浘鍍忓垎鍓茬偣
 * @Author: Wei Zhou
 * @param {type} cdm    {ConDomainNode *} 淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 *               ele    {ELEMENT_SIGN} 鍏冪礌绫诲瀷
 */
// 鎼滅储涓嬩竴涓偣鐨勬柟鍚�
typedef enum
{
    MainStreet_LEFT,
    MainStreet_RIGHT
} MainStreetType;

extern int16 CDM_MainStreet_Point(ConDomainNode *cdm, MainStreetType mst, _POINT_ *point);


void JumpInit(void);
void ImgPreprocess(void);

#endif

