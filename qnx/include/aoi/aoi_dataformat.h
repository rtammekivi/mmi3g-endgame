






#ifndef __AOIDATAFORMAT_H__
#define __AOIDATAFORMAT_H__

#include <inttypes.h>
#include <aoi/aoi_core.h>

#define MEDIA_TYPE_COMPRESSED 0x80000000


#define MEDIA_TYPE_IMAGE 0x00000001
typedef struct
{
	uint32_t width;
	uint32_t height;
	uint16_t depth;


	int16_t transparent;
	uint8_t pal[256][3];
} AOImageFormat_t;


#define MEDIA_TYPE_VIDEO 0x00000002
typedef struct
{
	uint32_t width;
	uint32_t height;
	uint32_t depth;

	int32_t frame_rate;
	int32_t scale;
	int32_t duration;
} AOVideoFormat_t;


#define MEDIA_TYPE_AUDIO 0x00000004
typedef struct
{
	uint32_t channels;
	uint32_t depth;

	int32_t frame_rate;
	int32_t scale;
	int32_t duration;
} AOAudioFormat_t;

#define MEDIA_TYPE_TEXT 0x00000008


#define MEDIA_TYPE_UNKNOWN 0x00000000


struct AODataFormat
{
	uint32_t mtype;
	uint32_t fourcc;

	union
	{
		AOImageFormat_t image;
		AOAudioFormat_t audio;
		AOVideoFormat_t video;
		int8_t padding[1024];
	} u;
};

#endif
