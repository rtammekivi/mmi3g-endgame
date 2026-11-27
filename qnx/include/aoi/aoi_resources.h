




#ifndef __AOIRESOURCES_H__
#define __AOIRESOURCES_H__

#include <inttypes.h>



#define AOR_TYPE_LONG   		0x00000001
#define AOR_TYPE_LONGLONG 		0x00000002
#define AOR_TYPE_FLOAT			0x00000003


#define AOR_TYPE_STRING			0x00000004




#define AOR_TYPE_RADIO			0x00000005



#define AOR_TYPE_TOGGLE			0x00000006

#define AOR_TYPE_POINTER		0x00000007


#define AOR_TYPE_READABLE		0x10000000
#define AOR_TYPE_WRITABLE		0x20000000


#define AOR_TYPE_ENABLED		0x01000000
#define AOR_TYPE_VISIBLE		0x02000000


typedef struct
{
	char *name;
	char *description;
	void *value;
	void *info;
	int32_t type;
} AOResource_t;




#define AORESOURCEACCESS_VERSION 100
typedef struct
{
	const AOResource_t *(*GetResources)(void *ctx);
	int32_t (*SetResource)(void *ctx,const char *resource,const void *data);
} AOResourceAccess;

#endif
