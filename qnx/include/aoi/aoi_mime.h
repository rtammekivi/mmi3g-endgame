




#ifndef __AOIMIME_H__
#define __AOIMIME_H__

#include <inttypes.h>


#define AOMIMEINFO_VERSION 100
typedef struct
{
	char *mimetype;
	char *extensions;
	char *description;
} AOMimeInfo_t;

#endif
