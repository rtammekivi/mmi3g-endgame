#include <stdio.h>
#include <string.h>
#include "ipodfs.h"

__SRCVERSION("dump.c $Rev$");

#define NELEM(a)				(sizeof(a) / sizeof((a)[0]))

struct ipod_cmd_desc {
	const char				*name;
	unsigned short			flags;
	unsigned short			ver;
	short					lens[8];
};

struct ipod_lingo_desc {
	const char				*name;
	struct ipod_cmd_desc	*cmds;
	unsigned				ncmds;
};

static struct ipod_cmd_desc ipod_general_cmds[] = {
	{ "RequestIdentify", 1, 0x0, { 0 } },
	{ "Identify", 0, 0x0, { 1 } },
	{ "ACK", 1, 0x100, { 2, 6 } },
	{ "RequestRemoteUIMode", 0, 0x100, { 0 } },
	{ "ReturnRemoteUIMode", 1, 0x100, { 1 } },
	{ "EnterRemoteUIMode", 0, 0x100, { 0 } },
	{ "ExitRemoteUIMode", 0, 0x100, { 0 } },
	{ "RequestiPodName", 0, 0x100, { 0 } },
	{ "ReturniPodName", 1, 0x100, { -1 } },
	{ "RequestiPodSoftwareVersion", 0, 0x100, { 0 } },
	{ "ReturniPodSoftwareVersion", 1, 0x100, { 3 } },
	{ "RequestiPodSerialNum", 0, 0x100, { 0 } },
	{ "ReturniPodSerialNum", 1, 0x100, { -1 } },
	{ "RequestiPodModelNum", 0, 0x100, { 0 } },
	{ "ReturniPodModelNum", 1, 0x100, { -1 } },
	{ "RequestLingoProtocolVersion", 0, 0x100, { 1 } },
	{ "ReturnLingoProtocolVersion", 1, 0x100, { 3 } },
	{ NULL, 0, 0x0, { 0 } },
	{ NULL, 0, 0x0, { 0 } },
	{ "IdentifyDeviceLingoes", 0, 0x101, { 0xc } },
	{ "GetDevAuthenticationInfo", 1, 0x101, { 0 } },
	{ "RetDevAuthenticationInfo", 0, 0x101, { -1 } },
	{ "AckDevAuthenticationInfo", 1, 0x101, { 1 } },
	{ "GetDevAuthenticationSignature", 1, 0x101, { 0x11, 0x15 } },
	{ "RetDevAuthenticationSignature", 0, 0x101, { -1 } },
	{ "AckDevAuthenticationStatus", 1, 0x101, { 1 } },
	{ "GetiPodAuthenticationInfo", 0, 0x101, { 0 } },
	{ "RetiPodAuthenticationInfo", 1, 0x101, { -1 } },
	{ "AckiPodAuthenticationInfo", 0, 0x101, { 1 } },
	{ "GetiPodAuthenticationSignature", 0, 0x101, { -1 } },
	{ "RetiPodAuthenticationSignature", 1, 0x101, { -1 } },
	{ "AckiPodAuthenticationStatus", 0, 0x101, { 1 } },
	{ NULL, 0, 0x0, { 0 } },
	{ NULL, 0, 0x0, { 0 } },
	{ NULL, 0, 0x0, { 0 } },
	{ "NotifyiPodStateChange", 1, 0x102, { 1 } },
	{ "GetiPodOptions", 0, 0x105, { 0 } },
	{ "RetiPodOptions", 1, 0x105, { 8 } },
	{ NULL, 0, 0x0, { 0 } },
	{ "GetAccessoryInfo", 1, 0x104, { -1 } },
	{ "RetAccessoryInfo", 0, 0x104, { -1 } },
	{ "GetiPodPreferences", 0, 0x105, { 1 } },
	{ "RetiPodPreferences", 1, 0x105, { 2 } },
	{ "SetiPodPreferences", 0, 0x105, { 3 } },
};

