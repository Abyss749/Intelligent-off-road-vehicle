/**
* @filename: cam_preprocess[鎽勫儚澶村浘鍍忛澶勭悊]
* @filepath: /MineSrc/app/CamAlgorithm
* @function: 鎽勫儚澶村浘鍍忕殑棰勫鐞嗭紝鍖呮嫭鍘嬬缉銆佷簩鍊煎寲绛�
* @author:   CyberLab-AI_Vision
*/
#include "cam_preprocess.h"

//浜屽�煎寲瀹忓畾涔�
#define CAM_POINT_GRAY(x,y)             (CmpressedImg[y][x])   //鑾峰彇鐏板害鍊�
#define CAM_POINT_BINARY_SET(x,y)       (BinaryImg[y][x] = 1)  //浜屽�煎寲鍙樼櫧鐐�
#define CAM_POINT_BINARY_RESET(x,y)     (BinaryImg[y][x] = 0)	 //浜屽�煎寲鍙橀粦鐐�

//杩為�氬煙杈撳叆鍥惧儚瀹忓畾涔�
#define CDM_POINT_WHITE(x,y)    		(BinaryImg[y][x] == 1)
#define CDM_POINT_BLACK(x,y)    		(BinaryImg[y][x] == 0)


#define CDM_offset  (0) //鐢ㄤ簬鎺у埗杩為�氬尯鍩熺殑鏈�灏忚繛鎺ョ偣鏁�(褰撹繛閫氬尯鍩熷湪涓婁竴琛岃竟鐣屾椂)锛屽彇 offset2 > 0
#define RUN_MIN_LEN (0) //鍘绘帀闀垮害灏忎簬绛変簬0鐨勭偣锛岋紙0锛夊疄闄呴暱搴︽槸1涓儚绱�



//鍥惧儚鍙傛暟閰嶇疆缁撴瀯浣撳彉閲�
Img_Config ImgConf =
{
	.Threshold = 0,
	.minThres = 100,
	.maxThres = 180,
	.white_threshold =0.45// 0.45f,//4
};


//鍥惧儚鏁版嵁瀹氫箟
uint8 CmpressedImg[IMG_ROW][IMG_COL];     		//鍘嬬缉鍥惧儚
uint8 BinaryImg[IMG_ROW][IMG_COL];						//鍘熷浜屽�煎寲鍥惧儚
uint8 BinaryImg_CDM[IMG_ROW][IMG_COL];				//杩為�氬煙鍚庤緭鍑虹殑浜屽�煎寲鍥惧儚
uint8 JumpRow[IMG_ROW],JumpColumn[IMG_COL];		//閲囨牱鐐逛俊鎭�


ConDomainNode cdm;  //杩為�氬煙缁撴瀯浣撳彉閲�

//閲囨牱鐐瑰垵濮嬪寲
void JumpInit(void)
{
    float jump_column = 0;
		float jump_row = 0;
    uint8_t count = 0;

    jump_column = (float)MT9V03X_W / (float)IMG_COL;
		jump_row = (float)MT9V03X_H / (float)IMG_ROW;

    for(count = 0; count < IMG_COL; ++count)
    {
        JumpColumn[count] = (int)(jump_column * count);
    }
		for(count = 0; count < IMG_ROW; ++count)
    {
        JumpRow[count] = (int)(jump_row * count);
    }
}

//鍥惧儚鍘嬬缉
void ImageCompression()
{
    uint8_t row, column=0;

    for(row = 0; row < IMG_ROW; ++row)
    {
        for(column = 0; column < IMG_COL; ++column)
        {
            CmpressedImg[row][column] = mt9v03x_image[JumpRow[row]][JumpColumn[column]];
        }
    }
}


/**
 * @func	  	鑷姩闃堝�煎嚱鏁�
 * @Author		Wei Zhou
 * @param 		{type} Image {uint8_t *}  闇�瑕侀槇鍊肩殑鍘熷鍥惧儚
 *               row                鍥惧儚鐨勮鏁�
 *               column             鍥惧儚鐨勫垪鏁�
 *               thres              鍚戝綋鍓嶇殑闃堝��
 *               deltThres          鏈�灏忎袱娆￠槇鍊煎樊鍊�
 *               low                杈撳嚭鐨勬渶灏忛槇鍊�
 *               top                杈撳嚭鐨勬渶澶ч槇鍊�
 * @return: 	闃堝��
 */
