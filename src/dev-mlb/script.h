#ifndef SCRIPT_H
#define SCRIPT_H

#include <stdio.h>

typedef enum {
	SCRIPT_STATE_IDLE,
	SCRIPT_STATE_RUNNING,
	SCRIPT_STATE_STOPPED,
	SCRIPT_STATE_TERMINATED
} SCRIPT_STATE;

typedef void (*SCRIPT_FUNC)(char *cmd, char *args, void *arg);

typedef struct SCRIPT_COMMAND {
	char					name[52];
	SCRIPT_FUNC				func;
	void					*arg;
	struct SCRIPT_COMMAND	*next;
} SCRIPT_COMMAND;

typedef struct {
	FILE					*file;
	char					*line;
	unsigned				size;
	SCRIPT_COMMAND			*commands;
	SCRIPT_STATE			state;
} SCRIPT;

void scriptDestroy(SCRIPT *s);
char *scriptGetLine(SCRIPT *s);
void scriptStop(SCRIPT *s);
SCRIPT_STATE scriptGetState(SCRIPT *s);
int scriptAddCommand(SCRIPT *s, const char *name, SCRIPT_FUNC func, void *arg);
SCRIPT *scriptCreate(unsigned size);
int scriptExecLine(SCRIPT *s, SCRIPT_FUNC func);
void scriptExecFile(SCRIPT *s, const char *name);
int scriptGetInt(char *str);
unsigned scriptGetUnsigned(char *str);
unsigned scriptGetHex(char *str);
char *scriptGetString(char *str, char *buf);
int scriptGetMacAddress(char *str, unsigned char *mac);
void scriptGetData(char *str, unsigned char *data);

#endif
