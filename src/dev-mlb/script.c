#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/slog.h>
#include "trace.h"
#include "thread.h"
#include "script.h"

static char buffer[1024];

static void scriptWait(char *cmd, char *args, void *arg);
static void scriptVerbose(char *cmd, char *args, void *arg);
static void scriptTrace(char *cmd, char *args, void *arg);

void scriptDestroy(SCRIPT *s)
{
	SCRIPT_COMMAND *c, *last;

	if (s != NULL) {
		if (s->file != NULL)
			fclose(s->file);
		c = s->commands;
		while (c != NULL) {
			last = c;
			c = c->next;
			free(last);
		}
		free(s->line);
		free(s);
	}
}

char *scriptGetLine(SCRIPT *s)
{
	if (s != NULL)
		return s->line;
	return NULL;
}

void scriptStop(SCRIPT *s)
{
	if (s != NULL)
		s->state = SCRIPT_STATE_STOPPED;
}

SCRIPT_STATE scriptGetState(SCRIPT *s)
{
	if (s != NULL)
		return s->state;
	return SCRIPT_STATE_TERMINATED;
}

int scriptAddCommand(SCRIPT *s, const char *name, SCRIPT_FUNC func, void *arg)
{
	SCRIPT_COMMAND *c, *last;
	int ret = -1;

	if (s != NULL) {
		c = calloc(1, sizeof(*c));
		if (c != NULL) {
			if (name != NULL)
				strcpy(c->name, name);
			c->func = func;
			c->arg = arg;
			c->next = NULL;
			if (s->commands == NULL)
				s->commands = c;
			else {
				last = s->commands;
				while (last->next != NULL)
					last = last->next;
				last->next = c;
			}
			ret = 0;
		}
	}
	return ret;
}

SCRIPT *scriptCreate(unsigned size)
{
	SCRIPT *s;

	s = malloc(sizeof(*s));
	if (s != NULL) {
		s->line = malloc(size);
		if (s->line == NULL) {
			free(s);
			s = NULL;
		} else {
			s->size = size;
			s->file = NULL;
			s->commands = NULL;
			s->state = SCRIPT_STATE_IDLE;
			scriptAddCommand(s, "wait", scriptWait, NULL);
			scriptAddCommand(s, "verbose", scriptVerbose, NULL);
			scriptAddCommand(s, "trace", scriptTrace, NULL);
		}
	}
	return s;
}

static unsigned char scriptExecCommand(SCRIPT *s, char *cmd, char *args)
{
	SCRIPT_COMMAND *c;
	unsigned char ret = 0;

	if (s != NULL && cmd != NULL && args != NULL) {
		for (c = s->commands; c != NULL; c = c->next) {
			if (strcmp(cmd, c->name) == 0) {
				c->func(cmd, args, c->arg);
				ret = 1;
				break;
			}
		}
		if (!ret)
			TRACE_LOG(_SLOG_ERROR, "Unknown script command '%s'", cmd);
	}
	return ret;
}

int scriptExecLine(SCRIPT *s, SCRIPT_FUNC func)
{
	char *line, *cmd, *args, *p;
	unsigned i;
	int ret = 0;

	if (s != NULL) {
		line = s->line;
		for (i = 0; i < strlen(line); i++) {
			if (line[i] != ' ') {
				line += i;
				break;
			}
		}
		p = strchr(line, '#');
		if (p != NULL)
			*p = '\0';
		if (*line != '\0' && *line != '\n') {
			args = strchr(line, '(');
			if (args != NULL) {
				*args++ = '\0';
				cmd = line;
				p = strchr(args, ')');
				if (p != NULL) {
					*p = ',';
					if (strchr(line, ' ') != NULL) {
						for (i = 0; i < strlen(line); i++) {
							if (line[i] != ' ') {
								cmd = line + i;
								break;
							}
						}
						for (i = 0; i < strlen(cmd); i++) {
							if (cmd[i] == ' ') {
								cmd[i] = '\0';
								break;
							}
						}
					}
					if (strchr(args, ' ') != NULL) {
						for (i = 0; i < strlen(args); i++) {
							if (args[i] != ' ') {
								args += i;
								break;
							}
						}
					}
					if (func == NULL)
						ret = scriptExecCommand(s, cmd, args);
					else {
						func(cmd, args, NULL);
						ret = 1;
					}
				}
			}
		} else
			ret = 1;
	}
	return ret;
}