uint8_t Automatic_Threshold(const uint8_t thres, const uint8_t deltThres, const int16_t low, const int16_t top)
{
    uint8_t     lastThres;                  // 闃堝��
    uint8_t     newThres = thres;           // 鏇存柊鍚庣殑闃堝��
    uint32_t    countValue_LessThres;       // 淇濆瓨鐏板害灏忎簬闃堝�肩殑鐐圭殑鎬荤伆搴�
    uint32_t    countValue_MoreThres;       // 淇濆瓨鐏板害澶т簬闃堝�肩殑鐐圭殑鎬荤伆搴�
    uint16_t    countNum_LessThres;         // 淇濆瓨鐏板害灏忎簬闃堝�肩殑鐐圭殑涓暟
    uint16_t    countNum_MoreThres;         // 淇濆瓨鐏板害澶т簬闃堝�肩殑鐐圭殑涓暟
    uint32_t    averageValue_LessThres;
    uint32_t    averageValue_MoreThres;
    static uint32    lastaverageValue_LessThreshold = 0;
    static uint32    lastaverageValue_MoreThreshold = 0;
    uint8_t     r, c;

    uint8_t     times = 0;

    do{
        if (times++ > 2) break;

        countValue_LessThres = 0;
        countValue_MoreThres = 0;
        countNum_LessThres = 0;
        countNum_MoreThres = 0;

        lastThres = newThres;

        for(r = IMG_TOP; r < IMG_ROW; r++)
        {
            for(c = 0; c < IMG_COL; c++)
            {
                if(CAM_POINT_GRAY(c,r) < newThres)
                {
                    countValue_LessThres += CAM_POINT_GRAY(c,r);
                    countNum_LessThres++;
                }
                else{
                    countValue_MoreThres += CAM_POINT_GRAY(c,r);
                    countNum_MoreThres++;
                }
            }
        }

//				if (countNum_LessThres < 100) // 灏忎簬 100 涓粦鐐癸紝闃堝�间笉鍙�
//        {
//        	return thres;
//        }

				if(countNum_LessThres == 0)
        {
            averageValue_LessThres = lastaverageValue_LessThreshold;
        }
        else
        {
            averageValue_LessThres = countValue_LessThres / countNum_LessThres;
            lastaverageValue_LessThreshold = averageValue_LessThres;
        }

        if(countNum_MoreThres == 0)
        {
            averageValue_MoreThres = lastaverageValue_MoreThreshold;
        }
        else
        {
            averageValue_MoreThres = countValue_MoreThres / countNum_MoreThres;
            lastaverageValue_MoreThreshold = averageValue_MoreThres;
        }

        newThres = (uint8_t)((averageValue_LessThres * ImgConf.white_threshold + averageValue_MoreThres * (1.0f-ImgConf.white_threshold)));
    }while(_abs(newThres - lastThres) > deltThres);

    return _limit(newThres, low, top);
}

