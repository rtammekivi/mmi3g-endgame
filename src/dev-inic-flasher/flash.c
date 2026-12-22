#include <unistd.h>
#include "trace.h"
#include "options.h"
#include "flash.h"

#define CMD_WRITE_PROGRAM		0x01
#define CMD_SET_PAGE			0x06
#define CMD_ERASE_PARTITIONS	0x0c
#define CMD_START				0x0d
#define CMD_UNLOCK				0x0f
#define CMD_WRITE_INFO			0xc1
#define CMD_ERASE_INFO			0xcc
#define CMD_CLEAR_CRC			0xe5
#define CMD_GET_CRC				0xe6

#define RESULT_SUCCESS			0xff
#define BLOCK_SIZE				32

typedef struct {
	unsigned char			code;
	const char				*name;
} CODE_NAME;

static const CODE_NAME commands[] = {
	{ CMD_START, "Programming start" },
	{ CMD_ERASE_PARTITIONS, "Erase partitions" },
	{ CMD_WRITE_PROGRAM, "Write program memory" },
	{ CMD_SET_PAGE, "Set page" },
	{ CMD_ERASE_INFO, "Erase info block" },
	{ CMD_WRITE_INFO, "Write info block" },
	{ CMD_CLEAR_CRC, "Clear CRC" },
	{ CMD_GET_CRC, "Get CRC" },
	{ 0, "" }
};

static const CODE_NAME results[] = {
	{ RESULT_SUCCESS, "Success" },
	{ 0x01, "Invalid partition" },
	{ 0x10, "Verify error" },
	{ 0x11, "Invalid location" },
	{ 0x12, "Bad address" },
	{ 0x20, "Not locked" },
	{ 0x21, "No init" },
	{ 0x24, "Bad key" },
	{ 0, "" }
};

static char data_string[120];

static int addImage(FLASH *flash, IMAGE *image);
static void imageDestroy(IMAGE *image);
static unsigned readBytes(FILE *file, unsigned len, unsigned char *data);
static const char *getCommandName(unsigned char code);
static const char *getResultName(unsigned char code);
static int sendCommand(FLASH *flash, unsigned short wlen, const unsigned char *wdata, unsigned short rlen,
	unsigned char *rdata);
static int startProgramming(FLASH *flash);
static int erasePartitions(FLASH *flash);
static int writeProgram(FLASH *flash, unsigned short addr, unsigned char len, const unsigned char *data);
static int setPage(FLASH *flash, unsigned char page);
static int clearCrc(FLASH *flash);
static int getCrc(FLASH *flash, unsigned short *crc);
static int eraseInfo(FLASH *flash);
static int writeInfo(FLASH *flash, unsigned char addr, unsigned char len, const unsigned char *data);

int flashInit(FLASH *flash, FLASH_FUNCS *funcs)
{
	if (flash != NULL && funcs != NULL) {
		flash->funcs = *funcs;
		flash->state = FLASH_IDLE;
		flash->program = NULL;
		flash->info = NULL;
		flash->running = 0;
		if (flash->funcs.init(options.args) == 1)
			return 0;
		TRACE_ERROR("Flash: Unable to init interface functions, options: '%s'", options.args);
	} else {
		TRACE_ERROR("Flash: Unable to init interface functions, options: '%s'", options.args);
	}
	return 1;
}

void flashDeinit(FLASH *flash)
{
	if (flash != NULL) {
		if (flash->running == 1)
			flashStop(flash);
		flash->funcs.deinit();
	} else {
		TRACE_ERROR("Flash: Unable to deinit interface functions");
	}
}

int flashStart(FLASH *flash)
{
	int ret = 1;

	if (flash != NULL) {
		flash->state = FLASH_IDLE;
		flash->total = 0;
		flash->done = 0;
		flash->factor = 0.0;
		flash->funcs.setResetPin(0);
		flash->funcs.setBootPin(0);
		usleep(5000);
		flash->funcs.setResetPin(1);
		usleep(100000);
		if (flash->funcs.attachInterrupt() == 1)
			ret = startProgramming(flash);
		if (ret == 0) {
			flash->running = 1;
			TRACE_INFO("Flash: Programming started");
		} else {
			flash->running = 0;
			TRACE_INFO("Flash: Programming start failed");
		}
	} else {
		TRACE_ERROR("Flash: Unable to start flash process due NULL ptr of instance");
	}
	return ret;
}

