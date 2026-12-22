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

typedef struct IMAGE {
	unsigned				type;
	unsigned				addr;
	unsigned				len;
	unsigned				pos;
	unsigned char			*data;
	void					(*destroy)(struct IMAGE *image);
	struct IMAGE			*next;
} IMAGE;

typedef struct {
	FLASH_FUNCS				funcs;
	unsigned				page;
	int						state;
	unsigned				total;
	unsigned				done;
	double					factor;
	unsigned char			running;
	unsigned				crc;
	IMAGE					*first;
	IMAGE					*last;
} FLASH;

int flashInit(FLASH *flash, FLASH_FUNCS *funcs);
int flashDeinit(FLASH *flash);
int flashStart(FLASH *flash);
int flashStop(FLASH *flash);
int flashProgram(FLASH *flash);
int flashLoad(FLASH *flash, const char *name);
unsigned flashProgress(FLASH *flash);

#endif