static uint8 Automatic_Threshold_new(uint8 *ImageCmprsData, uint8 row, uint8 column, uint8 *threshold, uint8 deltThreshold)
{
    uint8     lastThreshold;                  // 闃堝��
    uint8     newThreshold = *threshold;      // 鏇存柊鍚庣殑闃堝��
    uint32    countValue_LessThreshold;       // 淇濆瓨鐏板害灏忎簬闃堝�肩殑鐐圭殑鎬荤伆搴�
    uint32    countValue_MoreThreshold;       // 淇濆瓨鐏板害澶т簬闃堝�肩殑鐐圭殑鎬荤伆搴�
    uint16    countNum_LessThreshold;         // 淇濆瓨鐏板害灏忎簬闃堝�肩殑鐐圭殑涓暟
    uint16    countNum_MoreThreshold;         // 淇濆瓨鐏板害澶т簬闃堝�肩殑鐐圭殑涓暟
    uint32    averageValue_LessThreshold;
    uint32    averageValue_MoreThreshold;
    static uint32    lastaverageValue_LessThreshold = 0;
    static uint32    lastaverageValue_MoreThreshold = 0;
    uint8     r, c;

    do{
        countValue_LessThreshold = 0;
        countValue_MoreThreshold = 0;
        countNum_LessThreshold = 0;
        countNum_MoreThreshold = 0;

        lastThreshold = newThreshold;

        for(r = 0; r < row; r++)
        {
            for(c = 0; c < column; c++)
            {
                if(*(ImageCmprsData + r*column + c) < newThreshold)
                {
                    countValue_LessThreshold += *(ImageCmprsData + r*column + c);
                    countNum_LessThreshold++;
                }
                else{
                    countValue_MoreThreshold += *(ImageCmprsData + r*column + c);
                    countNum_MoreThreshold++;
                }
            }
        }

        if(countNum_LessThreshold == 0)
        {
            averageValue_LessThreshold = lastaverageValue_LessThreshold;
        }
        else
        {
            averageValue_LessThreshold = countValue_LessThreshold / countNum_LessThreshold;
            lastaverageValue_LessThreshold = averageValue_LessThreshold;
        }

        if(countNum_MoreThreshold == 0)
        {
            averageValue_MoreThreshold = lastaverageValue_MoreThreshold;
        }
        else
        {
            averageValue_MoreThreshold = countValue_MoreThreshold / countNum_MoreThreshold;
            lastaverageValue_MoreThreshold = averageValue_MoreThreshold;
        }

        newThreshold = (int)(averageValue_LessThreshold*ImgConf.white_threshold + averageValue_MoreThreshold*(1.0f-ImgConf.white_threshold));
    }
    while(_abs(newThreshold - lastThreshold) > deltThreshold);//璁剧疆杩唬鏉′欢
    //while(0);//姝ゅ浠呭姣忓抚鍥惧儚杩涜涓�娆¤凯浠�

    return *threshold = _limit(newThreshold,ImgConf.minThres , ImgConf.maxThres);
}

//图像二值化函数
void GetBinarizedImage(uint8_t Threshold)
{
    int16_t r, c;

    for(r = 0; r < IMG_ROW; ++r)
    {
        for(c = 0; c < IMG_COL; ++c)
        {
            if(CAM_POINT_GRAY(c, r) > Threshold)
            {
                CAM_POINT_BINARY_SET(c, r);
            }
            else{
                CAM_POINT_BINARY_RESET(c, r);
            }
        }
    }
}



/***********************杩為�氬煙鐩稿叧鍑芥暟*******************************/
/***********************杩為�氬煙鐩稿叧鍑芥暟*******************************/
/***********************杩為�氬煙鐩稿叧鍑芥暟*******************************/
/*馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞馃憞*/

/**
 * @func		鍦ㄤ竴鍓浘鍍忎腑瀵绘壘杩炵画鍖哄煙 锛堜竴琛屼腑鐨勪竴鏉＄櫧鐐癸級
 * @Author	Wei Zhou
 * @param		{ConDomainNode *}cdm   淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 * @return	0: 瀵绘壘瀹屾垚锛� -1锛氳秴鍑烘暟缁勮〃绀鸿寖鍥�
 */