static struct ipod_cmd_desc ipod_display_cmds[] = {
	{ "ACK", 1, 0x100, { 2 } },
	{ "GetCurrentEQProfileIndex", 0, 0x100, { 0 } },
	{ "RetCurrentEQProfileIndex", 1, 0x100, { 4 } },
	{ "SetCurrentEQProfileIndex", 0, 0x100, { 5 } },
	{ "GetNumEQProfiles", 0, 0x100, { 0 } },
	{ "RetNumEQProfiles", 1, 0x100, { 4 } },
	{ "GetIndexedEQProfileName", 0, 0x100, { 4 } },
	{ "RetIndexedEQProfileName", 1, 0x100, { -1 } },
	{ "SetRemoteEventNotification", 0, 0x102, { 4 } },
	{ "RemoteEventNotification", 1, 0x102, { -1 } },
	{ "GetRemoteEventStatus", 0, 0x102, { 0 } },
	{ "RetRemoteEventStatus", 1, 0x102, { 4 } },
	{ "GetiPodStateInfo", 0, 0x102, { 1 } },
	{ "RetiPodStateInfo", 1, 0x102, { -1 } },
	{ "SetiPodStateInfo", 0, 0x102, { -1 } },
	{ "GetPlayStatus", 0, 0x102, { 0 } },
	{ "RetPlayStatus", 1, 0x102, { 0xd } },
	{ "SetCurrentPlayingTrack", 0, 0x102, { 4 } },
	{ "GetIndexedPlayingTrackInfo", 0, 0x102, { 7 } },
	{ "RetIndexedPlayingTrackInfo", 1, 0x102, { -1 } },
	{ "GetNumPlayingTracks", 0, 0x102, { 0 } },
	{ "RetNumPlayingTracks", 1, 0x102, { 4 } },
	{ "GetArtworkFormats", 0, 0x104, { 2 } },
	{ "RetArtworkFormats", 1, 0x104, { -1 } },
	{ "GetTrackArtworkData", 0, 0x104, { 0xc } },
	{ "RetTrackArtworkData", 1, 0x104, { -1 } },
	{ "GetPowerBatteryState", 0, 0x102, { 0 } },
	{ "RetPowerBatteryState", 1, 0x102, { 2 } },
	{ "GetSoundCheckState", 0, 0x102, { 0 } },
	{ "RetSoundCheckState", 1, 0x102, { 1 } },
	{ "SetSoundCheckState", 0, 0x102, { 2 } },
	{ "GetTrackArtworkTimes", 0, 0x104, { 0xc } },
	{ "RetTrackArtworkTimes", 1, 0x104, { -1 } },
};