void flashStop(FLASH *flash)
{
	IMAGE *image;
	IMAGE *next;

	if (flash != NULL) {
		if (flash->running == 1) {
			if (flash->state != FLASH_DONE && flash->state != FLASH_FAILED)
				flash->state = FLASH_FAILED;
			next = flash->program;
			while (next != NULL) {
				image = next;
				next = next->next;
				free(image);
			}
			flash->program = NULL;
			next = flash->info;
			while (next != NULL) {
				image = next;
				next = next->next;
				free(image);
			}
			flash->info = NULL;
			flash->funcs.detachInterrupt();
			flash->funcs.setBootPin(1);
			flash->funcs.setResetPin(0);
			usleep(1000);
			flash->funcs.setResetPin(1);
			flash->running = 0;
			TRACE_INFO("Flash: Programming stopped");
		}
	} else {
		TRACE_ERROR("Flash: Unable to stop flash process due NULL ptr of instance");
	}
}

FLASH_STATE flashProgram(FLASH *flash)
{
	IMAGE *image;
	unsigned char *data;
	unsigned len;

	if (flash == NULL) {
		TRACE_ERROR("Flash: Unable to programm flash due NULL ptr of instance");
		return FLASH_FAILED;
	}
	switch (flash->state) {
	case FLASH_IDLE:
		if (flash->program != NULL)
			flash->state = FLASH_ERASE_PROGRAM;
		else if (flash->info != NULL)
			flash->state = FLASH_ERASE_INFO;
		break;
	case FLASH_ERASE_PROGRAM:
		flash->state = FLASH_FAILED;
		if (erasePartitions(flash) == 0) {
			TRACE_INFO("Flash: Partitions erased");
			if (setPage(flash, 0) == 0) {
				TRACE_INFO("Flash: Set flash page to 0");
				if (clearCrc(flash) == 0) {
					TRACE_INFO("Flash: CRC cleared");
					flash->addr = 0x2000;
					flash->page = 0;
					flash->state = FLASH_WRITE_PROGRAM;
				}
			}
		}
		break;
	case FLASH_WAIT_PROGRAM:
		if (flash->program != NULL)
			flash->state = FLASH_WRITE_PROGRAM;
		break;
	case FLASH_WRITE_PROGRAM:
		image = flash->program;
		if (image != NULL) {
			len = image->len - image->pos;
			if (len > BLOCK_SIZE)
				len = BLOCK_SIZE;
			if (writeProgram(flash, flash->addr, len, image->data + image->pos) == 0) {
				TRACE(5, _SLOG_DEBUG1, "Flash: Program memory flashed (addr: 0x%08X len: %u)", flash->addr, len);
				image->pos += len;
				flash->done += len;
				flash->addr += len;
				if (flash->page == 0 && flash->addr > 0xffff) {
					if (setPage(flash, 1) == 0) {
						TRACE_INFO("Flash: Set flash page to 1");
						flash->page = 1;
					} else {
						flash->state = FLASH_FAILED;
					}
				}
				if (image->pos >= image->len) {
					if (image->type == IMAGE_PROGRAM) {
						unsigned short crc;

						flash->state = FLASH_FAILED;
						if (getCrc(flash, &crc) == 0) {
							if (crc == 0) {
								TRACE_INFO("Flash: CRC check successful");
								if (flash->info != NULL)
									flash->state = FLASH_ERASE_INFO;
								else
									flash->state = FLASH_DONE;
							} else {
								TRACE_ERROR("Flash: Wrong CRC (0x%04X)", crc);
							}
						}
					}
					flash->program = flash->program->next;
					if (image->destroy != NULL)
						image->destroy(image);
				}
			} else {
				TRACE_ERROR("Flash: Error in flashing program memory (addr: 0x%08X len: %u)", flash->addr, len);
				flash->state = FLASH_FAILED;
			}
		} else {
			flash->state = FLASH_WAIT_PROGRAM;
		}
		break;
	case FLASH_ERASE_INFO:
		flash->state = FLASH_FAILED;
		if (eraseInfo(flash) == 0) {
			TRACE_INFO("Flash: Info block erased");
			if (clearCrc(flash) == 0) {
				TRACE_INFO("Flash: CRC cleared");
				flash->addr = 0;
				flash->state = FLASH_WRITE_INFO;
			}
		}
		break;
	case FLASH_WAIT_INFO:
		if (flash->info != NULL)
			flash->state = FLASH_WRITE_INFO;
		break;
	case FLASH_WRITE_INFO:
		image = flash->info;
		if (image != NULL) {
			data = image->data + image->pos;
			len = image->len - image->pos;
			if (len > BLOCK_SIZE)
				len = BLOCK_SIZE;
			if (writeInfo(flash, flash->addr, len, data) == 0) {
				TRACE(5, _SLOG_DEBUG1, "Flash: Info block flashed (addr: 0x%04X len: %u)", flash->addr, len);
				image->pos += len;
				flash->addr += len;
				flash->done += len;
				if (image->pos >= image->len) {
					if (image->type == IMAGE_CONFIG) {
						unsigned short crc;

						flash->state = FLASH_FAILED;
						if (getCrc(flash, &crc) == 0) {
							if (crc == 0) {
								TRACE_INFO("Flash: Config string CRC check successful");
								if (flash->program != NULL)
									flash->state = FLASH_ERASE_PROGRAM;
								else
									flash->state = FLASH_DONE;
							} else {
								TRACE_ERROR("Flash: Wrong config string CRC (0x%04X)", crc);
							}
						}
					}
					flash->info = flash->info->next;
					if (image->destroy != NULL)
						image->destroy(image);
				}
			} else {
				flash->state = FLASH_FAILED;
			}
		} else {
			flash->state = FLASH_WAIT_INFO;
		}
		break;
	case FLASH_DONE:
	case FLASH_FAILED:
	default:
		break;
	}
	return flash->state;
}

