
















#ifndef __DCMD_CAM_H_INCLUDED
#define __DCMD_CAM_H_INCLUDED

#ifndef _DEVCTL_H_INCLUDED
 #include <devctl.h>
#endif

#ifndef _CDROM_H_INCLUDED
 #include <sys/cdrom.h>
#endif

#ifndef _RAID_H_INCLUDED
 #include <sys/raid.h>
#endif

#ifndef __CAM_DEVICE_H_INCLUDED
 #include <sys/cam_device.h>
#endif

#ifndef _CPT_H_INCLUDED
 #include <sys/cpt.h>
#endif

#include <_pack64.h>

typedef struct media_removable {
	int		prevent;
} MEDIA_REMOVABLE;




#define DCMD_CAM_DEVINFO			__DIOF(_DCMD_CAM,    0, struct cam_devinfo)
#define DCMD_CAM_EJECT_MEDIA		__DION(_DCMD_CAM,    1)
#define DCMD_CAM_LOAD_MEDIA			__DION(_DCMD_CAM,    2)
#define DCMD_CAM_RESERVE_UNIT		__DION(_DCMD_CAM,    3)
#define DCMD_CAM_RELEASE_UNIT		__DION(_DCMD_CAM,    4)
#define DCMD_CAM_MEDIA_REMOVABLE	__DIOT(_DCMD_CAM,    5, struct media_removable)
#define DCMD_CAM_SCAN_BUS			__DION(_DCMD_CAM,    6)
#define DCMD_CAM_PASS_THRU			__DIOTF(_DCMD_CAM,   7, struct cam_pass_thru)
#define DCMD_CAM_VERIFY_MEDIA		__DION(_DCMD_CAM,    8)





#define DCMD_CAM_REASSIGN			__DIOT(_DCMD_CAM,    25)




#define DCMD_CAM_CDROMPAUSE         __DION(_DCMD_CAM,  50)
#define DCMD_CAM_CDROMRESUME        __DION(_DCMD_CAM,  51)
#define DCMD_CAM_CDROMPLAYMSF       __DIOT(_DCMD_CAM,  52, struct _cdrom_playmsf)
#define DCMD_CAM_CDROMPLAYTRKIND    __DIOT(_DCMD_CAM,  53, struct _cdrom_playti)
#define DCMD_CAM_CDROMREADTOC       __DIOTF(_DCMD_CAM, 54, struct _cdrom_read_toc)
#define DCMD_CAM_CDROMLASTSESSION   __DIOTF(_DCMD_CAM,  55, struct _cdrom_read_toc)
#define DCMD_CAM_CDROMSTOP          __DION(_DCMD_CAM,  56)
#define DCMD_CAM_CDROMSTART         __DION(_DCMD_CAM,  57)
#define DCMD_CAM_CDROMREADVOL       __DIOF(_DCMD_CAM,  58, struct _cdrom_volume)
#define DCMD_CAM_CDROMSETVOL        __DIOT(_DCMD_CAM,  59, struct _cdrom_volume)
#define DCMD_CAM_CDROMSUBCHNL       __DIOTF(_DCMD_CAM, 60, union _cdrom_subch_data)
#define DCMD_CAM_CDROMREAD          __DIOTF(_DCMD_CAM, 61, struct _cdrom_raw_read)
#define DCMD_CAM_CDROM_SET_PARAM    __DIOT(_DCMD_CAM,  62, struct _cdrom_param)
#define DCMD_CAM_CDROM_EXCHANGE    __DIOT(_DCMD_CAM,  63, struct _cdrom_exchange)
#define DCMD_CAM_CDROM_MECHANISM_STATUS __DIOTF(_DCMD_CAM, 64, struct _cdrom_mechanism_status)





#define DCMD_CAM_TAPE_REWIND       __DION(_DCMD_CAM, 75)
#define DCMD_CAM_TAPE_RETENSION    __DION(_DCMD_CAM, 76)
#define DCMD_CAM_TAPE_SPACE        __DIOT(_DCMD_CAM, 77, struct _tape_space)
#define DCMD_CAM_TAPE_WRITEFM      __DIOT(_DCMD_CAM, 78, struct _tape_writefm)
#define DCMD_CAM_TAPE_LOCATE       __DIOT(_DCMD_CAM, 79, struct _tape_locate)
#define DCMD_CAM_TAPE_POSITION     __DIOF(_DCMD_CAM, 80, struct _tape_position)
























#define DCMD_CAM_RAID_REBUILD			__DIOT(_DCMD_CAM,   225, int)
#define DCMD_CAM_RAID_STOP_REBUILD		__DIOT(_DCMD_CAM,   226, int)
#define DCMD_CAM_RAID_CREATE_ARRAY		__DIOT(_DCMD_CAM,   227, struct raid_conf)
#define DCMD_CAM_RAID_DELETE_ARRAY		__DION(_DCMD_CAM,   228)
#define DCMD_CAM_RAID_ARRAY_STATUS		__DIOF(_DCMD_CAM,   229, struct _raid_status)
#define DCMD_CAM_RAID_ARRAY_INFO		__DIOF(_DCMD_CAM,	230, struct _raid_array_info)
#define DCMD_CAM_RAID_AVAIL_DISKS		__DIOF(_DCMD_CAM,	231, struct _raid_disk)
#define DCMD_CAM_RAID_IDLE				__DION(_DCMD_CAM,	232)
#define DCMD_CAM_RAID_START				__DION(_DCMD_CAM,	233)
#define DCMD_CAM_RAID_RESCAN			__DIOT(_DCMD_CAM,	234, int)

#include <_packpop.h>

#endif
