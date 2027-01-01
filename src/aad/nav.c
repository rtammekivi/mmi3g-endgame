#include "nav.h"

#include <stdio.h>
#include <string.h>

#include "rgi.h"

static char last[5][300];

static void nav_text(char *dst, size_t cap, const char *src)
{
	size_t i;

	for (i = 0; i + 1 < cap && src[i]; i++)
		dst[i] = (unsigned char)src[i] < 0x20 ? ' ' : src[i];
	dst[i] = 0;
}

static void nav_line(nav_send *say, int kind, const char *line)
{
	if (!strcmp(last[kind], line))
		return;
	if (kind == 0)
		memset(last, 0, sizeof(last));
	snprintf(last[kind], sizeof(last[kind]), "%s", line);
	say(line);
}

static void nav_turn(nav_send *say, const uint8_t *rgi, int n, const char *road)
{
	char line[300], text[100];
	int i, len = snprintf(line, sizeof(line), "NAVTURN ");

	for (i = 0; i < n; i++)
		len += snprintf(line + len, sizeof(line) - len, i ? ",%u" : "%u", rgi[i]);
	nav_text(text, sizeof(text), road);
	snprintf(line + len, sizeof(line) - len, " %s\n", text);
	nav_line(say, 1, line);
}

void nav_reset(void)
{
	memset(last, 0, sizeof(last));
}

void nav_lines(const struct aa_nav *nav, nav_send *say)
{
	static struct aa_nav turn;
	static int rht = 1, dist = -1;
	char line[160], text[120];
	uint8_t rgi[RGI_MAX];

	if (nav->has & AA_NAV_STATUS) {
		snprintf(line, sizeof(line), "NAVSTATUS %d\n", nav->status);
		nav_line(say, 0, line);
		if (nav->status == AA_NAV_REROUTING)
			nav_turn(say, rgi, rgi_recalc(rgi), "");
		if (nav->status != AA_NAV_ACTIVE)
			memset(&turn, 0, sizeof(turn));
	}
	if (nav->has & AA_NAV_TURN) {
		if (nav->maneuver != turn.maneuver || strcmp(nav->road, turn.road))
			dist = -1;
		turn = *nav;
	}
	if (nav->has & AA_NAV_DIST)
		dist = nav->dist_m;
	if ((nav->has & AA_NAV_TURN) || ((nav->has & AA_NAV_DIST) && rgi_is_destination(turn.maneuver))) {
		rgi_road(turn.maneuver, turn.exit, turn.angle, turn.road, text, sizeof(text));
		nav_turn(say, rgi, rgi_maneuver(turn.maneuver, turn.exit, turn.angle, dist, &rht, rgi), text);
	}
	if (nav->has & AA_NAV_DIST) {
		snprintf(line, sizeof(line), "NAVDIST %d\n", nav->dist_m);
		nav_line(say, 2, line);
	}
	if (nav->has & AA_NAV_DEST) {
		snprintf(line, sizeof(line), "NAVDEST %d %d\n", nav->dest_m, nav->dest_s);
		nav_line(say, 3, line);
	}
	if (nav->has & AA_NAV_ROAD) {
		nav_text(text, sizeof(text), nav->cur_road);
		snprintf(line, sizeof(line), "NAVROAD %s\n", text);
		nav_line(say, 4, line);
	}
}