int flashLoad(FLASH *flash, const char *name)
{
	unsigned char header[6];
	unsigned char head[10];
	int ret = 0;
	FILE *file = NULL;
	IMAGE *image;

	if (name != NULL)
		file = fopen(name, "r");
	if (file != NULL && flash != NULL) {
		TRACE_INFO("Flash: File '%s' opened", name);
		if (readBytes(file, sizeof(header), header) == sizeof(header)) {
			switch (header[1]) {
			case 0x0f:
				TRACE_INFO("  Type: OS01050");
				break;
			case 0x92:
				TRACE_INFO("  Type: OS01082");
				break;
			default:
				TRACE_ERROR("Flash: Unknown chip type in file found");
				ret = 1;
				break;
			}
		} else {
			TRACE_ERROR("Flash: Unable to read main header");
			ret = 1;
		}
		if (ret == 0) {
			while (readBytes(file, sizeof(head), head) == sizeof(head)) {
				if (head[0] == 1 || head[0] == 2) {
					image = malloc(sizeof(IMAGE));
					if (image != NULL) {
						image->type = head[0] == 1 ? IMAGE_PROGRAM : IMAGE_CONFIG;
						image->addr = head[2] << 24 | head[3] << 16 | head[4] << 8 | head[5];
						image->len = head[6] << 24 | head[7] << 16 | head[8] << 8 | head[9];
						image->destroy = imageDestroy;
						TRACE_INFO("  Image: type: 0x%02X addr: 0x%04X len: %u", image->type, image->addr, image->len);
						image->data = malloc(image->len);
						if (image->data != NULL) {
							if (image->len != readBytes(file, image->len, image->data)) {
								TRACE_ERROR("Flash: Invalid image length");
								free(image->data);
								free(image);
								ret = 1;
								break;
							}
							addImage(flash, image);
						} else {
							TRACE_ERROR("Flash: Unable to allocate data memory");
							free(image);
							ret = 1;
							break;
						}
					} else {
						TRACE_ERROR("Flash: Unable to allocate structure memory");
						ret = 1;
						break;
					}
				} else {
					TRACE_ERROR("Flash: Unknown image found (code: 0x%02X)", head[0]);
					ret = 1;
					break;
				}
			}
		}
		fclose(file);
	} else {
		TRACE_ERROR("Flash: Unable to open flash file '%s'", name);
	}
	return ret;
}

