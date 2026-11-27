


















#ifndef __CAM_DEVICE_H_INCLUDED
#define __CAM_DEVICE_H_INCLUDED

#include <_pack64.h>

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

__BEGIN_DECLS

#define D_DIR_ACC       0x00
#define D_SEQ_ACC       0x01
#define D_PRINTER       0x02
#define D_PROCESSOR     0x03
#define D_WORM          0x04
#define D_READ_ONLY     0x05
#define D_SCANNER       0x06
#define D_OPTICAL       0x07
#define D_MEDIA_CHG     0x08
#define D_COMM          0x09
#define D_UNKNOWN       0x1F
#define D_MASK          0x1F

typedef struct cam_devinfo {
    unsigned int           num_sctrs;
    unsigned int           cylinders;
    unsigned int           heads;
    unsigned int           tracks;
    unsigned int           sctr_size;
    unsigned int           flags;
    unsigned int      	   media_changes;
    unsigned int           type;
	unsigned int           rsvd[16];
} cam_devinfo_t;


#define DEV_RDONLY      0x0001
#define DEV_NO_MEDIA    0x0002
#define DEV_REMOVABLE   0x0004
#define DEV_RESERVED    0x0008
#define DEV_CDB_10      0x0010
#define DEV_ATAPI       0x0020
#define DEV_RAW         0x0040
#define DEV_BOUNCE		0x0080
#define DEV_LOCKED		0x0100
#define DEV_BMSTR		0x0200

__END_DECLS

#include <_packpop.h>

#endif
