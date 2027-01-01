#include "route.h"

#include <limits.h>
#include <string.h>

#include "iap2/iap2_wire.h"

enum { NO_ROUTE = 0, ROUTE_SET = 1, ARRIVED = 2, REROUTING = 5 };
enum { U_STATE = 1, U_ROAD = 3, U_DEST_S = 6, U_DEST_M = 7, U_DIST = 10, U_LIST = 13 };
enum { M_INDEX = 1, M_TYPE = 3, M_ROAD = 4, M_SIDE = 8 };
enum { ROUNDABOUT_EXIT_1 = 28, ROUNDABOUT_EXIT_19 = 46 };

static int number(const struct iap2_param *p)
{
	uint64_t v = 0;
	size_t i;

	for (i = 0; i < p->len; i++)
		v = v >> 31 ? INT_MAX : v << 8 | p->data[i];
	return v > INT_MAX ? INT_MAX : (int)v;
}

static void text(const struct iap2_param *p, char *dst, size_t cap)
{
	size_t n = 0;

	while (n < p->len && p->data[n])
		n++;
	if (n >= cap) {
		n = cap - 1;
		while (n && (p->data[n] & 0xc0) == 0x80)
			n--;
	}
	memcpy(dst, p->data, n);
	dst[n] = 0;
}

static int maneuver(int type, int left_hand)
{
	static const uint8_t map[] = {
		[1] = AA_MAN_LEFT, [2] = AA_MAN_RIGHT, [3] = AA_MAN_STRAIGHT,
		[9] = AA_MAN_STRAIGHT, [10] = AA_MAN_DESTINATION, [11] = AA_MAN_DEPART,
		[12] = AA_MAN_DESTINATION, [13] = AA_MAN_KEEP_LEFT, [14] = AA_MAN_KEEP_RIGHT,
		[15] = AA_MAN_FERRY_BOAT, [16] = AA_MAN_FERRY_BOAT, [17] = AA_MAN_FERRY_BOAT,
		[20] = AA_MAN_LEFT, [21] = AA_MAN_RIGHT,
		[22] = AA_MAN_OFF_RAMP_LEFT, [23] = AA_MAN_OFF_RAMP_RIGHT,
		[24] = AA_MAN_DESTINATION_LEFT, [25] = AA_MAN_DESTINATION_RIGHT, [27] = AA_MAN_DESTINATION,
		[47] = AA_MAN_SHARP_LEFT, [48] = AA_MAN_SHARP_RIGHT,
		[49] = AA_MAN_SLIGHT_LEFT, [50] = AA_MAN_SLIGHT_RIGHT,
		[51] = AA_MAN_STRAIGHT, [52] = AA_MAN_KEEP_LEFT, [53] = AA_MAN_KEEP_RIGHT,
	};

	if (type >= ROUNDABOUT_EXIT_1 && type <= ROUNDABOUT_EXIT_19)
		return left_hand ? AA_MAN_ROUNDABOUT_CW : AA_MAN_ROUNDABOUT_CCW;
	switch (type) {
	case 4:
	case 18:
	case 19:
	case 26:
		return left_hand ? AA_MAN_U_TURN_RIGHT : AA_MAN_U_TURN_LEFT;
	case 6:
		return left_hand ? AA_MAN_ROUNDABOUT_ENTER_CW : AA_MAN_ROUNDABOUT_ENTER_CCW;
	case 7:
		return left_hand ? AA_MAN_ROUNDABOUT_EXIT_CW : AA_MAN_ROUNDABOUT_EXIT_CCW;
	case 8:
		return left_hand ? AA_MAN_OFF_RAMP_LEFT : AA_MAN_OFF_RAMP_RIGHT;
	}
	return type > 0 && type < (int)sizeof(map) ? map[type] : AA_MAN_UNKNOWN;
}

