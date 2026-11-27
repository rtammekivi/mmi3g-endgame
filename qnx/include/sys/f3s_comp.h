

















#ifndef __F3S_COMP_H_INCLUDED
#define __F3S_COMP_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif



#define F3S_COMP_NO_SIG    0x0001
#define F3S_COMP_NO_RAW    0x0002

#define F3S_COMP_TYPE      0x00f0
#define F3S_COMP_FZIP      0x00f0
#define F3S_COMP_FLZO      0x00e0
#define F3S_COMP_FBZ2      0x00d0
#define F3S_COMP_FUCL      0x00c0

#define F3S_FZIP_SIG       "F3S_FZIP"
#define F3S_FLZO_SIG       "F3S_FLZO"
#define F3S_FUCL_SIG       "F3S_FUCL"
#define F3S_FBZ2_SIG       "F3S_FBZ2"
#define F3S_COMP_SIG_SIZE  8



typedef struct f3s_comp_s
{
  _Uint16t status;
  _Uint16t struct_size;
  _Uint16t compress_size;
  _Uint16t normal_size;


}
f3s_comp_t;

#endif
