#ifndef PROC_SCRIPTLAUNCHER_H
#define PROC_SCRIPTLAUNCHER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <process.h>
#include <time.h>
#include <sys/select.h>
#include <sys/stat.h>
#include <sys/slog.h>

#include "hblog.h"

extern char *__progname;

extern FILE *fp1;
extern FILE *fp2;

char *script_decoder(const char *path);

#endif