static int16_t FillRunVectors(ConDomainNode *cdm)
{
    int16_t anyRun  = 0; // 鏍囪鏄惁鏈夊湪涓�琛屼腑鎵惧埌杩為�氬煙
    int16_t pstRun  = 0;
    int16_t penRun  = 0;
    int16_t prowRun = 0;

    cdm->numOfRuns = 0;

    // 浠庢渶鍚庝竴琛屽紑濮�
    for (int16_t r = IMG_ROW - 1; r >= IMG_TOP; r--)
    {
        anyRun = 0;

        if (CDM_POINT_WHITE(0,r)) // 濡傛灉绗竴涓偣鏄櫧鐐癸紝 璁板綍褰撳墠鍖哄煙
        {
            cdm->numOfRuns++;
            cdm->stRun[pstRun++]   = 0; // 鍖哄煙璧峰鐐逛负0
            cdm->rowRun[prowRun++] = r;
            anyRun = 1;
        }

        for (int16_t c = 1; c < IMG_COL; ++c) // 浠庣浜屽垪寮�濮�
        {
            if (CDM_POINT_BLACK(c-1,r) && CDM_POINT_WHITE(c,r)) // 宸﹂粦锛屽綋鐧斤紝璁板綍鏂板尯鍩�
            {
                cdm->numOfRuns++;
                cdm->stRun[pstRun++]   = c;
                cdm->rowRun[prowRun++] = r;
                anyRun = 1;

            }
            else if (CDM_POINT_WHITE(c-1,r) && CDM_POINT_BLACK(c,r)) // 宸︾櫧锛屽綋榛戯紝璁板綍涓婁竴鍖哄煙缁堢偣
            {
                cdm->enRun[penRun++] = c - 1;
            }
            if (cdm->numOfRuns >= MAX_AREA) // 鎺у埗鍖哄煙鏁伴噺
            {
                return 0; // 瓒呭嚭琛ㄧず鑼冨洿
            }
        }
        if (CDM_POINT_WHITE(IMG_COL - 1,r)) // 濡傛灉鏈�鍚庝竴涓偣鏄櫧锛屽己鍒惰褰曞綋鍓嶇偣涓哄尯鍩熺粓鐐�
        {
            cdm->enRun[penRun++] = IMG_COL - 1;
        }
        if (anyRun == 0) // 濡傛灉杩欒娌℃湁浠讳綍鍖哄煙锛屽仠姝㈠悜涓婁竴琛屾悳绱�
        {
            break;
        }
    }
    return 1; // 鏍囪鍜岃褰曞畬鎴�
}

/**
 * @func		鏍囪杩為�氬尯鍩�
 * @Author	Wei Zhou
 * @param 	{ConDomainNode *} cdm   淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 */
static void LabeledConDomain(ConDomainNode *cdm)
{
    int16_t curRowIdx       = IMG_ROW;
    int16_t firstRunOnCur   = 0;
    int16_t firstRunOnPre   = 0;
    int16_t lastRunOnPre    = -1;

    cdm->peq = 0;

    for (int16_t i = 0; i < cdm->numOfRuns; ++i)
    {
        // 濡傛灉鏄琛岀殑绗竴涓猺un锛屽垯鏇存柊涓婁竴琛� [绗竴涓猺un] 鍜� [鏈�鍚庝竴涓猺un] 鐨勫簭鍙�
        if (cdm->rowRun[i] != curRowIdx)
        {
            curRowIdx       = cdm->rowRun[i];   // 鏇存柊琛岀殑搴忓彿
            firstRunOnPre   = firstRunOnCur;
            lastRunOnPre    = i - 1;
            firstRunOnCur   = i;
        }

        // int16_t offset = (CDM_offset * (IMG_ROW-1 - cdm->rowRun[i]) / (IMG_ROW-1 - IMG_TOP));

        if (cdm->enRun[i] - cdm->stRun[i] <= RUN_MIN_LEN) {continue;} // 鍘绘帀闀垮害涓�0鐨勭偣

        // 閬嶅巻涓婁竴琛岀殑鎵�鏈塺un锛屽垽鏂槸鍚︿簬褰撳墠run鏈夐噸鍚堢殑鍖哄煙
        for (int16_t j = firstRunOnPre; j <= lastRunOnPre; j++) // j 鏄笂涓�琛岀殑鍖哄煙锛堜緷娆′粠 BOTTOM 鍒� TOP锛�
        {
            // 鍖哄煙閲嶅悎 涓� 澶勪簬鐩搁偦鐨勪袱琛�
            if (cdm->stRun[i] < IMG_COL - CDM_offset && cdm->enRun[i] > CDM_offset)
            {
                if (cdm->stRun[i] <= cdm->enRun[j] - CDM_offset && cdm->enRun[i] >= cdm->stRun[j] + CDM_offset)
                {
                    cdm->eq_l[cdm->peq  ] = j;      // 淇濆瓨绛変环瀵�
                    cdm->eq_r[cdm->peq++] = i;
                }
            }
            else if (cdm->stRun[i] >= IMG_COL - CDM_offset) // 鑰冭檻鍙宠竟鐣屾儏鍐�
            {
                if (cdm->stRun[i] <= cdm->enRun[j])
                {
                    cdm->eq_l[cdm->peq  ] = j;      // 淇濆瓨绛変环瀵�
                    cdm->eq_r[cdm->peq++] = i;
                }
            }
            else if (cdm->enRun[i] <= CDM_offset)   // 鑰冭檻宸﹁竟鐣屾儏鍐�
            {
                if (cdm->enRun[i] >= cdm->stRun[j])
                {
                    cdm->eq_l[cdm->peq  ] = j;      // 淇濆瓨绛変环瀵�
                    cdm->eq_r[cdm->peq++] = i;
                }
            }
        }
    }
}

