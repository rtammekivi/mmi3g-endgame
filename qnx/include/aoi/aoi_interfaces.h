






#ifndef __AOINTERFACES_H__
#define __AOINTERFACES_H__

#include <inttypes.h>
#include <aoi/aoi_core.h>

#define AODECONSTRUCTOR_VERSION 100




typedef struct
{
	void *(*Create)(const AOICtrl_t *interfaces);
	int32_t (*Destroy)(void *ctx);
} AODeConstructor;

#define AOSTREAMINSPECTOR_VERSION 100




typedef struct
{
	int32_t (*RateStream)(AOIStream_t *stream);
} AOStreamInspector;

#define AOFORMATINSPECTOR_VERSION 100




typedef struct
{
	int32_t (*RateFormat)(const AODataFormat_t *fmt);
} AOFormatInspector;


#define AOEXTINSPECTOR_VERSION 100






typedef struct
{
	int32_t (*RateExtension)(const char *ext);
} AOExtInspector;


#define AOMIMETYPEINSPECTOR_VERSION 100




typedef struct
{
	int32_t (*RateMimetype)(const char *mimetype);
} AOMimetypeInspector;

#endif
