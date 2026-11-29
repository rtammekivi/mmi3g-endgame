#include <string.h>
#include "mediabt.h"

#define COND(t) ((t).name != 0 && ret == 5)

int enum2String(int value, const char **name, const struct enum_name *table)
{
	int ret = 5;

	if (name == 0 || table == 0) {
		ret = 4;
	} else {
		if (COND(*table)) do {
			if (table->value == value) {
				*name = table->name;
				ret = 3;
			} else {
				table++;
			}
		} while (COND(*table));
	}
	return ret;
}

int str2MediaType(const char *s)
{
	int type = 4;

	if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_AUDIO") == 0)
		type = 0;
	else if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_VIDEO") == 0)
		type = 1;
	else if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_BT_PLAYER") == 0)
		type = 2;
	else if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_BT_HEADPHONE") == 0)
		type = 3;
	return type;
}

int str2ConnState(const char *s)
{
	int state = 0;

	if (strcmp("CONNECTION_STATE_DISCONNECTED", s) == 0)
		state = 0;
	else if (strcmp("CONNECTION_STATE_CONNECTED_STREAM_CTRL", s) == 0)
		state = 1;
	else if (strcmp("CONNECTION_STATE_CONNECTED_STREAM", s) == 0)
		state = 2;
	else if (strcmp("CONNECTION_STATE_CONNECTED_CTRL", s) == 0)
		state = 3;
	return state;
}

const char *getMediaType(int type)
{
	const char *s = "MEDIA_TYPE_UNKNOWN";

	switch (type) {
	case 0:
		s = "MEDIA_TYPE_AUDIO";
		break;
	case 1:
		s = "MEDIA_TYPE_VIDEO";
		break;
	case 2:
		s = "MEDIA_TYPE_BT_PLAYER";
		break;
	case 3:
		s = "MEDIA_TYPE_BT_HEADPHONE";
		break;
	}
	return s;
}

int GCF2MediaType(const char *s)
{
	int type = 4;

	if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_AUDIO") == 0)
		type = 0;
	if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_VIDEO") == 0)
		type = 1;
	if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_BT_PLAYER") == 0)
		type = 2;
	if (StarRec_PAL_strcmp(s, "MEDIA_TYPE_BT_HEADPHONE") == 0)
		type = 3;
	return type;
}

int str2mediaResult(const char *s)
{
	int result = 0;

	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_NOT_ALLOWED") == 0)
		result = 0;
	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_NOT_OPEN") == 0)
		result = 1;
	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_NOT_SUPPORTED") == 0)
		result = 2;
	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_OK") == 0)
		result = 3;
	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_PARAMETER_ERROR") == 0)
		result = 4;
	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_SYSTEM_ERROR") == 0)
		result = 5;
	if (StarRec_PAL_strcmp(s, "MEDIA_RESULT_TIMEOUT") == 0)
		result = 6;
	return result;
}

int str2Oflag(const char *s)
{
	int flag = 2;

	if (StarRec_PAL_strcmp(s, "ID_AUDIO_READMODE_STREAM") == 0)
		flag = 0;
	if (StarRec_PAL_strcmp(s, "ID_AUDIO_WRITEMODE_STREAM") == 0)
		flag = 1;
	if (StarRec_PAL_strcmp(s, "ID_AUDIO_READWRITEMODE_STREAM") == 0)
		flag = 2;
	return flag;
}

const char *getStrDirection(int up)
{
	const char *s = "UNDEFINED_DIRECTION";

	switch (up) {
	case 0:
		s = "MEDIA_DIRECTION_DOWN";
		break;
	case 1:
		s = "MEDIA_DIRECTION_UP";
		break;
	}
	return s;
}

const char *scope2GCF(int scope)
{
	const char *s = "UNDEFINED_SCOPE";

	switch (scope) {
	case 0:
		s = "MEDIA_SCOPE_FILESYSTEM";
		break;
	case 3:
		s = "MEDIA_SCOPE_SEARCH";
		break;
	case 1:
		s = "MEDIA_SCOPE_NOWPLAYING";
		break;
	case 2:
		s = "MEDIA_SCOPE_PLAYERLIST";
		break;
	}
	return s;
}

const char *attrib2GCF(int attrib)
{
	const char *s = "UNDEFINED_MEDIA_PLAYER_ATTR";

	switch (attrib) {
	case 0:
		s = "MEDIA_PLAYER_ATTTRIB_EQUILIZER";
		break;
	case 3:
		s = "MEDIA_PLAYER_ATTTRIB_SHUFFLE";
		break;
	case 1:
		s = "MEDIA_PLAYER_ATTTRIB_REPEAT";
		break;
	case 2:
		s = "MEDIA_PLAYER_ATTTRIB_SCAN";
		break;
	}
	return s;
}