//杩為�氬煙绠楁硶鎺у埗閫掑綊鐨勬鏁�
#define MAX_NEXT_TIMES (MAX_AREA-1)
#define MAX_PREV_TIMES (MAX_AREA-1)

static int16_t next_times;
static int16_t prev_times;

/**
 * @func	 	鍚戝悗瀵绘壘绛変环鍖哄煙
 * @Author 	Wei Zhou
 * @param 	{ConDomainNode *} cdm     淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 *             {int16_t}  	begin   	寮�濮嬪鎵炬爣鍙�
 *             {int16_t}			cur     绛変环鏍囧彿
 */
static void addEquival_next(ConDomainNode *cdm, int16_t begin, int16_t cur)
{
    int16_t i;

    if (--next_times <= 0) {return;}
    for (i = begin; i < cdm->peq; ++i)
    {
        if (cdm->eq_l[i] == cur)
        {
            cdm->equival[cdm->eq_r[i]] = 1; // 娣诲姞鍒扮瓑浠疯〃涓�
            if (cdm->eq_r[i] > cdm->lastSign_equival) { cdm->lastSign_equival = cdm->eq_r[i]; }
            addEquival_next(cdm, i + 1, cdm->eq_r[i]); // 瀵绘壘涓嬩竴涓�
        }
        if (cdm->eq_l[i] > cur)
        {
            break;
        }
    }
}

/**
 * @func		鍚戝墠瀵绘壘绛変环鍖哄煙
 * @Author	Wei Zhou
 * @param		{ConDomainNode *} 	cdm     淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 *              {int16_t} 			begin   寮�濮嬪鎵炬爣鍙�
 *              {int16_t}				cur     绛変环鏍囧彿
 */
static void addEquival_prev(ConDomainNode *cdm, int16_t begin, int16_t cur)
{
    int16_t i;

    if (--prev_times <= 0) {
        ;}
    for (i = begin; i >= 0; --i)
    {
        if (cdm->eq_r[i] == cur)
        {
            cdm->equival[cdm->eq_l[i]] = 1; // 娣诲姞鍒扮瓑浠疯〃涓�
            addEquival_prev(cdm, i - 1, cdm->eq_l[i]); // 瀵绘壘涓嬩竴涓�
        }
        if (cdm->eq_r[i] < cur)
        {
            break;
        }
    }
}

/**
 * @func		杩為�氬煙
 * @Author	Wei Zhou
 * @param 	{ConDomainNode *} 	cdm   淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 * @BUG			2020/7/8
 *      		memset(cdm->equival, 0, sizeof(int16_t) * MAX_AREA); 鍒濆鍖栭『搴忎笂绉�   锛燂紵锛�
 *      		淇敼 cdm->equival[mainRun] = 1 鏀逛负 cdm->equival[0] = mainRun
 */
