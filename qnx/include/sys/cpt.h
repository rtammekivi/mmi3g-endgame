#ifndef _CPT_H_INCLUDED
#define _CPT_H_INCLUDED

#ifndef __TYPES_H_INCLUDED
#include <sys/types.h>
#endif





#define CAM_REQ_INPROG          0x00
#define CAM_REQ_CMP             0x01
#define CAM_REQ_ABORTED         0x02
#define CAM_UA_ABORT            0x03
#define CAM_REQ_CMP_ERR         0x04
#define CAM_BUSY                0x05
#define CAM_REQ_INVALID         0x06
#define CAM_PATH_INVALID        0x07
#define CAM_DEV_NOT_THERE       0x08
#define CAM_UA_TERMIO           0x09
#define CAM_SEL_TIMEOUT         0x0A
#define CAM_CMD_TIMEOUT         0x0B
#define CAM_MSG_REJECT_REC      0x0D
#define CAM_SCSI_BUS_RESET      0x0E
#define CAM_UNCOR_PARITY        0x0F
#define CAM_AUTOSENSE_FAIL      0x10
#define CAM_NO_HBA              0x11
#define CAM_DATA_RUN_ERR        0x12
#define CAM_UNEXP_BUSFREE       0x13
#define CAM_SEQUENCE_FAIL       0x14
#define CAM_CCB_LEN_ERR         0x15
#define CAM_PROVIDE_FAIL        0x16
#define CAM_BDR_SENT            0x17
#define CAM_REQ_TERMIO          0x18

#define CAM_LUN_INVALID         0x38
#define CAM_TID_INVALID         0x39
#define CAM_FUNC_NOTAVAIL       0x3A
#define CAM_NO_NEXUS            0x3B
#define CAM_IID_INVALID         0x3C
#define CAM_CDB_RECVD           0x3E
#define CAM_SCSI_BUSY           0x3F

#define CAM_SIM_QFRZN           0x40
#define CAM_AUTOSNS_VALID       0x80

#define CAM_STATUS_MASK         0x3F





#define CAM_DIR_RESV       0x00000000
#define CAM_SCATTER_VALID  0x00000010
#define CAM_DIS_AUTOSENSE  0x00000020
#define CAM_DIR_IN         0x00000040
#define CAM_DIR_OUT        0x00000080
#define CAM_DIR_NONE       0x000000C0
#define CAM_DIS_SYNC       0x00002000
#define CAM_INITIATE_SYNC  0x00004000
#define CAM_DIS_DISCONNECT 0x00008000
#define CAM_DATA_PHYS      0x00200000
#define CAM_DIS_AUTOSRP    0x01000000
#define CAM_DIS_AUTODISC   0x02000000
#define CAM_MSGB_VALID     0x20000000
#define CAM_STATUS_VALID   0x40000000
#define CAM_DATAB_VALID    0x80000000







#define CAM_TIME_DEFAULT        0x00000000
#define CAM_TIME_INFINITY       0xFFFFFFFF

typedef struct cam_pass_thru
{
	ulong_t		cam_flags;
	uchar_t		cam_path_id;
	uchar_t		cam_target_id;
	uchar_t		cam_target_lun;
	uchar_t		cam_status;

	uchar_t		cam_scsi_status;
	uchar_t		filler1[2];

    uchar_t		cam_sense_resid;
    ulong_t		cam_resid;

	ulong_t		cam_timeout;

	uchar_t		cam_sense_len;
	uchar_t		cam_cdb_len;
	ushort_t	cam_sglist_cnt;

	ulong_t		cam_sense_ptr;
	ulong_t		cam_data_ptr;


	ulong_t		cam_dxfer_len;
	uchar_t		cam_cdb[16];
} CAM_PASS_THRU;

#ifndef _CAM_SG_ELEM_DEFINED
#define _CAM_SG_ELEM_DEFINED

typedef struct sg_elem
{
    paddr_t cam_sg_address;
    u_long cam_sg_count;
} SG_ELEM;
#endif

#endif