static int addImage(FLASH *flash, IMAGE *image)
{
	if (image != NULL && flash != NULL) {
		IMAGE *last = NULL;

		flash->total += image->len;
		flash->factor = 100.0 / flash->total;
		image->next = NULL;
		image->pos = 0;
		switch (image->type) {
		case IMAGE_PROGRAM:
		case IMAGE_PROGRAM_PART:
			last = flash->program;
			if (last != NULL) {
				while (last->next != NULL)
					last = last->next;
				last->next = image;
			} else {
				flash->program = image;
			}
			return 0;
		case IMAGE_CONFIG:
		case IMAGE_CONFIG_PART:
			last = flash->info;
			if (last != NULL) {
				while (last->next != NULL)
					last = last->next;
				last->next = image;
			} else {
				flash->info = image;
			}
			return 0;
		}
	}
	return 1;
}

unsigned char flashProgress(FLASH *flash)
{
	if (flash != NULL) {
		if (flash->state == FLASH_DONE)
			return 200;
		if (flash->state == FLASH_FAILED)
			return 201;
		if (flash->state != FLASH_IDLE)
			return flash->factor * flash->done;
	}
	return 0;
}

static void imageDestroy(IMAGE *image)
{
	if (image != NULL) {
		free(image->data);
		free(image);
	}
}

static unsigned readBytes(FILE *file, unsigned len, unsigned char *data)
{
	unsigned i = 0;
	int c;

	if (data != NULL) {
		for (; i < len; i++) {
			c = fgetc(file);
			if (c != EOF)
				data[i] = c;
			else
				break;
		}
	}
	return i;
}

static const char *getCommandName(unsigned char code)
{
	const CODE_NAME *p;

	for (p = commands; *p->name != 0; p++) {
		if (code == p->code)
			return p->name;
	}
	return "";
}

static const char *getResultName(unsigned char code)
{
	const CODE_NAME *p;

	for (p = results; *p->name != 0; p++) {
		if (code == p->code)
			return p->name;
	}
	return "";
}

static int sendCommand(FLASH *flash, unsigned short wlen, const unsigned char *wdata, unsigned short rlen,
	unsigned char *rdata)
{
	int ret = 1;

	if (flash != NULL && rdata != NULL && wdata != NULL) {
		if (flash->funcs.clearInterrupt() == 1) {
			if (flash->funcs.i2cWrite(wlen, wdata) == 1) {
				if (flash->funcs.waitForInterrupt(10000) == 1) {
					if (flash->funcs.i2cRead(rlen, rdata) == 0) {
						TRACE_ERROR("Flash: '%s' I2C read error", getCommandName(wdata[0]));
					} else {
						TRACE(5, _SLOG_DEBUG1, "Flash: '%s' command sent (completion code: '%s')",
							getCommandName(wdata[0]), getResultName(rdata[0]));
						TRACE(6, _SLOG_DEBUG2, "  Data:     %s",
							traceGetDataString(wdata, wlen, data_string, sizeof(data_string)));
						TRACE(6, _SLOG_DEBUG2, "  Ret data: %s",
							traceGetDataString(rdata, rlen, data_string, sizeof(data_string)));
						ret = 0;
					}
				} else {
					TRACE_ERROR("Flash: '%s' error in waiting for interrupt", getCommandName(wdata[0]));
				}
			} else {
				TRACE_ERROR("Flash: '%s' I2C write error", getCommandName(wdata[0]));
			}
		} else {
			TRACE_ERROR("Flash: '%s' error in clearing interrupt", getCommandName(wdata[0]));
		}
	}
	return ret;
}

static int startProgramming(FLASH *flash)
{
	unsigned char cmd[4] = { 0 };
	unsigned char result;
	int ret = 1;

	cmd[0] = CMD_START;
	if (flash != NULL) {
		if (sendCommand(flash, sizeof(cmd), cmd, sizeof(result), &result) == 0) {
			if (result == RESULT_SUCCESS)
				ret = 0;
		}
	}
	return ret;
}

