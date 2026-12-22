#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>
#include "trace.h"
#include "options.h"
#include "info.h"

void optionsInit(void)
{
	options.verbose = 3;
	options.queue_elements = 16;
	options.vendor = 0x10ee;
	options.device = 0x7007;
	options.offset = 0x8000;
	options.bar = 0;
	options.irq = -1;
	options.priority = 21;
	options.channel = 0;
	options.flags = 0;
	options.max_modules = 10;
	options.instance = 0;
	strcpy(options.mount, "/dev/mlb");
}

void optionsParse(int argc, char **argv)
{
	int first = 1;
	unsigned value;

	while (optind < argc) {
		switch (getopt(argc, argv, "vq:t:w:m:P:n:i:V:D:A:B:I:")) {
		case 'q':
			sscanf(optarg, "%u", &options.queue_elements);
			break;
		case 'w':
			sscanf(optarg, "%u", &options.flags);
			break;
		case 'v':
			if (first == 1) {
				first = 0;
				options.verbose = 0;
			}
			options.verbose++;
			break;
		case 't':
			sscanf(optarg, "%u", &value);
			if (value == 0)
				options.channel = 0;
			else
				options.channel = 1;
			break;
		case 'n':
			sscanf(optarg, "%s", options.mount);
			break;
		case 'm':
			sscanf(optarg, "%u", &options.max_modules);
			break;
		case 'i':
			sscanf(optarg, "%u", &options.instance);
			break;
		case 'V':
			sscanf(optarg, "%x", &options.vendor);
			break;
		case 'P':
			sscanf(optarg, "%i", &options.priority);
			break;
		case 'I':
			sscanf(optarg, "%i", &options.irq);
			break;
		case 'D':
			sscanf(optarg, "%x", &options.device);
			break;
		case 'B':
			sscanf(optarg, "%x", &options.bar);
			break;
		case 'A':
			sscanf(optarg, "%x", &options.offset);
			break;
		}
	}
}

void optionsPrint(void)
{
	TRACE_LOG(_SLOG_INFO, "dev-mlb: Options:");
	TRACE_LOG(_SLOG_INFO, "dev-mlb:   Verbose:        %u", options.verbose);
	TRACE_LOG(_SLOG_INFO, "dev-mlb:   Priority:       %u", options.priority);
	TRACE_LOG(_SLOG_INFO, "dev-mlb:   Queue elements: %u", options.queue_elements);
	TRACE_LOG(_SLOG_INFO, "dev-mlb:   Max modules:    %u", options.max_modules);
	TRACE_LOG(_SLOG_INFO, "dev-mlb:   Instance:       %u", options.instance);
	TRACE_LOG(_SLOG_INFO, "dev-mlb:   Mount point:    '%s'", options.mount);
}

void infoPrint(void)
{
	TRACE_LOG(_SLOG_INFO, "dev-mlb: Label: %s", infoGet("PLABEL"));
	TRACE_LOG(_SLOG_INFO, "dev-mlb: QNX  : %s", infoGet("QNX_LABEL"));
	TRACE_LOG(_SLOG_INFO, "dev-mlb: Built: %s", infoGet("DATE"));
}