void route_reset(struct route *r)
{
	int i;

	memset(r, 0, sizeof(*r));
	r->next = r->dist = r->dest_m = r->dest_s = -1;
	for (i = 0; i < ROUTE_TURNS; i++)
		r->turn[i].index = -1;
}

int route_guidance(const struct route *r, struct aa_nav *nav)
{
	const struct route_turn *t = r->next < 0 ? NULL : &r->turn[r->next % ROUTE_TURNS];

	if (r->state == NO_ROUTE)
		return 0;
	memset(nav, 0, sizeof(*nav));
	nav->has = AA_NAV_STATUS;
	nav->status = r->state == REROUTING ? AA_NAV_REROUTING : AA_NAV_ACTIVE;
	if (nav->status == AA_NAV_REROUTING)
		return 1;
	if (t && t->index == r->next) {
		nav->has |= AA_NAV_TURN;
		nav->maneuver = maneuver(t->type, t->left_hand);
		if (t->type >= ROUNDABOUT_EXIT_1 && t->type <= ROUNDABOUT_EXIT_19)
			nav->exit = t->type - ROUNDABOUT_EXIT_1 + 1;
		strcpy(nav->road, t->road);
		if (r->dist >= 0) {
			nav->has |= AA_NAV_DIST;
			nav->dist_m = r->dist;
		}
	}
	if (r->dest_m >= 0 && r->dest_s >= 0) {
		nav->has |= AA_NAV_DEST;
		nav->dest_m = r->dest_m;
		nav->dest_s = r->dest_s;
	}
	if (r->road[0]) {
		nav->has |= AA_NAV_ROAD;
		strcpy(nav->cur_road, r->road);
	}
	return 1;
}

static int update(struct route *r, const uint8_t *body, size_t len, struct aa_nav *nav)
{
	struct iap2_param p;
	size_t at = 0;
	int state = -1;

	while (iap2_param_next(body, len, &at, &p) > 0) {
		if (!p.len)
			continue;
		switch (p.id) {
		case U_STATE: state = number(&p); break;
		case U_ROAD: text(&p, r->road, sizeof(r->road)); break;
		case U_DEST_S: r->dest_s = number(&p); break;
		case U_DEST_M: r->dest_m = number(&p); break;
		case U_DIST: r->dist = number(&p); break;
		case U_LIST:
			if (p.len >= 2)
				r->next = p.data[0] << 8 | p.data[1];
			if (r->state == NO_ROUTE)
				r->state = ROUTE_SET;
			break;
		}
	}
	if (state == NO_ROUTE || state == ARRIVED) {
		route_reset(r);
		memset(nav, 0, sizeof(*nav));
		nav->has = AA_NAV_STATUS;
		nav->status = AA_NAV_INACTIVE;
		return 1;
	}
	if (state > 0)
		r->state = state;
	return route_guidance(r, nav);
}

static int turn(struct route *r, const uint8_t *body, size_t len, struct aa_nav *nav)
{
	struct route_turn t;
	struct iap2_param p;
	size_t at = 0;

	memset(&t, 0, sizeof(t));
	t.index = -1;
	while (iap2_param_next(body, len, &at, &p) > 0) {
		if (!p.len)
			continue;
		switch (p.id) {
		case M_INDEX: t.index = number(&p); break;
		case M_TYPE: t.type = number(&p); break;
		case M_ROAD: text(&p, t.road, sizeof(t.road)); break;
		case M_SIDE: t.left_hand = number(&p) == 1; break;
		}
	}
	if (t.index < 0)
		return 0;
	r->turn[t.index % ROUTE_TURNS] = t;
	return t.index == r->next && route_guidance(r, nav);
}

int route_message(struct route *r, uint16_t id, const uint8_t *body, size_t len, struct aa_nav *nav)
{
	if (iap2_params_validate(body, len) < 0)
		return 0;
	return id == ROUTE_UPDATE ? update(r, body, len, nav) : id == ROUTE_MANEUVER ? turn(r, body, len, nav) : 0;
}