static struct ipod_cmd_desc ipod_extended_cmds[] = {
	{ NULL, 0, 0x0, { 0 } },
	{ "Acknowledge", 1, 0x100, { 3 } },
	{ "GetCurrentPlayingTrackChapterInfo", 0, 0x106, { 0 } },
	{ "ReturnCurrentPlayingTrackChapterInfo", 1, 0x106, { 8 } },
	{ "SetCurrentPlayingTrackChapter", 0, 0x106, { 4 } },
	{ "GetCurrentPlayingTrackChapterPlayStatus", 0, 0x106, { 4 } },
	{ "ReturnCurrentPlayingTrackChapterPlayStatus", 1, 0x106, { 8 } },
	{ "GetCurrentPlayingTrackChapterName", 0, 0x106, { 4 } },
	{ "ReturnCurrentPlayingTrackChapterName", 1, 0x106, { -1 } },
	{ "GetAudiobookSpeed", 0, 0x106, { 0 } },
	{ "ReturnAudiobookSpeed", 1, 0x106, { 1 } },
	{ "SetAudiobookSpeed", 0, 0x106, { 1, 2 } },
	{ "GetIndexedPlayingTrackInfo", 0, 0x108, { 7 } },
	{ "ReturnIndexedPlayingTrackInfo", 1, 0x108, { -1 } },
	{ "GetArtworkFormats", 0, 0x10a, { 0 } },
	{ "RetArtworkFormats", 1, 0x10a, { -1 } },
	{ "GetTrackArtworkData", 0, 0x10a, { 0xa } },
	{ "RetTrackArtworkData", 1, 0x10a, { -1 } },
	{ "RequestProtocolVersion", 0, 0x100, { 0 } },
	{ "ReturnProtocolVersion", 1, 0x100, { 2 } },
	{ "RequestiPodName", 0, 0x100, { 0 } },
	{ "ReturniPodName", 1, 0x100, { -1 } },
	{ "ResetDBSelection", 0, 0x100, { 0 } },
	{ "SelectDBRecord", 0, 0x100, { 5 } },
	{ "GetNumberCategorizedDBRecords", 0, 0x100, { 1 } },
	{ "ReturnNumberCategorizedDBRecords", 1, 0x100, { 4 } },
	{ "RetrieveCategorizedDatabaseRecords", 0, 0x100, { 9 } },
	{ "ReturnCategorizedDatabaseRecords", 1, 0x100, { -1 } },
	{ "GetPlayStatus", 0, 0x100, { 0 } },
	{ "ReturnPlayStatus", 1, 0x100, { 9 } },
	{ "GetCurrentPlayingTrackIndex", 0, 0x100, { 0 } },
	{ "ReturnCurrentPlayingTrackIndex", 1, 0x100, { 4 } },
	{ "GetIndexedPlayingTrackTitle", 0, 0x100, { 4 } },
	{ "ReturnIndexedPlayingTrackTitle", 1, 0x100, { -1 } },
	{ "GetIndexedPlayingTrackArtistName", 0, 0x100, { 4 } },
	{ "ReturnIndexedPlayingTrackArtistName", 1, 0x100, { -1 } },
	{ "GetIndexedPlayingTrackAlbumName", 0, 0x100, { 4 } },
	{ "ReturnIndexedPlayingTrackAlbumName", 1, 0x100, { -1 } },
	{ "SetPlayStatusChangeNotification", 0, 0x100, { 1 } },
	{ "PlayStatusChangeNotification", 1, 0x100, { 1, 5 } },
	{ "PlayCurrentSelection", 0, 0x100, { 4 } },
	{ "PlayControl", 0, 0x100, { 1 } },
	{ "GetTrackArtworkTimes", 0, 0x10a, { 0xa } },
	{ "RetTrackArtworkTimes", 1, 0x10a, { -1 } },
	{ "GetShuffle", 0, 0x100, { 0 } },
	{ "ReturnShuffle", 1, 0x100, { 1 } },
	{ "SetShuffle", 0, 0x100, { 1, 2 } },
	{ "GetRepeat", 0, 0x100, { 0 } },
	{ "ReturnRepeat", 1, 0x100, { 1 } },
	{ "SetRepeat", 0, 0x100, { 1, 2 } },
	{ "SetDisplayImage", 0, 0x101, { -1 } },
	{ "GetMonoDisplayImageLimits", 0, 0x101, { 0 } },
	{ "ReturnMonoDisplayImageLimits", 1, 0x101, { -1 } },
	{ "GetNumPlayingTracks", 0, 0x101, { 0 } },
	{ "ReturnNumPlayingTracks", 1, 0x101, { 4 } },
	{ "SetCurrentPlayingTrack", 0, 0x101, { 4 } },
	{ "SelectSortDBRecord", 0, 0x101, { 6 } },
	{ "GetColorDisplayImageLimits", 0, 0x109, { 0 } },
	{ "ReturnColorDisplayImageLimits", 1, 0x109, { -1 } },
	{ "ResetDBSelectionHierarchy", 0, 0x10b, { 1 } },
	{ "GetDBiTunesInfo", 0, 0x10d, { 1 } },
	{ "RetDBiTunesInfo", 1, 0x10d, { -1 } },
	{ "GetUIDTrackInfo", 0, 0x10d, { -1 } },
	{ "RetUIDTrackInfo", 1, 0x10d, { -1 } },
	{ "GetDBTrackInfo", 0, 0x10d, { -1 } },
	{ "RetDBTrackInfo", 1, 0x10d, { -1 } },
	{ "GetPBTrackInfo", 0, 0x10d, { -1 } },
	{ "RetPBTrackInfo", 1, 0x10d, { -1 } },
};

