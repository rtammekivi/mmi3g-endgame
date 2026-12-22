#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "trace.h"
#include "options.h"
#include "info.h"

OPTIONS options;

void optionsInit(void)
{
	options.verbose = 3;
	options.channel = 0;
	options.priority = 21;
	strcpy(options.library, "/etc/mlb.cfg");
}

void optionsParse(int argc, char **argv)
{
	int first = 1;
	unsigned value;

	while (optind < argc) {
		switch (getopt(argc, argv, "vl:t:d:")) {
		case 'v':
			if (first == 1) {
				first = 0;
				options.verbose = 0;
			}
			options.verbose++;
			break;
		case 'l':
			sscanf(optarg, "%s", options.library);
			break;
		case 'd':
			sscanf(optarg, "%s", options.args);
			break;
		case 't':
			sscanf(optarg, "%u", &value);
			if (value != 0)
				options.channel = 1;
			else
				options.channel = 0;
			break;
		case -1:
			break;
		}
	}
}

void optionsPrint(void)
{
	TRACE_INFO("Options:");
	TRACE_INFO("  Verbose:  %u", options.verbose);
	TRACE_INFO("  Priority: %u", options.priority);
	TRACE_INFO("  Library:  '%s'", options.library);
}

void infoPrint(void)
{
	TRACE_INFO("Label: %s", infoGet("PLABEL"));
	TRACE_INFO("QNX  : %s", infoGet("QNX_LABEL"));
	TRACE_INFO("Built: %s", infoGet("DATE"));
}