void Connected_Domain(ConDomainNode *cdm, int16_t find_back)
{
    int16_t mainRun = 0; // 涓昏鍖哄煙

    memset(CDM_TEMP_BINARY, 0, sizeof(char) * IMG_ROW * IMG_COL);

    if (FillRunVectors(cdm))    // 鍦ㄤ竴鍓浘鍍忎腑瀵绘壘杩炵画鍖哄煙 锛堜竴琛屼腑鐨勪竴鏉＄櫧鐐癸級
    {
        LabeledConDomain(cdm); // 鏍囪杩為�氬尯鍩�

        // 瀵绘壘涓昏鍖哄煙
        for (int16_t i = 1; i < cdm->peq; ++i)
        {
            if (cdm->rowRun[i] == IMG_ROW - 1)
            {
                if (cdm->enRun[i] - cdm->stRun[i] > cdm->enRun[mainRun] - cdm->stRun[mainRun])
                {
                    mainRun = i;
                }
            }
            else
            {
                break;
            }
        }

        memset(cdm->equival, 0, sizeof(int16_t) * MAX_AREA);

        cdm->lastSign_equival = 0;
        cdm->equival[mainRun] = 1; // 2020/7/8 淇BUG

        next_times = MAX_NEXT_TIMES;
        prev_times = MAX_PREV_TIMES;

        addEquival_next(cdm, 0, mainRun); // 浠� mainRun 寮�濮嬶紝鍚戜笂瀵绘壘
        if (find_back)
        {
        	addEquival_prev(cdm, cdm->peq-1, cdm->lastSign_equival); // 浠巆dm->last_equival寮�濮嬪悜涓嬪鎵�
        }
    }
}

/**
 * @brief		鍥惧儚鍒嗗壊
 * @Author	Wei Zhou
 * @param		{ConDomainNode *} cdm   淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 *          {ELEMENT_SIGN} 		ele   鍏冪礌绫诲瀷
 */
void CDM_Segment(ConDomainNode *cdm)
{
    for (int16_t i = 0; i <= cdm->lastSign_equival; ++i)
    {
        if (cdm->equival[i])
        {
            // 鍥惧儚鍒嗗壊浜屽�煎寲
            for (int16_t c = cdm->stRun[i]; c <= cdm->enRun[i]; ++c)
            {
                CDM_TEMP_POINT_SET(c, cdm->rowRun[i]);
            }
        }
    }
}

/*馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜馃憜*/
/***********************杩為�氬煙鐩稿叧鍑芥暟*******************************/
/***********************杩為�氬煙鐩稿叧鍑芥暟*******************************/
/***********************杩為�氬煙鐩稿叧鍑芥暟*******************************/

/**
 * @description: 涓婚亾鍥惧儚鍒嗗壊锛堝皢宸﹁竟鍓叉帀锛�
 * @Author: Wei Zhou
 * @param {type}
 */
int16 CDM_MainStreet_Segment_LEFT_UP(ConDomainNode *cdm, int16 LEFT, int16 TOP, _POINT_ *bot, _POINT_ *top)
{
    int16 i, r, c, stopc;
    int16 segment_Run = 0;
    float k, b;

    if (top->x > bot->x && top->y < bot->y)
    {
        if (TOP < top->y)
        {
            for (i = 0; i <= cdm->lastSign_equival; i++)
            {
                if (cdm->equival[i])
                {
                    if(cdm->stRun[i] < top->x && cdm->rowRun[i] < top->y)
                    {
                        for(c = cdm->stRun[i] ; c <= cdm->enRun[i]; c++)
                        {
                            CDM_TEMP_POINT_RESET(c, cdm->rowRun[i]);
                        }
                        segment_Run++;
                    }
                }
            }
        }

        k = (float)(top->y - bot->y) / (float)(top->x - bot->x); // 鏂滅巼
        b = top->y - k * top->x;

        for (r = top->y; r <= bot->y; r++)
        {
            stopc = (r - b) / k + 0.5f;
            for (c = LEFT; c <= stopc; c++)
            {
                if (c < 0 || c > IMG_COL - 1) {continue;}
                if (r < 0 || r > IMG_ROW    - 1) {continue;}
                CDM_TEMP_POINT_RESET(c, r);
            }
        }
        return segment_Run;
    }
    return 0;
}

/**
 * @description: 涓婚亾鍥惧儚鍒嗗壊
 * @Author: Wei Zhou
 * @param {type}
 */
