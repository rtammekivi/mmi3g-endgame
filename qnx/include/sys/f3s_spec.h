

















#ifndef __F3S_SPEC_H_INCLUDED
#define __F3S_SPEC_H_INCLUDED

#ifdef __F3S_SPEC_H_V3_INCLUDED
#error Cannot include old and new flash file system headers
#endif

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif







#define F3S_HEAD_POW2       4
#define F3S_OFFSET_HI_POW2  16
#define F3S_SYS_POW2        2
#define F3S_SYS_ALIGN       4



#define F3S_SIG_STRING  "QSSL_F3S"
#define F3S_SIG_SIZE    strlen(F3S_SIG_STRING)



#define F3S_REV_MAJOR  2
#define F3S_REV_MINOR  1



#define F3S_ROOT_STRING  ""
#define F3S_ROOT_SIZE    (strlen(F3S_ROOT_STRING)+1)



#define F3S_NAME_MAX     0xff
#define F3S_PATH_MAX     0x400

#define F3S_NAME_ALIGN(LENGTH)\
\
  (((LENGTH)+(sizeof(_Uint32t)-1))&~(sizeof(_Uint32t)-1))



#define F3S_UNIT_INDEX   0
#define F3S_BOOT_INDEX   1
#define F3S_ROOT_INDEX   2
#define F3S_FIRST_INDEX  3



#define F3S_FIRST_LOGI  1



#define F3S_BOOT_NO_INDEX  0x0001



#define F3S_UNIT_MASK     0x003f
#define F3S_UNIT_ERASE    0x003f
#define F3S_UNIT_COUNT    0x001f
#define F3S_UNIT_SPARE    0x000f
#define F3S_UNIT_RECLAIM  0x0007
#define F3S_UNIT_READY    0x0003
#define F3S_UNIT_QUEUE    0x0001
#define F3S_UNIT_RETIRE   0x0000
#define F3S_UNIT_NO_LOGI  0x0040
#define F3S_UNIT_NO_ZERO  0x0080



#define F3S_EXT_NO_WRITE  0x0001
#define F3S_EXT_NO_NEXT   0x0002
#define F3S_EXT_NO_SUPER  0x0004
#define F3S_EXT_NO_SPLIT  0x0008
#define F3S_EXT_MASK      0x0070
#define F3S_EXT_FREE      0x0070
#define F3S_EXT_ALLOC     0x0030
#define F3S_EXT_DELETE    0x0010
#define F3S_EXT_BAD       0x0000
#define F3S_EXT_LAST      0x0080
#define F3S_EXT_TYPE      0x0300
#define F3S_EXT_FILE      0x0300
#define F3S_EXT_DIR       0x0200
#define F3S_EXT_SYS       0x0100
#define F3S_EXT_XIP       0x0000
#define F3S_EXT_BASIC     0x0400



#define F3S_DIRENT_NO_STAT  0x0001



#define F3S_STAT_NO_COMP  0x0001







typedef struct f3s_extptr_s
{
  _Uint16t logi_unit;
  _Uint16t index;
}
f3s_extptr_t;



typedef struct f3s_stat_s
{
  _Uint16t status;
  _Uint16t struct_size;
  _Uint32t uid;
  _Uint32t gid;
  _Uint32t mtime;
  _Uint32t ctime;
  _Uint32t mode;
}
f3s_stat_t;



typedef struct f3s_dirent_s
{
  _Uint16t     status;
  _Uint16t     struct_size;
  f3s_extptr_t first;
  _Uint8t      moves;
  _Uint8t      namelen;
  _Uint16t     reserve;


}
f3s_dirent_t;



typedef struct f3s_head_s
{
  _Uint16t status;
  _Uint8t reserve;
  _Uint8t text_offset_hi;
  _Uint16t text_offset_lo;
  _Uint16t text_size;
  f3s_extptr_t next;
  f3s_extptr_t super;
}
f3s_head_t;



typedef struct f3s_unit_s
{
  _Uint16t     status;
  _Uint16t     struct_size;
  _Uint8t      endian;
  _Uint8t      age;
  _Uint16t     logi;
  _Uint16t     unit_pow2;
  _Uint16t     reserve;
  _Uint32t     erase_count;
  f3s_extptr_t boot;
}
f3s_unit_t;



typedef struct f3s_boot_s
{
  _Uint16t     status;
  _Uint16t     struct_size;
  _Uint8t      sig[8];
  _Uint8t      rev_major;
  _Uint8t      rev_minor;
  _Uint16t     unit_index;
  _Uint16t     unit_total;
  _Uint16t     unit_spare;
  _Uint16t     align_pow2;
  _Uint16t     xip_pow2;
  f3s_extptr_t root;
}
f3s_boot_t;

#endif