static struct ipod_cmd_desc ipod_audio_cmds[] = {
	{ "AccAck", 0, 0x100, { 2 } },
	{ "IpodAck", 1, 0x100, { 2 } },
	{ "GetAccSampleRateCaps", 1, 0x100, { 0 } },
	{ "RetAccSampleRateCaps", 0, 0x100, { -1 } },
	{ "NewiPodTrackInfo", 1, 0x100, { 0xc } },
};

static struct ipod_lingo_desc ipod_lingoes[] = {
	{ "General", ipod_general_cmds, NELEM(ipod_general_cmds) },
	{ "Microphone", NULL, 0 },
	{ "Simple Remote", NULL, 0 },
	{ "Display Remote", ipod_display_cmds, NELEM(ipod_display_cmds) },
	{ "Extended Interface", ipod_extended_cmds, NELEM(ipod_extended_cmds) },
	{ "RF Transmitter", NULL, 0 },
	{ "USB Host Control", NULL, 0 },
	{ "RF Tuner", NULL, 0 },
	{ "Accessory Equalizer", NULL, 0 },
	{ NULL, NULL, 0 },
	{ "Digital Audio", ipod_audio_cmds, NELEM(ipod_audio_cmds) },
	{ NULL, NULL, 0 },
	{ "Storage", NULL, 0 },
};

