#ifndef STARTUP_INFO_H
#define STARTUP_INFO_H

#define STARTUP_INFO_CLOCK_OLD 0x0101
#define STARTUP_INFO_IFS_TAG 0x8000
#define STARTUP_INFO_CLOCK 0x8002
#define STARTUP_INFO_BOARD 0x8003
#define STARTUP_INFO_FLASH 0x8004

struct record_header {
	unsigned short type;
	unsigned short size;
};

struct flash_chip {
	unsigned long start;
	unsigned long size;
};

union startup_record {
	struct record_header hdr;
	struct {
		struct record_header hdr;
		unsigned tag;
	} tag;
	struct {
		struct record_header hdr;
		unsigned peripheral;
		unsigned core;
	} clock;
	struct {
		struct record_header hdr;
		unsigned short type;
		unsigned char revision;
	} board;
	struct {
		struct record_header hdr;
		struct flash_chip chips[1];
	} flash;
};

#endif