int16 CDM_MainStreet_Segment_RIGHT_UP(ConDomainNode *cdm, int16 RIGHT, int16 TOP, _POINT_ *bot, _POINT_ *top)
{
    int16 i, r, c, startc;
    int16 segment_Run = 0;
    float k, b;

    if (top->x < bot->x && top->y < bot->y)
    {
        if (TOP < top->y)
        {
            for (i = 0; i <= cdm->lastSign_equival; i++)
            {
                if (cdm->equival[i])
                {
                    if(cdm->enRun[i] > top->x && cdm->rowRun[i] < top->y)
                    {
                        for(c = cdm->stRun[i] ; c <= cdm->enRun[i]; c++)
                        {
                            CDM_TEMP_POINT_RESET(c, cdm->rowRun[i]);
                        }
                        segment_Run++;
                    }
                }
            }
        }

        k = (float)(top->y - bot->y) / (float)(top->x - bot->x); // 鏂滅巼
        b = top->y - k * top->x;

        for (r = top->y; r <= bot->y; r++)
        {
            startc = (r - b) / k + 0.5f;

            for (c = startc; c <= RIGHT; c++)
            {
                if (c < 0 || c > IMG_COL - 1) {return True;}
                if (r < 0 || r > IMG_ROW    - 1) {return True;}
                CDM_TEMP_POINT_RESET(c, r);
            }
        }
        return segment_Run;
    }
    return 0;
}

/**
 * @description: 鎵句富閬撳浘鍍忓垎鍓茬偣
 * @Author: Wei Zhou
 * @param {type} cdm    {ConDomainNode *} 淇濆瓨杩為�氬煙绠楁硶淇℃伅鐨勭粨鏋勪綋瀵硅薄鎸囬拡
 *               ele    {ELEMENT_SIGN} 鍏冪礌绫诲瀷
 */
#define MAIN_STREET_MIN_LEN     (8)

int16 CDM_MainStreet_Point(ConDomainNode *cdm, MainStreetType mst, _POINT_ *point)
{
    int16 i;
    int16 find_sign;
    _POINT_ temp;

    point->x = 0;
    point->y = 0;

    find_sign = 0;
    temp.y = 0;

    for (i = cdm->lastSign_equival; i > 0; --i)
    {
        if (cdm->equival[i] && cdm->equival[i - 1])
        {
            if (cdm->rowRun[i] == cdm->rowRun[i - 1])
            {
                if (cdm->enRun[i] - cdm->stRun[i] > MAIN_STREET_MIN_LEN && cdm->enRun[i - 1] - cdm->stRun[i - 1] > MAIN_STREET_MIN_LEN)
                {
                    if (mst == MainStreet_RIGHT)
                    {
                        temp.x = cdm->enRun[i - 1];
                        temp.y = cdm->rowRun[i - 1];
                        find_sign = i - 1;
                    }
                    else if (mst == MainStreet_LEFT)
                    {
                        temp.x = cdm->stRun[i];
                        temp.y = cdm->rowRun[i];
                        find_sign = i;
                    }

                    // 濡傛灉涓婃柟涓虹櫧鑹叉垨鑰呬笅鏂逛负榛戣壊锛岃〃鏄庝笉鏄鎵剧殑鍒嗗壊鐐�
                    if (CDM_TEMP_POINT_WHITE(temp.x, temp.y - 1) || CDM_TEMP_POINT_BLACK(temp.x, temp.y + 1))
                    {
                        find_sign = 0;
                        continue;
                    }
                }
            }
        }
    }

    if (find_sign > 0)
    {
        for (i = find_sign; i > 0; --i)
        {
            if(cdm->rowRun[i] - temp.y > 1)
            {
                break;
            }
            if(cdm->enRun[i] - temp.x < 10 && cdm->enRun[i] - cdm->stRun[i] > MAIN_STREET_MIN_LEN)
            {
                temp.x = cdm->enRun[i];
                temp.y = cdm->rowRun[i];
            }
        }

//        if(temp.y >= point->y && temp.y - point->y < 30)
//        {
            point->y = temp.y;
            point->x = temp.x;
            return True;
//        }
    }

    return False;
}

//图像预处理(整合函数)
void ImgPreprocess(void)
{
	ImageCompression();	//鍥惧儚鍘嬬缉
	ImgConf.Threshold = Automatic_Threshold(ImgConf.Threshold, 1, ImgConf.minThres, ImgConf.maxThres);//鑾峰彇闃堝��
	GetBinarizedImage(ImgConf.Threshold);		//鍥惧儚浜屽�煎寲
	Connected_Domain(&cdm, 1);		//杩為�氬煙绠楁硶
	CDM_Segment(&cdm);		//涓婚亾鍒嗗壊

}


