#include "rgi.h"

#include <stdio.h>

#include "aa.h"

static const uint8_t sector_max[15] = { 9, 15, 21, 28, 33, 40, 46, 53, 60, 65, 72, 77, 85, 90, 99 };

uint8_t rgi_roundabout_dir(int percent)
{
	int s;

	for (s = 0; s < 15 && percent > sector_max[s]; s++)
		;
	s = s < 15 ? s + 1 : 0;
	return (uint8_t)(((s << 4) - 128) & 0xf0);
}

static int put2(uint8_t *out, int sym, int dir)
{
	out[0] = (uint8_t)sym;
	out[1] = (uint8_t)dir;
	return 2;
}

static int has_angle(int angle)
{
	return angle > 0 && angle < 360;
}

static int roundabout(uint8_t *out, int exit, int angle, int rht, int entry)
{
	int n = 0, k, a, i, j, pos;
	uint8_t d, exit_dir;

	if (!has_angle(angle)) {
		if (exit <= 0)
			return 0;
		angle = exit >= 4 ? 300 : exit * 90;
	}
	pos = angle * 100 / 360;
	exit_dir = rgi_roundabout_dir(rht ? pos : 100 - pos);
	out[n++] = rht ? RGI_ROUNDABOUT_RHT : RGI_ROUNDABOUT_LHT;
	out[n++] = exit_dir;
	if (entry)
		out[n++] = 0x80;
	for (i = 1; i < exit && n < RGI_MAX; i++) {
		k = rht ? i : exit - i;
		a = angle * k / exit;
		pos = a * 100 / 360;
		d = rgi_roundabout_dir(rht ? pos : 100 - pos);
		if (d == exit_dir || d == 0x80)
			continue;
		for (j = 2; j < n && out[j] != d; j++)
			;
		if (j < n)
			continue;
		out[n++] = d;
	}
	return n;
}

int rgi_recalc(uint8_t *out)
{
	return put2(out, RGI_RECALC_ROUTE, 0x00);
}

static int is_roundabout(int maneuver)
{
	return (maneuver >= AA_MAN_ROUNDABOUT_ENTER && maneuver <= AA_MAN_ROUNDABOUT_CCW_ANGLE) ||
	       (maneuver >= AA_MAN_ROUNDABOUT_ENTER_CW && maneuver <= AA_MAN_ROUNDABOUT_EXIT_CCW);
}

int rgi_is_destination(int maneuver)
{
	return maneuver >= AA_MAN_DESTINATION && maneuver <= AA_MAN_DESTINATION_RIGHT;
}

void rgi_road(int maneuver, int exit, int angle, const char *road, char *dst, size_t cap)
{
	if (is_roundabout(maneuver) && exit > 0 && !has_angle(angle))
		snprintf(dst, cap, *road ? "Exit %d: %s" : "Exit %d", exit, road);
	else
		snprintf(dst, cap, "%s", road);
}

