/*
 * image.h
 *
 *  Created on: 2023Äê1ÔÂ14ÈÕ
 *      Author:
 */

#ifndef LIBRARIES_BSP_IMAGE_H_
#define LIBRARIES_BSP_IMAGE_H_
#include "zf_common_headfile.h"
#define ROW 250
#define COLUMN 249

u8 Grayscale8bit_to_bin(u8 image[ROW][COLUMN]);
u8 Bin_to_grayscale8bit(u8 image[ROW][COLUMN]);

#endif /* LIBRARIES_BSP_IMAGE_H_ */
