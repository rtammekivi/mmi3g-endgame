#include <signal.h>
#include <sys/neutrino.h>
#include "trace.h"
#include "options.h"
#include "device.h"

Trace *TRACE_DEFAULT;

static int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGSEGV, SIGBUS, SIGABRT, 0 };
static const char *signalName;

static void signalHandler(int signo);
static void flasherExit(int ret);

int main(int argc, char **argv)
{
	int i;

	if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
		perror("Unable to set I/O privileges\n");
		flasherExit(1);
	}
	optionsInit();
	optionsParse(argc, argv);
	TRACE_DEFAULT = traceInit(20001, 1100, options.channel);
	if (TRACE_DEFAULT == NULL) {
		perror("Could not create trace instance\n");
		flasherExit(1);
	}
	traceSetLevel(TRACE_DEFAULT, options.verbose);
	infoPrint();
	optionsPrint();
	for (i = 0; signals[i] != 0; i++)
		signal(signals[i], SIG_IGN);
	for (i = 0; signals[i] != 0; i++)
		signal(signals[i], signalHandler);
	if (deviceInit() != 0) {
		TRACE_ERROR("Unable to initialize resource manager");
		flasherExit(1);
	}
	if (deviceRun() != 0) {
		TRACE_ERROR("Unable to start resource manager");
		flasherExit(1);
	}
	deviceDestroy();
	TRACE_INFO("Exit (SUCCESS)\n");
	return 0;
}

static void signalHandler(int signo)
{
	switch (signo) {
	case SIGTERM:
		signalName = "SIGTERM";
		break;
	case SIGINT:
		signalName = "SIGINT";
		break;
	case SIGHUP:
		signalName = "SIGHUP";
		break;
	case SIGALRM:
		signalName = "SIGALRM";
		break;
	case SIGSEGV:
		signalName = "SIGSEGV";
		break;
	case SIGBUS:
		signalName = "SIGBUS";
		break;
	case SIGABRT:
		signalName = "SIGABRT";
		break;
	default:
		signalName = "?";
		break;
	}
	TRACE(2, _SLOG_WARNING, "Got hit with signal %d (%s)", signo, signalName);
	if (signo == SIGBUS || signo == SIGSEGV) {
		signal(signo, SIG_DFL);
	} else if (signo == SIGALRM) {
		deviceDestroy();
		flasherExit(1);
	} else {
		deviceDestroy();
		flasherExit(0);
	}
}

static void flasherExit(int ret)
{
	TRACE_INFO("Exit (%s)\n", ret == 0 ? "SUCCESS" : "FAILURE");
	exit(ret);
}
