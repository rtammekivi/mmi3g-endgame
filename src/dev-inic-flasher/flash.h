#ifndef FLASH_H
#define FLASH_H

typedef struct {
	unsigned char			(*init)(char *options);
	void					(*deinit)(void);
	unsigned char			(*setResetPin)(unsigned char state);
	unsigned char			(*setBootPin)(unsigned char state);
	unsigned char			(*i2cWrite)(unsigned short len, const unsigned char *data);
	unsigned char			(*i2cRead)(unsigned short len, unsigned char *data);
	unsigned char			(*attachInterrupt)(void);
	void					(*detachInterrupt)(void);
	unsigned char			(*waitForInterrupt)(unsigned short ms);
	unsigned char			(*clearInterrupt)(void);
} FLASH_FUNCS;

typedef enum {
	IMAGE_PROGRAM,
	IMAGE_PROGRAM_PART,
	IMAGE_CONFIG,
	IMAGE_CONFIG_PART
} IMAGE_TYPE;

typedef struct IMAGE {
	IMAGE_TYPE				type;
	unsigned				addr;
	unsigned				len;
	unsigned				pos;
	unsigned char			*data;
	void					(*destroy)(struct IMAGE *image);
	struct IMAGE			*next;
} IMAGE;

typedef enum {
	FLASH_IDLE,
	FLASH_ERASE_PROGRAM,
	FLASH_WAIT_PROGRAM,
	FLASH_WRITE_PROGRAM,
	FLASH_ERASE_INFO,
	FLASH_WAIT_INFO,
	FLASH_WRITE_INFO,
	FLASH_DONE,
	FLASH_FAILED
} FLASH_STATE;

typedef struct {
	FLASH_FUNCS				funcs;
	unsigned				addr;
	FLASH_STATE				state;
	unsigned				total;
	unsigned				done;
	double					factor;
	unsigned char			running;
	unsigned char			reserved[3];
	unsigned char			page;
	IMAGE					*program;
	IMAGE					*info;
} FLASH;

int flashInit(FLASH *flash, FLASH_FUNCS *funcs);
void flashDeinit(FLASH *flash);
int flashStart(FLASH *flash);
void flashStop(FLASH *flash);
FLASH_STATE flashProgram(FLASH *flash);
int flashLoad(FLASH *flash, const char *name);
unsigned char flashProgress(FLASH *flash);

#endif
