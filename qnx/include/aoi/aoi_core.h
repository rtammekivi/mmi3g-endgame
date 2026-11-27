#ifndef __AOI_CORE_H__
#define __AOI_CORE_H__

#include <inttypes.h>


struct AOICtrl;
typedef struct AOICtrl AOICtrl_t;
struct AOIStream;
typedef struct AOIStream AOIStream_t;
struct AODataFormat;
typedef struct AODataFormat AODataFormat_t;

#include <aoi/aoi_interfaces.h>

typedef struct
{
	char *name;
	int32_t version;
	void *interface;
} AOInterface_t;


const AOICtrl_t *AoAdd(const char *dll);
const AOICtrl_t *AoAddStatic(AOInterface_t *interfaces);
int32_t AoAddDirectory(const char *path,const char *pattern);
int32_t AoRemove(const AOICtrl_t *ctrl);
int32_t AoHold(const AOICtrl_t *cctrl);
int32_t AoRelease(const AOICtrl_t *ctrl);
AOInterface_t *AoGetAOInterface(const AOICtrl_t *ctrl, const int32_t nth);
void *AoGetInterface(const AOICtrl_t *ctrl,const char *ifname,const int32_t minver,const int32_t nth);
const AOICtrl_t *AoIterate(const char *iname,const int32_t version,int32_t * const cookie);
const AOICtrl_t *AoIterateHoldGet(const char *iname,const int32_t version,int32_t *cookie,void **iface);
const AOICtrl_t *AoFindName(const char *name,const char *oiface,int32_t version);
int32_t AoAddUnloadSignal(int sig);


const AOICtrl_t *AoFindMime(const char *mimetype,int32_t *rating,const char *oiface,int32_t version);
const AOICtrl_t *AoFindExt(const char *ext,int32_t *rating,const char *oiface,int32_t version);
const AOICtrl_t *AoFindStreams(AOIStream_t *stream,int32_t *rating,const char *oiface,int32_t version);
const AOICtrl_t *AoFindFormats(const AODataFormat_t *fmt,int32_t *rating,const char *oiface,int32_t version);
AOIStream_t *AoOpenFilespec(const char *fspec,const char *mode);

#endif
