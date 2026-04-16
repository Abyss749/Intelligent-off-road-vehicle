#include "encoder.h"


EncoderDataNode EncoderData =
{
	.Encoder = 0,
	.Dir = 0,
	.Speed = 0,
	.speed = 0,
	.EncoderSum=0,
	.Roll=0,
};

void EncoderInit(void)
{
    encoder_quad_init(ENCODER_TIM,ENCODER_APin,ENCODER_BPin);   //配置为正交解码
}

void EncoderDataGet(void)
{
    EncoderData.Encoder=encoder_get_count(ENCODER_TIM);
	EncoderData.EncoderSum += EncoderData.Encoder;
	if (EncoderData.EncoderSum >= PULSE)
	{
		EncoderData.EncoderSum -= PULSE;
		EncoderData.Roll++;
	}
	if (EncoderData.EncoderSum <= -PULSE)
	{
		EncoderData.EncoderSum += PULSE;
		EncoderData.Roll--;
	}
    encoder_clear_count(ENCODER_TIM);
}

