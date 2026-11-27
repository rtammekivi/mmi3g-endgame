















#ifndef _CDROM_H_INCLUDED
#define _CDROM_H_INCLUDED

#include <_pack64.h>

typedef union _cdrom_absaddr {
    struct {
        unsigned char   reserved1;
        unsigned char   minute;
        unsigned char   second;
        unsigned char   frame;
    }					msf;
    unsigned long       lba;
} cdrom_absaddr_t;

typedef struct _cdrom_playmsf {
    unsigned char       start_minute;
    unsigned char       start_second;
    unsigned char       start_frame;
    unsigned char       end_minute;
    unsigned char       end_second;
    unsigned char       end_frame;
} cdrom_playmsf_t;

typedef struct _cdrom_playti {
    unsigned char       start_track;
    unsigned char       start_index;
    unsigned char       end_track;
    unsigned char       end_index;
} cdrom_playti_t;

#define CDROM_ADR_NOT_SUPPLIED      0x00
#define CDROM_ADR_CURRENT_POSITION  0x01
#define CDROM_ADR_MEDIA_CATALOGUE   0x02
#define CDROM_ADR_ISRC              0x03

#define CDROM_CTRL_AUDIO_PREEMPHASIS    0x01
#define CDROM_CTRL_COPY_PERMITTED       0x02
#define CDROM_CTRL_DATA_TRACK           0x04
#define CDROM_CTRL_FOUR_CHANNEL         0x08

#define CDROM_MAX_TRACKS    100

typedef struct _cdrom_tocentry {
    unsigned char       reserved1;
    unsigned char       control_adr;
    unsigned char       track_number;
	unsigned char       reserved2;
    cdrom_absaddr_t     addr;
} cdrom_tocentry_t;

typedef struct _cdrom_read_toc {
    unsigned short      length;
    unsigned char       first_track;
    unsigned char       last_track;
    cdrom_tocentry_t    toc_entry[CDROM_MAX_TRACKS];
} cdrom_read_toc_t;

typedef struct _cdrom_read_multisession {
    unsigned short      length;
    unsigned char       first_session;
    unsigned char       last_session;
    cdrom_tocentry_t    ms_entry;
} cdrom_read_multisession_t;

#define CDROM_LBA           0x01
#define CDROM_MSF           0x02

#define CDROM_DATA_TRACK    0x04

#define CDROM_LEADOUT       0xAA

#define CDROM_SUBCH_DATA                0x00
#define CDROM_SUBCH_CURRENT_POSITION    0x01
#define CDROM_SUBCH_MEDIA_CATALOG       0x02
#define CDROM_SUBCH_ISRC                0x03

typedef struct _cdrom_read_sub_channel {
    unsigned char    data_format;
    unsigned char    track_number;
} cdrom_read_subch_t;




#define CDROM_AUDIO_INVALID     0x00
#define CDROM_AUDIO_PLAY        0x11
#define CDROM_AUDIO_PAUSED      0x12
#define CDROM_AUDIO_COMPLETED   0x13
#define CDROM_AUDIO_ERROR       0x14
#define CDROM_AUDIO_NO_STATUS   0x15

typedef struct _sub_channel_header {
    unsigned char   reserved;
    unsigned char   audio_status;
    unsigned short  data_length;
} subch_header_t;

typedef struct _sub_channel_current_position {
    subch_header_t          header;
    unsigned char           data_format;
    unsigned char           control_adr;
    unsigned char           track_number;
    unsigned char           index_number;
    cdrom_absaddr_t         addr;
} subch_current_position_t;

typedef struct _sub_channel_media_catalog {
    subch_header_t          header;
    unsigned char           data_format;
    unsigned char           reserved1;
    unsigned char           reserved2;
    unsigned char           reserved3;
    unsigned char           reserved4       :7,
                            mcval           :1;
    unsigned char           media_catalog[15];
} subch_media_catalog_t;

typedef struct _sub_channel_track_isrc {
    subch_header_t          header;
    unsigned char           data_format;
    unsigned char           track_number;
    unsigned char           reserved2;
    unsigned char           reserved3;
    unsigned char           reserved4       :7,
                            tcval           :1;
    unsigned char           isrc[15];
} subch_track_isrc_t;

