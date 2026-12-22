#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include "trace.h"
#include "options.h"
#include "hal.h"
#include "device.h"
#include "handler.h"

static struct {
	int						signo;
	const char				*name;
} signals[] = {
	{ SIGTERM, "SIGTERM" },
	{ SIGINT, "SIGINT" },
	{ SIGHUP, "SIGHUP" },
	{ SIGALRM, "SIGALRM" },
	{ SIGSEGV, "SIGSEGV" },
	{ SIGBUS, "SIGBUS" },
	{ SIGABRT, "SIGABRT" },
	{ 0, "" }
};

static void signalHandler(int signo);

static void mlbExit(int ret)
{
	handlerDestroy();
	deviceDestroy();
	halDestroy();
	TRACE_LOG(_SLOG_INFO, "dev-mlb: Exit (%s)\n", ret == 0 ? "SUCCESS" : "FAILURE");
	traceDestroy(TRACE_DEFAULT);
	exit(ret);
}

int main(int argc, char **argv)
{
	int i;

	if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
		perror("dev-mlb: Can't set I/O privileges\n");
		mlbExit(1);
	}
	optionsInit();
	optionsParse(argc, argv);
	TRACE_DEFAULT = traceInit(0x4e22, options.instance * 10 + 2600, options.channel);
	if (TRACE_DEFAULT == NULL) {
		perror("dev-mlb: Can't create trace instance\n");
		mlbExit(1);
	}
	traceSetLevel(TRACE_DEFAULT, options.verbose);
	infoPrint();
	optionsPrint();
	for (i = 0; signals[i].signo != 0; i++) {
		if (signal(signals[i].signo, SIG_IGN) == SIG_ERR)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't set signal handler %s", signals[i].name);
	}
	for (i = 0; signals[i].signo != 0; i++) {
		if (signal(signals[i].signo, signalHandler) == SIG_ERR)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't set signal handler %s", signals[i].name);
	}
	if (halInit() != 0) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't initialize hardware");
		exit(1);
	}
	if (deviceInit() != 0) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't initialize resource manager");
		halDestroy();
		exit(1);
	}
	if (handlerInit() != 0) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't initialize handler threads");
		deviceDestroy();
		halDestroy();
		exit(1);
	}
	if (deviceRun() != 0) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't start resource manager");
		mlbExit(1);
	}
	mlbExit(0);
	return 0;
}

static void signalHandler(int signo)
{
	const char *name = "?";
	int i;

	for (i = 0; signals[i].signo != 0; i++) {
		if (signals[i].signo == signo)
			name = signals[i].name;
	}
	TRACE_LOG(_SLOG_WARNING, "dev-mlb: Got hit with signal %d (%s)", signo, name);
	if (signo == SIGBUS || signo == SIGSEGV) {
		if (signal(signo, SIG_DFL) == SIG_ERR)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't disable signal handler %s to get a dump", name);
		handlerDestroy();
		halDestroy();
	} else {
		if (signo == SIGALRM)
			mlbExit(1);
		else
			mlbExit(0);
	}
}