static void ipod_dump_cmd(unsigned lingo, int cmd, unsigned ver, const unsigned char *data, int len)
{
	struct ipod_cmd_desc	*e;
	unsigned				i, k;
	int						bad, str, n;
	short					l;

	if (lingo >= NELEM(ipod_lingoes) || ipod_lingoes[lingo].name == NULL) {
		printf("--?-- cmd=%#x:%#x", lingo, cmd);
		if (len > 0) {
			printf(" data=");
			ipod_dump(data, len);
		}
		return;
	}
	if (cmd < 0 || cmd >= ipod_lingoes[lingo].ncmds || (e = &ipod_lingoes[lingo].cmds[cmd])->name == NULL) {
		printf("--?-- cmd=%s:%#x", ipod_lingoes[lingo].name, cmd);
		if (len > 0) {
			printf(" data=");
			ipod_dump(data, len);
		}
		return;
	}
	printf("%s", (e->flags & 1) ? "<----" : "---->");
	bad = 1;
	if (len > 0) {
		for (k = 0; (l = e->lens[k]) != 0 && k < NELEM(e->lens); k++) {
			if (-1 == l || len == l) {
				bad = 0;
				break;
			}
		}
	} else if (len == 0 && (e->lens[0] == 0 || e->lens[0] == -1))
		bad = 0;
	printf(" %s[%#x:%#x]", e->name, lingo, cmd);
	if (bad) {
		printf(" ****len=%d(should be", len);
		if (e->lens[0] != 0) {
			for (i = 0; e->lens[i] != 0 && i < NELEM(e->lens); i++) {
				if (e->lens[i] == -1)
					printf(" any");
				else
					printf(" %d", e->lens[i]);
			}
		} else
			printf(" 0");
		printf(")****");
	}
	if (ver < e->ver)
		printf(" CMD_VER=%d.%d,LINGO_VER=%d.%d", e->ver >> 8, e->ver & 0xff, ver >> 8, ver & 0xff);
	if (len <= 0)
		return;
	str = -1;
	putchar(':');
	if (!bad) {
		switch (lingo) {
		case 0:
			switch (cmd) {
			case 2:
			case 22:
			case 25:
			case 28:
			case 31:
				switch (data[0]) {
				case 0:
					printf("Success=OK");
					break;
				case 1:
					printf("ERROR=Unknown database category");
					break;
				case 2:
					printf("ERROR=Command failed");
					break;
				case 3:
					printf("ERROR=Out of resources");
					break;
				case 4:
					printf("ERROR=Bad parameter");
					break;
				case 5:
					printf("ERROR=Unknown ID");
					break;
				case 6:
					printf("pending=%ums", IPOD_BE32(UNALIGNED_RET32(&data[2])));
					break;
				case 7:
					printf("ERROR=Not authenticated");
					break;
				case 8:
					printf("ERROR=Bad authentication version");
					break;
				case 10:
					printf("ERROR=Certificate invalid");
					break;
				case 11:
					printf("ERROR=Certificate permissions invalid");
					break;
				default:
					printf("ERROR=%#x", data[0]);
					break;
				}
				printf("(%#x)", data[0]);
				if (len > 1) {
					if (data[1] >= NELEM(ipod_general_cmds) || ipod_general_cmds[data[1]].name == NULL)
						printf(" cmd=%#x", data[1]);
					else
						printf(" cmd=%s", ipod_general_cmds[data[1]].name);
				}
				break;
			case 8:
			case 12:
				str = 0;
				break;
			case 14:
				str = 4;
				break;
			default:
				bad = 1;
				break;
			}
			break;
		case 3:
			if (cmd != 0)
				goto unknown;
			switch (data[0]) {
			case 0:
				printf("Success=OK");
				break;
			case 2:
				printf("ERROR=Command failed");
				break;
			case 3:
				printf("ERROR=Out of resources");
				break;
			case 4:
				printf("ERROR=Bad parameter");
				break;
			case 5:
				printf("ERROR=Unknown ID");
				break;
			default:
				printf("ERROR=%#x", data[0]);
				break;
			}
			printf("(%#x)", data[0]);
			if (data[1] >= NELEM(ipod_display_cmds) || ipod_display_cmds[data[1]].name == NULL)
				printf(" cmd=%#x", data[1]);
			else
				printf(" cmd=%s", ipod_display_cmds[data[1]].name);
			break;
		case 4:
			switch (cmd) {
			case 1:
				switch (data[0]) {
				case 0:
					printf("Success=OK");
					break;
				case 1:
					printf("ERROR=Unknown database category");
					break;
				case 2:
					printf("ERROR=Command failed");
					break;
				case 3:
					printf("ERROR=Out of resources");
					break;
				case 4:
					printf("ERROR=Bad parameter");
					break;
				case 5:
					printf("ERROR=Unknown ID");
					break;
				case 7:
					printf("Accessory not authenticated");
					break;
				default:
					printf("ERROR=%#x", data[0]);
					break;
				}
				printf("(%#x)", data[0]);
				{
					int c = IPOD_BE16(UNALIGNED_RET16(&data[1]));

					if (c >= NELEM(ipod_extended_cmds) || ipod_extended_cmds[c].name == NULL)
						printf(" cmd=%#x", c);
					else
						printf(" cmd=%s", ipod_extended_cmds[c].name);
				}
				break;
			case 33:
			case 35:
			case 37:
				str = 0;
				break;
			case 13:
				switch (data[0]) {
				case 1:
				case 5:
				case 6:
					str = 1;
					break;
				case 3:
				case 4:
					str = 4;
					break;
				case 0:
				case 2:
				case 7:
					bad = 1;
					break;
				default:
					bad = 1;
					break;
				}
				break;
			case 27:
				str = 4;
				break;
			default:
				bad = 1;
				break;
			}
			break;
		case 10:
			if (cmd != 0)
				goto unknown;
			switch (data[0]) {
			case 0:
				printf("Success=OK");
				break;
			case 2:
				printf("ERROR=Command failed");
				break;
			case 3:
				printf("ERROR=Out of resources");
				break;
			case 4:
				printf("ERROR=Bad parameter");
				break;
			case 5:
				printf("ERROR=Unknown ID");
				break;
			case 7:
				printf("Accessory not authenticated");
				break;
			default:
				printf("ERROR=%#x", data[0]);
				break;
			}
			printf("(%#x)", data[0]);
			if (data[1] >= NELEM(ipod_audio_cmds) || ipod_audio_cmds[data[1]].name == NULL)
				printf(" cmd=%#x", data[1]);
			else
				printf(" cmd=%s", ipod_audio_cmds[data[1]].name);
			break;
		unknown:
			bad = 1;
			break;
		default:
			bad = 1;
			break;
		}
	}
	if (str >= 0) {
		if (str > 0) {
			ipod_dump(data, len > str ? str : len);
			if (str < len)
				putchar(' ');
		}
		if (str < len) {
			printf("\"");
			for (n = str; n < len; n++) {
				if (data[n] >= ' ' && data[n] <= '~')
					putchar(data[n]);
				else if (data[n] < ' ')
					printf("\\%#o", data[n]);
				else
					printf("\\x%02x", data[n]);
			}
			printf("\"");
		}
	} else if (bad) {
		printf(" data=");
		ipod_dump(data, len);
	}
}

