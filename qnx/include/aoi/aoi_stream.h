#ifndef __AOSTREAM_H__
#define __AOSTREAM_H__

#include <aoi/aoi_core.h>
#include <aoi/aoi_dataformat.h>

struct AOStreamer;
typedef struct AOStreamer AOStreamer;

struct AOIStream
{
	const char *filespec;
	const AOStreamer *streamer;
	const AOICtrl_t *ctrl;
	void *ctx;
};

#define AOSTREAMER_VERSION 100





struct AOStreamer
{

	AOIStream_t *(*Open)(const char *name,const char *mode);


	int32_t (*Close)(AOIStream_t *sobj);




	int64_t (*Sniff)(void *ctx,void *buf,int64_t num);


	int64_t (*Read)(void *ctx,void *buf,int64_t num);


	int64_t (*Write)(void *ctx,const void *buf,int64_t num);



	int64_t (*Seek)(void *ctx,int64_t offset,int32_t whence);


	int64_t (*Tell)(void *ctx);


	int64_t (*Length)(void *ctx);




	int32_t (*SideInfo)(void *ctx,char **sinfo,int32_t *slen);
};

#endif