static int erasePartitions(FLASH *flash)
{
	unsigned char cmd[5];
	unsigned char result;
	int ret = 1;

	if (flash != NULL) {
		cmd[0] = CMD_UNLOCK;
		cmd[1] = 0;
		cmd[2] = 2;
		cmd[3] = 0;
		cmd[4] = 0;
		sendCommand(flash, sizeof(cmd), cmd, sizeof(result), &result);
		cmd[0] = CMD_ERASE_PARTITIONS;
		cmd[1] = 8;
		cmd[2] = 0x78;
		cmd[3] = 0;
		if (sendCommand(flash, sizeof(cmd), cmd, sizeof(result), &result) == 0) {
			if (result == RESULT_SUCCESS)
				ret = 0;
		}
	}
	return ret;
}

static int writeProgram(FLASH *flash, unsigned short addr, unsigned char len, const unsigned char *data)
{
	unsigned char cmd[4 + BLOCK_SIZE];
	unsigned char result;
	int ret = 1;

	if (flash != NULL && data != NULL && (addr & 1) == 0 && (len & 1) == 0 && len <= BLOCK_SIZE) {
		cmd[0] = CMD_WRITE_PROGRAM;
		cmd[1] = addr >> 8;
		cmd[2] = addr;
		cmd[3] = len;
		memcpy(cmd + 4, data, len);
		if (sendCommand(flash, len + 4, cmd, sizeof(result), &result) == 0) {
			if (result == RESULT_SUCCESS)
				ret = 0;
		}
	}
	return ret;
}

static int setPage(FLASH *flash, unsigned char page)
{
	unsigned char cmd[2];
	unsigned char result;
	int ret = 1;

	cmd[0] = CMD_SET_PAGE;
	cmd[1] = page;
	if (flash != NULL) {
		if (sendCommand(flash, sizeof(cmd), cmd, sizeof(result), &result) == 0) {
			if (result == RESULT_SUCCESS)
				ret = 0;
		}
	}
	return ret;
}

static int clearCrc(FLASH *flash)
{
	unsigned char cmd[4] = { 0 };
	unsigned char result;
	int ret = 1;

	cmd[0] = CMD_CLEAR_CRC;
	if (flash != NULL) {
		if (sendCommand(flash, sizeof(cmd), cmd, sizeof(result), &result) == 0) {
			if (result == RESULT_SUCCESS)
				ret = 0;
		}
	}
	return ret;
}

static int getCrc(FLASH *flash, unsigned short *crc)
{
	unsigned char cmd[4] = { CMD_GET_CRC, 0, 0, 2 };
	unsigned char result[6];
	int ret = 1;

	if (flash != NULL && crc != NULL) {
		if (sendCommand(flash, sizeof(cmd), cmd, sizeof(result), result) == 0) {
			if (result[0] == RESULT_SUCCESS) {
				ret = 0;
				*crc = result[4] << 8 | result[5];
			}
		}
	}
	return ret;
}

static int eraseInfo(FLASH *flash)
{
	unsigned char cmd[2] = { CMD_ERASE_INFO, 0x67 };
	unsigned char result;
	int ret = 1;

	if (sendCommand(flash, sizeof(cmd), cmd, sizeof(result), &result) == 0) {
		if (result == RESULT_SUCCESS)
			ret = 0;
	}
	return ret;
}

static int writeInfo(FLASH *flash, unsigned char addr, unsigned char len, const unsigned char *data)
{
	int ret = 1;

	if ((addr & 1) == 0 && (len & 1) == 0 && len <= BLOCK_SIZE && data != NULL) {
		unsigned char cmd[4 + BLOCK_SIZE] = { CMD_WRITE_INFO };
		unsigned char result;

		cmd[1] = 0;
		cmd[2] = addr;
		cmd[3] = len;
		memcpy(cmd + 4, data, len);
		if (sendCommand(flash, len + 4, cmd, sizeof(result), &result) == 0) {
			if (result == RESULT_SUCCESS)
				ret = 0;
		}
	}
	return ret;
}