int rgi_maneuver(int maneuver, int exit, int angle, int dist, int *rht, uint8_t *out)
{
	int n;

	switch (maneuver) {
	case AA_MAN_KEEP_LEFT:
	case AA_MAN_FORK_LEFT:
		n = put2(out, RGI_FORK_2, 0x40);
		out[n++] = 0xff;
		return n;
	case AA_MAN_KEEP_RIGHT:
	case AA_MAN_FORK_RIGHT:
		n = put2(out, RGI_FORK_2, 0xc0);
		out[n++] = 0xff;
		return n;
	case AA_MAN_SLIGHT_LEFT:
	case AA_MAN_ON_RAMP_SLIGHT_LEFT:
		return put2(out, RGI_TURN, 0x20);
	case AA_MAN_SLIGHT_RIGHT:
	case AA_MAN_ON_RAMP_SLIGHT_RIGHT:
		return put2(out, RGI_TURN, 0xe0);
	case AA_MAN_LEFT:
	case AA_MAN_ON_RAMP_LEFT:
	case AA_MAN_FERRY_BOAT_LEFT:
	case AA_MAN_FERRY_TRAIN_LEFT:
		return put2(out, RGI_TURN, 0x40);
	case AA_MAN_RIGHT:
	case AA_MAN_ON_RAMP_RIGHT:
	case AA_MAN_FERRY_BOAT_RIGHT:
	case AA_MAN_FERRY_TRAIN_RIGHT:
		return put2(out, RGI_TURN, 0xc0);
	case AA_MAN_SHARP_LEFT:
	case AA_MAN_ON_RAMP_SHARP_LEFT:
		return put2(out, RGI_TURN, 0x60);
	case AA_MAN_SHARP_RIGHT:
	case AA_MAN_ON_RAMP_SHARP_RIGHT:
		return put2(out, RGI_TURN, 0xa0);
	case AA_MAN_U_TURN_LEFT:
	case AA_MAN_ON_RAMP_U_TURN_LEFT:
		return put2(out, RGI_UTURN, 0x40);
	case AA_MAN_U_TURN_RIGHT:
	case AA_MAN_ON_RAMP_U_TURN_RIGHT:
		return put2(out, RGI_UTURN, 0xc0);
	case AA_MAN_OFF_RAMP_SLIGHT_LEFT:
	case AA_MAN_OFF_RAMP_LEFT:
		n = put2(out, RGI_EXIT_LEFT, 0x40);
		out[n++] = 0x40;
		return n;
	case AA_MAN_OFF_RAMP_SLIGHT_RIGHT:
	case AA_MAN_OFF_RAMP_RIGHT:
		n = put2(out, RGI_EXIT_RIGHT, 0xc0);
		out[n++] = 0xc0;
		return n;
	case AA_MAN_MERGE_LEFT:
		return put2(out, RGI_CHANGE_LANE, 0x40);
	case AA_MAN_MERGE_RIGHT:
		return put2(out, RGI_CHANGE_LANE, 0xc0);
	case AA_MAN_ROUNDABOUT_ENTER_CW:
	case AA_MAN_ROUNDABOUT_ENTER_CCW:
		*rht = maneuver == AA_MAN_ROUNDABOUT_ENTER_CCW;
		return put2(out, RGI_PREPARE_ROUNDABOUT, 0x00);
	case AA_MAN_ROUNDABOUT_ENTER:
		return put2(out, RGI_PREPARE_ROUNDABOUT, 0x00);
	case AA_MAN_ROUNDABOUT_CW:
	case AA_MAN_ROUNDABOUT_CW_ANGLE:
		*rht = 0;
		n = roundabout(out, exit, angle, 0, 1);
		return n ? n : put2(out, RGI_PREPARE_ROUNDABOUT, 0x00);
	case AA_MAN_ROUNDABOUT_CCW:
	case AA_MAN_ROUNDABOUT_CCW_ANGLE:
		*rht = 1;
		n = roundabout(out, exit, angle, 1, 1);
		return n ? n : put2(out, RGI_PREPARE_ROUNDABOUT, 0x00);
	case AA_MAN_ROUNDABOUT_EXIT_CW:
	case AA_MAN_ROUNDABOUT_EXIT_CCW:
		*rht = maneuver == AA_MAN_ROUNDABOUT_EXIT_CCW;
		n = roundabout(out, exit, angle, *rht, 0);
		if (n)
			return n;
		break;
	case AA_MAN_ROUNDABOUT_EXIT:
		n = roundabout(out, exit, angle, *rht, 0);
		if (n)
			return n;
		break;
	case AA_MAN_STRAIGHT:
		return put2(out, RGI_TURN, 0x00);
	case AA_MAN_DESTINATION:
	case AA_MAN_DESTINATION_STRAIGHT:
	case AA_MAN_DESTINATION_LEFT:
	case AA_MAN_DESTINATION_RIGHT:
		if (dist < 0 || dist > RGI_ARRIVED_METERS)
			return put2(out, RGI_NEAR_DESTINATION, 0x00);
		out[0] = RGI_ARRIVED;
		return 1;
	}
	return put2(out, RGI_FOLLOW_STREET, 0xff);
}