void scriptExecFile(SCRIPT *s, const char *name)
{
	if (s != NULL && name != NULL) {
		s->file = fopen(name, "r");
		if (s->file != NULL) {
			TRACE_LOG(_SLOG_DEBUG1, "Execute script file '%s'", name);
			s->state = SCRIPT_STATE_RUNNING;
			while (fgets(s->line, s->size, s->file) != NULL && scriptExecLine(s, NULL)
				&& s->state == SCRIPT_STATE_RUNNING)
				;
			fclose(s->file);
			s->file = NULL;
			s->state = SCRIPT_STATE_TERMINATED;
			TRACE_LOG(_SLOG_DEBUG1, "Script file '%s' terminated", name);
		} else
			TRACE_LOG(_SLOG_DEBUG1, "Script file '%s' not found", name);
	}
}

int scriptGetInt(char *str)
{
	char *p, *token;
	int value = 0;

	if (str != NULL) {
		strcpy(buffer, str);
		p = buffer;
	} else
		p = NULL;
	token = strtok(p, ",");
	if (token != NULL)
		sscanf(token, "%i", &value);
	else if (str != NULL)
		sscanf(str, "%i", &value);
	return value;
}

unsigned scriptGetUnsigned(char *str)
{
	char *p, *token;
	unsigned value = 0;

	if (str != NULL) {
		strcpy(buffer, str);
		p = buffer;
	} else
		p = NULL;
	token = strtok(p, ",");
	if (token != NULL)
		sscanf(token, "%u", &value);
	else if (str != NULL)
		sscanf(str, "%u", &value);
	return value;
}

unsigned scriptGetHex(char *str)
{
	char *p, *token;
	unsigned value = 0;

	if (str != NULL) {
		strcpy(buffer, str);
		p = buffer;
	} else
		p = NULL;
	token = strtok(p, ",");
	if (token != NULL)
		sscanf(token, "%x", &value);
	else if (str != NULL)
		sscanf(str, "%x", &value);
	return value;
}

char *scriptGetString(char *str, char *buf)
{
	char *p, *token;

	if (str != NULL) {
		strcpy(buffer, str);
		p = buffer;
	} else
		p = NULL;
	token = strtok(p, ",");
	if (token != NULL)
		sscanf(token, "%s", buf);
	else if (str != NULL)
		sscanf(str, "%s", buf);
	return buf;
}

int scriptGetMacAddress(char *str, unsigned char *mac)
{
	char buf[50];
	unsigned value, i, pos;

	if (mac != NULL) {
		value = 0;
		i = 0;
		pos = 2;
		scriptGetString(str, buf);
		if (buf[2] != ':' || buf[5] != ':' || buf[8] != ':' || buf[11] != ':' || buf[14] != ':')
			return -1;
		for (; i < 6; i++, pos += 3) {
			buf[pos] = '\0';
			sscanf(&buf[pos - 2], "%x", &value);
			mac[i] = value;
		}
	}
	return 0;
}

void scriptGetData(char *str, unsigned char *data)
{
	char buf[200];
	char digits[3];
	unsigned value, i, pos;

	if (data != NULL) {
		value = 0;
		i = 0;
		scriptGetString(str, buf);
		digits[2] = '\0';
		pos = 0;
		for (; i < 100; i++) {
			digits[0] = buf[pos++];
			digits[1] = buf[pos++];
			sscanf(digits, "%x", &value);
			data[i] = value;
		}
	}
}

static void scriptWait(char *cmd, char *args, void *arg)
{
	unsigned ms;

	ms = scriptGetUnsigned(args);
	TRACE_LOG(_SLOG_DEBUG1, "Wait %u ms", ms);
	threadSleepUs(ms * 1000);
}

static void scriptVerbose(char *cmd, char *args, void *arg)
{
	unsigned level;

	level = scriptGetInt(args);
	traceSetLevel(TRACE_DEFAULT, level);
	TRACE_LOG(_SLOG_DEBUG1, "Verbose level %u", level);
}

static void scriptTrace(char *cmd, char *args, void *arg)
{
	TRACE_LOG(_SLOG_DEBUG1, "%s", args);
}
