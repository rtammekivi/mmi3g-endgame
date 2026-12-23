#include <stdint.h>
#include <sys/types.h>
#include <sys/dcmd_chr.h>
#include <sys/neutrino.h>
#include <hw/inout.h>
#include <hw/pci.h>
#include "../PSSBSSProcess/io-char/iochar.h"

enum {
	REG_RX = 0,
	REG_TX = 0,
	REG_DLL = 0,
	REG_IE = 1,
	REG_DLH = 1,
	REG_II = 2,
	REG_LC = 3,
	REG_MC = 4,
	REG_LS = 5,
	REG_MS = 6,
	REG_ID = 7,
	REG_FIFO32 = 16,
	REG_FIFO32_COUNT = 24,
	REG_COUNT = 25
};

struct divisor {
	uint16_t mul;
	uint16_t div;
};

struct last_br {
	int baud;
	struct divisor div;
	int count;
};

struct dbg_ring {
	int size;
	uint32_t *buf;
	int head;
	int tail;
};

typedef struct dev_8250 {
	TTYDEV tty;
	struct dev_8250 *next;
	int intr;
	unsigned clk;
	unsigned div;
	uint8_t rx_trigger;
	uint8_t tx_fifo;
	uint8_t r352;
	uint8_t rx_timeout;
	int fifo_counter;
	int access32;
	int rx_fifo_size;
	int tx_fifo_size;
	struct last_br last_br[8];
	int clocal;
	int dbg_enable;
	struct dbg_ring **dbg_ring;
	volatile uint8_t *port[REG_COUNT];
} DEV8250;

struct intr_list {
	struct intr_list *next;
	DEV8250 *device;
	int iid;
};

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
	uint8_t status;
	unsigned flags;
};

#define PORT(reg) ((uintptr_t)port[reg])
#define LOG(sev, ...) slogf(_SLOG_SETCODE(20002, 0x712 + (sev)), sev, ## __VA_ARGS__)

extern char *progname __asm__("d_08053b30");
extern uint64_t start_cycles __asm__("d_08053b88");
extern uint64_t cycles_per_sec __asm__("d_08053b98");
extern uint16_t pci_vendor __asm__("d_08053b90");
extern uint16_t pci_device __asm__("d_08053c9a");
extern uint16_t pci_index __asm__("d_08053c98");
extern struct intr_list *intr_lists __asm__("d_08053c94");

extern uint8_t fpga_reg(volatile uint8_t *port, uint8_t reg);
extern char *fpga_info(volatile uint8_t *port);
extern char *fpga_version(volatile uint8_t *port);
extern const struct fpga_type *fpga_type(volatile uint8_t *port, unsigned major, unsigned minor);
extern void set_port(volatile uint8_t *port, unsigned mask, unsigned data);
extern int dbg_get(DEV8250 *dev, uint32_t *val);
extern void *dbg_thread(void *arg);
extern const char *qnx_info_get(const char *name);
extern void *_smalloc(size_t size) __asm__("FUN_08050540");
extern int create_device(TTYINIT *dip, unsigned unit, int rx_timeout, int dbg);
extern int options(int argc, char *argv[]);
extern void *query_default_device(TTYINIT *dip, void *link);
extern const struct sigevent *ser_intr(void *area, int id);
extern int ser_ls(DEV8250 *dev, uint8_t lsr);
extern void ser_stty(DEV8250 *dev);
extern void set_defaults(TTYINIT *dip);
extern void stackdump_init(const int *sigs);
extern int tto_clients(TTYDEV *dev);
extern uint64_t uptime_ms(void);
