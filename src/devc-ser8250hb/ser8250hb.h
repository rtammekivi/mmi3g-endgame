#include <stdint.h>

struct dbg_ring {
	int size;
	uint32_t *buf;
	int head;
	int tail;
};

struct dbg_info {
	int r00[3];
	int enable;
	struct dbg_ring **ring;
};

typedef struct dev_8250 {
	char r000[0x34];
	unsigned clk;
	unsigned div;
	char r03c[0x3bc - 0x3c];
	struct dbg_info dbg;
} DEV8250;

struct fpga_id {
	uint8_t mod;
	uint8_t ver[3];
	unsigned day:8;
	unsigned month:8;
	unsigned year:8;
	unsigned rsvd:8;
};

struct fpga_type {
	struct fpga_id id;
	int status;
	int flags;
};

extern uint8_t fpga_reg(volatile uint8_t *port, uint8_t reg);
extern char *fpga_info(volatile uint8_t *port);
extern int dbg_get(DEV8250 *dev, uint32_t *val) __asm__("FUN_08042a20");
extern const char *qnx_info_get(const char *name) __asm__("FUN_08044700");
