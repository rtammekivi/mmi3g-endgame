#include "mediabt.h"

const char *getMEDIASTATE_GCFSTR(unsigned state)
{
	switch (state) {
	case 0:
		return "MEDIA_STATE_UNKNOWN";
	case 1:
		return "MEDIA_STATE_PLAYING";
	case 2:
		return "MEDIA_STATE_PAUSED";
	case 3:
		return "MEDIA_STATE_STOPPED";
	default:
		return "WRONGMEDIASTATE";
	}
}

const char *getMEDIACOMMAND_GCFSTR(unsigned command)
{
	switch (command) {
	case 12:
		return "MEDIA_COMMAND_VOLUME_UP";
	case 11:
		return "MEDIA_COMMAND_VOLUME_DOWN";
	case 10:
		return "MEDIA_COMMAND_STOP";
	case 9:
		return "MEDIA_COMMAND_PREVIOUS_GROUP";
	case 8:
		return "MEDIA_COMMAND_NEXT_GROUP";
	case 7:
		return "MEDIA_COMMAND_REWIND";
	case 6:
		return "MEDIA_COMMAND_FASTFORWARD";
	case 5:
		return "MEDIA_COMMAND_PREVIOUS";
	case 4:
		return "MEDIA_COMMAND_NEXT";
	case 3:
		return "MEDIA_COMMAND_RESUME";
	case 2:
		return "MEDIA_COMMAND_PAUSE";
	case 1:
		return "MEDIA_COMMAND_START";
	default:
		return "WRONGCOMMAND";
	}
}