void ipod_dump(const void *buf, int n)
{
	const unsigned char		*p = buf;

	while (n-- != 0) {
		printf("%02X", *p++);
		if (n != 0)
			putchar(' ');
	}
}

static int ipod_checksum(const unsigned char *p, int len)
{
	unsigned char			sum;

	sum = 0;
	switch (len & 7) {
	case 0:
		do {
			sum += *p++;
	case 7:
			sum += *p++;
	case 6:
			sum += *p++;
	case 5:
			sum += *p++;
	case 4:
			sum += *p++;
	case 3:
			sum += *p++;
	case 2:
			sum += *p++;
	case 1:
			sum += *p++;
		} while ((len -= 8) > 0);
	}
	return (unsigned char)-sum;
}

void ipod_dump_packet(struct ipod_dev *dev, const unsigned char *buf, unsigned len)
{
	unsigned				i, n, start, lingo, cmd;
	int						ver;
	unsigned char			cks;

	i = 0;
	printf("PKT(");
	if (len <= i)
		goto done;
	if (buf[i++] != 0x55) {
		printf("nosync");
		goto fail;
	}
	if (len <= i)
		goto done;
	n = buf[i++];
	if (n == 0 && len > i + 1) {
		n = (buf[i] << 8) + buf[i + 1];
		i += 2;
	}
	if (n == 0 || n >= len)
		goto small;
	printf("n=%-3d", n + i + 1);
	if ((cks = ipod_checksum(buf + 1, n + i)) != 0) {
		printf("bad_cksum=%02X", cks);
		goto fail;
	}
	start = i;
	if (len > i)
		lingo = buf[i++];
	if (len <= i)
		goto done;
	ver = -1;
	cmd = buf[i++];
	if (lingo == 4 && len > i)
		cmd = (cmd << 8) | buf[i++];
	switch (lingo) {
	case 0:
		if (dev->flags & 1)
			ver = dev->genver;
		break;
	case 3:
		ver = dev->dispver;
		break;
	case 4:
		if (dev->flags & 2)
			ver = dev->extver;
		break;
	case 10:
		if (dev->extver > 0x109)
			ver = dev->audver;
		break;
	}
	ipod_dump_cmd(lingo, cmd, ver, buf + i, n - (i - start));
	goto done;
small:
	printf("small");
fail:
	i = 0;
done:
	if (i == 0) {
		printf("[[");
		ipod_dump(buf, len);
		printf("]]");
	}
	printf(")");
}
