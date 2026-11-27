



















#ifndef __STARTUP_H_INCLUDED
#define __STARTUP_H_INCLUDED

#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif

#include _NTO_HDR_(_pack64.h)









struct startup_header {
	unsigned long	signature;
	unsigned short	version;
	unsigned char	flags1;
	unsigned char	flags2;
	unsigned short	header_size;
	unsigned short	machine;
	unsigned long	startup_vaddr;

	unsigned long	paddr_bias;


	unsigned long	image_paddr;
	unsigned long	ram_paddr;

	unsigned long	ram_size;


	unsigned long	startup_size;
	unsigned long	stored_size;
	unsigned long	imagefs_paddr;
	unsigned long	imagefs_size;
	unsigned short	preboot_size;
	unsigned short	zero0;
	unsigned long	zero[3];
	unsigned long	info[48];
};


#define STARTUP_HDR_FLAGS1_VIRTUAL			0x01
#define STARTUP_HDR_FLAGS1_BIGENDIAN		0x02
#define STARTUP_HDR_FLAGS1_COMPRESS_MASK	0x1c
#define STARTUP_HDR_FLAGS1_COMPRESS_SHIFT	0x02
#define STARTUP_HDR_FLAGS1_COMPRESS_NONE	0x00
#define STARTUP_HDR_FLAGS1_COMPRESS_ZLIB	0x04
#define STARTUP_HDR_FLAGS1_COMPRESS_LZO		0x08
#define STARTUP_HDR_FLAGS1_COMPRESS_UCL		0x0c


#define STARTUP_HDR_SIGNATURE			0x00ff7eeb
#define STARTUP_HDR_VERSION				1







































































































































































enum startup_info_types {
	STARTUP_INFO_SKIP = 0,
	STARTUP_INFO_MEM,
	STARTUP_INFO_DISK,
	STARTUP_INFO_TIME,
	STARTUP_INFO_BOX
};

struct startup_info_hdr {
	unsigned short		type;
	unsigned short		size;
};

struct startup_info_skip {
	struct startup_info_hdr	hdr;
};

struct startup_info_mem {
	struct startup_info_hdr	hdr;
	unsigned long			addr;
	unsigned long			size;
};






struct startup_info_mem_extended {
	struct startup_info_mem	mem;
	unsigned long			addr_hi;
	unsigned long			size_hi;
};

struct startup_info_disk {
	struct startup_info_hdr	hdr;
	unsigned char			drive;
	unsigned char			zero;
	unsigned short			heads;
	unsigned short			cylinders;
	unsigned short			sectors;
	unsigned long			blocks;
};

struct startup_info_time {
	struct startup_info_hdr	hdr;
	unsigned long			time;
};

struct startup_info_box {
	struct startup_info_hdr	hdr;
	unsigned char			boxtype;
	unsigned char			bustype;
	unsigned char			spare[2];
};

struct bootargs_entry {
	unsigned char			 size_lo;
	unsigned char			 size_hi;
	char					 argc;
	char					 envc;
	unsigned long			 shdr_addr;
	char					 args[1];
};


#if defined(__LITTLEENDIAN__) || defined(__X86__)
   #define __SC(ch,pos)		((_Uint64t)(ch)<<((pos)*8))
#else
   #define __SC(ch,pos)		((_Uint64t)(ch)<<((7-(pos))*8))
#endif
#define __STACK_SIG (__SC('d',0)+__SC('d',1)+__SC('p',2)+__SC('v',3) \
					+__SC('b',4)+__SC('s',5)+__SC('k',6)+__SC('r',7))

struct startup_trailer {
	unsigned long			cksum;
};

#include _NTO_HDR_(_packpop.h)

#endif


