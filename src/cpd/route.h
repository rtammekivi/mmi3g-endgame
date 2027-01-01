#ifndef CPD_ROUTE_H
#define CPD_ROUTE_H

#include <stddef.h>
#include <stdint.h>

#include "aa.h"

#define ROUTE_UPDATE 0x5201
#define ROUTE_MANEUVER 0x5202
#define ROUTE_TURNS 256

struct route_turn {
	int index;
	int type;
	int left_hand;
	char road[96];
};

struct route {
	int state;
	int next;
	int dist;
	int dest_m;
	int dest_s;
	char road[96];
	struct route_turn turn[ROUTE_TURNS];
};

void route_reset(struct route *r);
int route_guidance(const struct route *r, struct aa_nav *nav);
int route_message(struct route *r, uint16_t id, const uint8_t *body, size_t len, struct aa_nav *nav);

#endif