typedef union _cdrom_subch_data {
	cdrom_read_subch_t			subch_command;
    subch_current_position_t    current_position;
    subch_media_catalog_t       media_catalog;
    subch_track_isrc_t          track_isrc;
} cdrom_subch_data_t;

typedef struct _cdrom_volume {
	unsigned char     volume[4];
} cdrom_volume_t;

typedef struct _cdrom_speed {
	unsigned short       speed;
} cdrom_speed_t;



















#define CDROM_SYNC_SIZE         12
#define CDROM_HEADER_SIZE        4
#define CDROM_SUBHEADER_SIZE     8
#define CDROM_EDC_SIZE           4
#define CDROM_ECC_SIZE         276
#define CDROM_ZERO_SIZE          8
#define CDROM_SPARE_SIZE         4

#define CDROM_CDDA_FRAME_SIZE			2352
#define CDROM_YELLOW_MODE2_FRAME_SIZE	2352
#define CDROM_XA_FORM2_FRAME_SIZE		2352
#define CDROM_RAW_FRAME_SIZE			2352
#define CDROM_COOKED_FRAME_SIZE			2048

#define CDROM_EST_CDDA			0x00
#define CDROM_EST_YELLOW_MODE2	0x02
#define CDROM_EST_XA_FORM2		0x04
typedef struct _cdrom_raw_read {
    unsigned long        lba;
    unsigned long        nsectors;
    unsigned long        est;
} cdrom_raw_read_t;

#define MSF_S_DFLT		0x3C
#define MSF_F_DFLT		0x4B
typedef struct _cdrom_param {
    unsigned char       multiplier;
    unsigned short      msf_s;
    unsigned short      msf_f;
} cdrom_param_t;


#define CDROM_ADR(_x)                   (((_x) >> 4) & 0xf)
#define CDROM_CONTROL(_x)               ((_x) & 0xf)

#define MSF2LBA(_min, _sec, _frame)     ((_min * 60 + _sec) * 75 + _frame - 150)
#define LBA2MIN(_lba)                   (((_lba + 150) / 75) / 60)
#define LBA2SEC(_lba)                   (((_lba + 150) / 75) % 60)
#define LBA2FRAME(_lba)                 ((_lba + 150) % 75)

#define CDROM_EXCHANGE_EJECT        0x0
#define CDROM_EXCHANGE_RELOAD       0x1
#define CDROM_EXCHANGE_UNLOAD       0x2
#define CDROM_EXCHANGE_LOAD         0x3
#define CDROM_EXCHANGE_INITIALIZE   0xf
typedef struct _cdrom_exchange {
	unsigned long	operation;
	unsigned long	slot;
	unsigned long	rsvd;
} cdrom_exchange_t;

#define CDROM_MAX_SLOTS		255
#define CDROM_MSH_CHANGER_READY			(0x0 << 5)
#define CDROM_MSH_CHANGER_LOADING		(0x1 << 5)
#define CDROM_MSH_CHANGER_UNLOADING		(0x2 << 5)
#define CDROM_MSH_CHANGER_INITIALIZING	(0x3 << 5)
#define CDROM_MSH_MECHANISM_IDLE		(0x0 << 5)
#define CDROM_MSH_MECHANISM_AUDIO		(0x1 << 5)
#define CDROM_MSH_MECHANISM_AUDIO_SCAN	(0x2 << 5)
#define CDROM_MSH_MECHANISM_HOST		(0x3 << 5)
#define CDROM_MSH_MECHANISM_UNKNOWN		(0x7 << 5)
typedef struct _cdrom_mechanism_status_header {
    unsigned char       changer_state_slot;
    unsigned char       mech_state;
    unsigned char       current_lba[3];
    unsigned char       num_slots_avail;
    unsigned short      slot_table_len;
} cdrom_mechanism_status_header_t;

#define CDROM_STR_DISC_PRESENT  0x80
#define CDROM_STR_DISC_CHANGED  0x01
typedef struct _cdrom_slot_table_response {
    unsigned char       flags;
    unsigned char       rsvd[3];
} cdrom_slot_table_response_t;

typedef struct _cdrom_mechanism_status {
	cdrom_mechanism_status_header_t   hdr;
	cdrom_slot_table_response_t       str[CDROM_MAX_SLOTS];
} cdrom_mechanism_status_t;

#include <_packpop.h>

#endif
