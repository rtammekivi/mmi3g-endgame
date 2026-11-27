











#ifndef __PSMMSG_H_INCLUDED
#define __PSMMSG_H_INCLUDED

#include <sys/platform.h>
#include <sys/neutrino.h>
#include <inttypes.h>
#include <limits.h>

#define PSMDEV "/dev/psm"
#define PSM_PREFIX_MAX_LENGTH 256

#define PS_OBJREALM_MIN          0x00
#define PS_OBJREALM_DRVR         0x01
#define PS_OBJREALM_SYS          0x02
#define PS_OBJREALM_USER         0x03
#define PS_OBJREALM_MAX          0x3f

#define PS_OBJTYPE_MIN           0x00
#define PS_OBJTYPE_PCI           0x01
#define PS_OBJTYPE_USB           0x02
#define PS_OBJTYPE_IO32          0x03
#define PS_OBJTYPE_ADDR32        0x04
#define PS_OBJTYPE_IO64          0x05
#define PS_OBJTYPE_ADDR64        0x06
#define PS_OBJTYPE_MAX           0x3f


typedef struct _pobjopenmsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  size_t size;
  unsigned flags;
} PObjOpenMsg;


typedef struct _pobjclosemsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  char *handle;
  unsigned flags;
} PObjCloseMsg;


typedef struct _pobjunlinkmsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  unsigned flags;
} PObjUnlinkMsg;


typedef struct _pobjreadmsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  char *handle;
  off_t offset;
  unsigned flags;
  size_t size;
} PObjReadMsg;


typedef struct _pobjwritemsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  char *handle;
  off_t offset;
  unsigned flags;
  size_t size;
} PObjWriteMsg;


typedef struct _pobjloadmsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  char *handle;
  unsigned flags;
  size_t size;
} PObjLoadMsg;


typedef struct _pobjstoremsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  char *handle;
  unsigned flags;
  size_t size;
} PObjStoreMsg;


typedef struct _pobjloadablemsg {
  uint16_t            type;
  uint16_t            zero;
  uint32_t            reserved1;
	ps_objid_t objid;
	uint32_t instance;
  char *handle;
  unsigned flags;
} PObjLoadableMsg;

struct ps_handle {
	char *handle;
	ps_objid_t objid;
	uint32_t instance;
};


typedef struct _pstoreselmsg {
  uint16_t   type;
  uint16_t   zero;
  uint32_t   reserved1;
	int        st_type;
	int        st_instance;
} PStoreSelMsg;


typedef struct _pstorenummsg {
  uint16_t   type;
  uint16_t   zero;
  uint32_t   reserved1;
} PStoreNumMsg;


typedef struct _pstoregetmsg {
  uint16_t   type;
  uint16_t   zero;
  uint32_t   reserved1;
	int number;
} PStoreGetMsg;


typedef struct _pstoredelmsg {
  uint16_t   type;
  uint16_t   zero;
  uint32_t   reserved1;
	int        st_type;
	int        st_instance;
} PStoreDelMsg;


typedef struct _pstoreaddmsg {
  uint16_t   type;
  uint16_t   zero;
  uint32_t   reserved1;
	int        am_first;
	int        st_type;
	int        st_instance;
	char       prefix[PSM_PREFIX_MAX_LENGTH];
	uint32_t   size;
	uint32_t   addr;
	uint32_t   offset;
} PStoreAddMsg;

#define PSM_STORE_TYPE_SHMEM     1
#define PSM_STORE_TYPE_RAM       2
#define PSM_STORE_TYPE_FFS       3
#define PSM_STORE_TYPE_FFS_RAW   4


#define PSM_MSGCODE_BEGIN       0x5000
#define PSM_MSGCODE_OBJOPEN     0x5000
#define PSM_MSGCODE_OBJCLOSE    0x5001
#define PSM_MSGCODE_OBJUNLINK   0x5002
#define PSM_MSGCODE_OBJREAD     0x5003
#define PSM_MSGCODE_OBJWRITE    0x5004
#define PSM_MSGCODE_OBJLOAD     0x5005
#define PSM_MSGCODE_OBJSTORE    0x5006
#define PSM_MSGCODE_OBJLOADABLE 0x5007
#define PSM_MSGCODE_STOREADD    0x5008
#define PSM_MSGCODE_STOREDEL    0x5009
#define PSM_MSGCODE_STORESEL    0x500a
#define PSM_MSGCODE_STORENUM    0x500b
#define PSM_MSGCODE_STOREGET    0x500c
#define PSM_MSGCODE_END         0x50ff

#endif