const char *value2GCF(int value)
{
	const char *s = "MEDIA_PLAYER_VALUE_UNDEFINED";

	switch (value) {
	case 0:
		s = "MEDIA_PLAYER_VALUE_EQUILIZER_OFF";
		break;
	case 11:
		s = "MEDIA_PLAYER_SHUFFLE_OFF";
		break;
	case 10:
		s = "MEDIA_PLAYER_SHUFFLE_GROUP";
		break;
	case 9:
		s = "MEDIA_PLAYER_SHUFFLE_ALL";
		break;
	case 8:
		s = "MEDIA_PLAYER_SCAN_OFF";
		break;
	case 6:
		s = "MEDIA_PLAYER_SCAN_ALL";
		break;
	case 5:
		s = "MEDIA_PLAYER_REPEAT_TRACK";
		break;
	case 4:
		s = "MEDIA_PLAYER_REPEAT_OFF";
		break;
	case 3:
		s = "MEDIA_PLAYER_REPEAT_GROUP";
		break;
	case 2:
		s = "MEDIA_PLAYER_REPEAT_ALL";
		break;
	case 1:
		s = "MEDIA_PLAYER_VALUE_EQUILIZER_ON";
		break;
	}
	return s;
}

int str2MediaRole(const char *s)
{
	int role = 0;

	if (StarRec_PAL_strcmp(s, "MEDIA_ROLE_HEADPHONE") == 0)
		role = 2;
	if (StarRec_PAL_strcmp(s, "MEDIA_ROLE_PLAYER") == 0)
		role = 1;
	return role;
}

int str2outputType(const char *s)
{
	int type = 1;

	if (StarRec_PAL_strcmp(s, "MEDIA_OUTPUT_TYPE_DIRECT_IO") == 0)
		type = 0;
	if (StarRec_PAL_strcmp(s, "MEDIA_OUTPUT_TYPE_FILE") == 0)
		type = 1;
	return type;
}

int str2OutCodec(const char *s)
{
	int codec = 0;

	if (StarRec_PAL_strcmp(s, "ID_OUTPUT_TYPE_CODED") == 0)
		codec = 0;
	if (StarRec_PAL_strcmp(s, "ID_OUTPUT_TYPE_DECODED") == 0)
		codec = 1;
	return codec;
}

int str2sampleRate(const char *s)
{
	int rate = 0;

	if (StarRec_PAL_strcmp(s, "441") == 0)
		rate = 0;
	if (StarRec_PAL_strcmp(s, "480") == 0)
		rate = 1;
	if (StarRec_PAL_strcmp(s, "320") == 0)
		rate = 2;
	if (StarRec_PAL_strcmp(s, "160") == 0)
		rate = 3;
	return rate;
}

int str2numChannels(const char *s)
{
	int n = 1;

	if (StarRec_PAL_strcmp(s, "2") == 0)
		n = 2;
	return n;
}

int str2AudioCodec(const char *s)
{
	int codec = 5;

	if (StarRec_PAL_strcmp(s, "MEDIA_AUDIO_CODEC_MPEG") == 0)
		codec = 0;
	if (StarRec_PAL_strcmp(s, "MEDIA_AUDIO_CODEC_PCM") == 0)
		codec = 1;
	if (StarRec_PAL_strcmp(s, "MEDIA_AUDIO_CODEC_SBC") == 0)
		codec = 2;
	if (StarRec_PAL_strcmp(s, "MEDIA_AUDIO_CODEC_AAC") == 0)
		codec = 3;
	if (StarRec_PAL_strcmp(s, "MEDIA_AUDIO_CODEC_ATRAC") == 0)
		codec = 4;
	if (StarRec_PAL_strcmp(s, "MEDIA_AUDIO_CODEC_UNKNOWN") == 0)
		codec = 5;
	return codec;
}

int str2battState(const char *s)
{
	int state = 5;

	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_BATT_STATUS_CRITICAL") == 0)
		state = 2;
	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_BATT_STATUS_EXTERNAL") == 0)
		state = 3;
	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_BATT_STATUS_FULL_CHARGE") == 0)
		state = 4;
	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_BATT_STATUS_NORMAL") == 0)
		state = 0;
	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_BATT_STATUS_WARNING") == 0)
		state = 1;
	return state;
}

int str2sysState(const char *s)
{
	int state = 0;

	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_SYS_POWER_ON") == 0)
		state = 1;
	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_SYS_POWER_OFF") == 0)
		state = 2;
	if (StarRec_PAL_strcmp(s, "BSS_AVRCP_SYS_POWER_UNPLUGGED") == 0)
		state = 3;
	return state;
}

void handle_AddToNowP_RESP(void)
{
}

int handle_SendCmd_RESP(int result)
{
}

int str2MediaState(const char *s)
{
	int state = 0;

	if (strcmp("MEDIA_STATE_UNKNOWN", s) == 0)
		state = 0;
	else if (strcmp("MEDIA_STATE_PLAYING", s) == 0)
		state = 1;
	else if (strcmp("MEDIA_STATE_PAUSED", s) == 0)
		state = 2;
	else if (strcmp("MEDIA_STATE_STOPPED", s) == 0)
		state = 3;
	else if (strcmp("MEDIA_STATE_SEEKING_FORWARD", s) == 0)
		state = 4;
	else if (strcmp("MEDIA_STATE_SEEKING_BACKWARD", s) == 0)
		state = 5;
	return state;
}

int str2StreamingState(const char *s)
{
	int state = 0;

	if (strcmp("MEDIA_STREAMING_STATE_INACTIVE", s) == 0)
		state = 0;
	else if (strcmp("MEDIA_STREAMING_STATE_ACTIVE", s) == 0)
		state = 1;
	return state;
}

int processMsgCall(struct gcf_msg *msg, struct mediabt_dev *dev)
{
	return 0;
}
