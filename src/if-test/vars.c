/* cflags: -O2 -fno-delayed-branch -fomit-frame-pointer -fno-regmove */
#include <arpa/inet.h>
#include <ctype.h>
#include <errno.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/startup.h>
#include <sys/syspage.h>
#include <unistd.h>
#include "if-test.h"
#include "startup_info.h"

#define MAX_VARS 128
#define ADDRESS_SIZE 16
#define CS_BMB_VARS (_CS_VENDOR + 1)

struct var {
	const char *name;
	const char *value;
};

struct ifaddrs {
	struct ifaddrs *ifa_next;
	char *ifa_name;
	unsigned ifa_flags;
	struct sockaddr *ifa_addr;
};

extern int getifaddrs(struct ifaddrs **list);
extern void freeifaddrs(struct ifaddrs *list);
extern char *inet_ntoa_r(struct in_addr address, char *buffer, int size);
extern void err(int status, const char *format, ...) __attribute__((__noreturn__));
extern void errx(int status, const char *format, ...) __attribute__((__noreturn__));
extern void warn(const char *format, ...);

static unsigned dip_switch = 0x100;
static struct var vars[MAX_VARS] = { { "IP" }, { "OS" }, { "SERVER" } };
static unsigned flash_size;
static unsigned board;
static char bmb_vars[1024];

static char *get_ip(const char *ifname, unsigned *address)
{
	struct ifaddrs *list;
	struct ifaddrs *ifa;
	struct sockaddr_in *sin;
	char *ip = NULL;

	*address = INADDR_NONE;
	if (getifaddrs(&list) != 0)
		return NULL;
	for (ifa = list; ifa != NULL; ifa = ifa->ifa_next) {
		sin = (struct sockaddr_in *)ifa->ifa_addr;
		if ((ifa->ifa_flags & (IFF_UP | IFF_LOOPBACK | IFF_POINTOPOINT)) != IFF_UP)
			continue;
		if (sin == NULL || sin->sin_family != AF_INET)
			continue;
		if (options.ifname != NULL && strcmp(ifa->ifa_name, options.ifname) != 0)
			continue;
		*address = sin->sin_addr.s_addr;
		ip = malloc(ADDRESS_SIZE);
		if (inet_ntoa_r(sin->sin_addr, ip, ADDRESS_SIZE) == NULL) {
#line 99 "d:/JFelleisen/p4/qnx/hb/Util/if-test/Trunk/src/vars.c"
			fprintf(stderr, "%s [%s:%d]\n", strerror(errno), __FILE__, __LINE__);
			free(ip);
			return NULL;
		}
		break;
	}
	freeifaddrs(list);
	return ip;
}

static char *get_release(void)
{
	int size = confstr(_CS_RELEASE, NULL, 0);
	char *release = malloc(size);
	int i;
	int j;

	if (release == NULL) {
#line 121
		fprintf(stderr, "unable to allocate memory [%s:%d]\n", __FILE__, __LINE__);
		return NULL;
	}
	if (confstr(_CS_RELEASE, release, size) == 0) {
#line 126
		fprintf(stderr, "%s [%s:%d]\n", strerror(errno), __FILE__, __LINE__);
		free(release);
		return NULL;
	}
	for (i = 0, j = 0; i < size; i++) {
		if (release[i] != '.')
			release[j++] = release[i];
	}
	return release;
}

static char *get_server(const char *config, unsigned address)
{
	char line[256];
	char network[256];
	char host[256];
	struct in_addr net;
	struct in_addr mask;
	struct in_addr server_address;
	unsigned bits;
	char *p;
	int lineno = 0;
	char *server = NULL;
	int count;
	FILE *file = fopen(options.config, "r");

	if (file == NULL) {
		warn("%s", options.config);
		return NULL;
	}
	while (fgets(line, sizeof(line), file) != NULL) {
		lineno++;
		p = strchr(line, '#');
		if (p == NULL)
			p = strchr(line, '\n');
		if (p != NULL)
			*p = '\0';
		count = sscanf(line, "%[0123456789.]/%d %[0123456789.]", network, &bits, host);
		if (count < 0)
			continue;
		if (count != 3)
			goto syntax;
		if (!inet_aton(network, &net))
			goto syntax;
		if (!inet_aton(host, &server_address) || bits > 32)
			goto syntax;
		mask.s_addr = htonl(-1 << (32 - bits));
		if ((address & mask.s_addr) != (net.s_addr & mask.s_addr))
			continue;
		server = malloc(ADDRESS_SIZE);
		if (inet_ntoa_r(server_address, server, ADDRESS_SIZE) == NULL) {
#line 178
			fprintf(stderr, "%s [%s:%d]\n", strerror(errno), __FILE__, __LINE__);
			free(server);
			return NULL;
		}
		break;
syntax:
		fprintf(stderr, "%s, line %d: syntax error\n", options.config, lineno);
	}
	return server;
}

static struct startup_header *map_startup_header(void)
{
	struct asinfo_entry *as = SYSPAGE_ENTRY(asinfo);
	int count = _syspage_ptr->asinfo.entry_size / sizeof(*as);
	struct startup_header *header;
	unsigned long start = 0;
	int i;

	for (i = 0; i < count; i++) {
		start = as[i].start;
		if (strcmp(SYSPAGE_ENTRY(strings)->data + as[i].name, "startup") == 0)
			break;
	}
	if (i >= count)
		errx(1, "can't locate startup in syspage asinfo");
	header = mmap(NULL, sizeof(*header), PROT_READ, MAP_PHYS | MAP_SHARED, NOFD, start);
	if (header == MAP_FAILED)
		err(1, "can't map startup header @0x%x", start);
	if (header->signature != STARTUP_HDR_SIGNATURE)
		errx(1, "unexpected signature of startup header @0x%x: 0x%lx", start, header->signature);
	return header;
}

void set_var(struct var *var)
{
	unsigned i;

	if (var == NULL) {
#line 241
		fprintf(stderr, "NULL pointer error [%s:%d]\n", __FILE__, __LINE__);
		exit(-1);
	}
	for (i = 0; i < MAX_VARS - 1; i++) {
		if (vars[i].name == NULL) {
			vars[i].name = var->name;
			vars[i].value = var->value;
			break;
		}
		if (strcmp(vars[i].name, var->name) == 0) {
			vars[i].value = var->value;
			break;
		}
	}
}

void add_var(const char *name, const char *value)
{
	struct var var = { name, strdup(value) };

	set_var(&var);
}

static void parse_startup_info(void)
{
	struct startup_header *header = map_startup_header();
	union startup_record *record = (union startup_record *)header->info;
	union startup_record *end = (union startup_record *)((char *)header + sizeof(*header));
	struct flash_chip *flash;
	struct flash_chip *last;
	char text[128];
	char number[12];

	while (record < end) {
		if (record->hdr.size == 0)
			break;
		switch (record->hdr.type) {
		case STARTUP_INFO_IFS_TAG:
			snprintf(text, sizeof(text), "%x", record->tag.tag);
			add_var("IFS_TAG", text);
			break;
		case STARTUP_INFO_CLOCK:
		case STARTUP_INFO_CLOCK_OLD:
			snprintf(text, sizeof(text), "%d", record->clock.peripheral);
			add_var("PERI_CLK", text);
			snprintf(text, sizeof(text), "%d", record->clock.core);
			add_var("CORE_CLK", text);
			break;
		case STARTUP_INFO_BOARD:
			board = record->board.type << 8 | record->board.revision;
			snprintf(text, sizeof(text), record->board.revision ? "%4x.%02X" : "%04x", record->board.type, record->board.revision);
			add_var("BOARD", text);
			break;
		case STARTUP_INFO_FLASH:
			flash = record->flash.chips;
			last = (struct flash_chip *)((char *)record + record->hdr.size);
			for (; flash < last; flash++) {
				if ((flash->start & 0xff) == 1) {
					snprintf(number, sizeof(number) - 1, "0x%lx", flash->start & ~0xff);
					add_var("FLASHSTART", number);
					flash_size = flash->size >> 20;
					ltoa(flash_size, number, 10);
					add_var("FLASHSIZE", number);
					break;
				}
			}
			break;
		}
		record = (union startup_record *)((char *)record + record->hdr.size);
	}
}

static int parse_bmb_var(char *text, struct var *var)
{
	char *p;

	if (text == NULL || var == NULL)
		return -1;
	p = strchr(text, '=');
	if (p != NULL) {
		var->value = p + 1;
		*p = '\0';
	} else {
		var->value = NULL;
	}
	var->name = text;
	if (strcmp("DIP", var->name) == 0)
		dip_switch = strtoul(var->value, NULL, 16);
	return 0;
}

static void parse_bmb_vars(void)
{
	struct var var;
	char *p;
	int length;

	if (confstr(CS_BMB_VARS, bmb_vars, sizeof(bmb_vars)) == 0)
		return;
	for (p = bmb_vars; *p != '\0'; p++) {
		if (*p == '\n')
			*p = '\0';
	}
	for (p = bmb_vars; (length = strlen(p)) != 0; p += length + 1) {
		if (parse_bmb_var(p, &var) == 0)
			set_var(&var);
	}
}

void init_vars(void)
{
	char text[1024];
	unsigned address;
	int i;

	vars[0].value = get_ip(options.ifname, &address);
	vars[1].value = get_release();
	vars[2].value = get_server(options.config, address);
	parse_startup_info();
	parse_bmb_vars();
	for (i = 0; vars[i].name != NULL; i++) {
		if (vars[i].value == NULL)
			continue;
		snprintf(text, sizeof(text), "%s=%s", vars[i].name, vars[i].value);
		if (putenv(strdup(text)) != 0) {
#line 471
			fprintf(stderr, "%s [%s:%d]\n", strerror(errno), __FILE__, __LINE__);
		}
	}
}

const char *lookup_var(const char *name, int length)
{
	const char *p;
	int i;

	if (name == NULL) {
#line 488
		fprintf(stderr, "NULL pointer error [%s:%d]\n", __FILE__, __LINE__);
		return NULL;
	}
	for (i = 0; (p = vars[i].name) != NULL; i++) {
		if (strncmp(p, name, length) == 0 && p[length] == '\0')
			return vars[i].value;
	}
	return NULL;
}

char *substitute(const char *text)
{
	char *result = NULL;
	unsigned size = 0;
	unsigned used = 0;
	unsigned length;
	unsigned needed;
	const char *end;
	const char *start;
	const char *next;
	const char *part;
	char last;
	char open;
	unsigned grown;
	char c;
	int brace;

	if (text == NULL) {
#line 519
		fprintf(stderr, "NULL pointer error [%s:%d]\n", __FILE__, __LINE__);
		return NULL;
	}
	end = text + strlen(text);
	for (start = text; start < end; start = next) {
		if (*start == '$') {
			next = start + 1;
			open = *next;
			if (open == '{')
				next++;
			while (next < end && ((c = *next) == '_' || isalnum(c)))
				next++;
			brace = open == '{';
			if (brace && next < end)
				next++;
			part = lookup_var(start + brace + 1, next - start - 2 * brace - 1);
			if (part == NULL)
				return NULL;
			length = strlen(part);
		} else {
			last = '\0';
			next = start;
			while (next < end && ((c = *next) != '$' || last == '\\')) {
				last = c;
				next++;
			}
			part = start;
			length = next - start;
		}
		if (length != 0) {
			needed = used + length + 1;
			if (needed > size) {
				grown = size * 2;
				size = needed;
				if (size < grown)
					size = grown;
				result = realloc(result, size);
				if (result == NULL) {
#line 565
					fprintf(stderr, "unable to allocate memory [%s:%d]\n", __FILE__, __LINE__);
					return NULL;
				}
			}
			if (result == NULL) {
#line 572
				fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
				return NULL;
			}
			memcpy(result + used, part, length);
			used += length;
		}
	}
	result = result ? realloc(result, used + 1) : malloc(1);
	if (result == NULL) {
#line 583
		fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
		return NULL;
	}
	result[used] = '\0';
	return result;
}

char **substitute_args(int argc, char **argv)
{
	char **args = calloc(argc + 1, sizeof(*args));
	int i;

	if (argv == NULL) {
#line 605
		fprintf(stderr, "null pointer error [%s:%d]\n", __FILE__, __LINE__);
		return NULL;
	}
	if (args == NULL) {
#line 611
		fprintf(stderr, "unable to allocate memory [%s:%d]\n", __FILE__, __LINE__);
		return NULL;
	}
	for (i = 0; i < argc; i++)
		args[i] = substitute(argv[i]);
	return args;
}

void dump_vars(void)
{
	int i;

	printf("\n");
	for (i = 0; vars[i].name != NULL; i++)
		printf("    %-7s = %s\n", vars[i].name, vars[i].value ? vars[i].value : "");
	printf("\n");
}

unsigned get_board(void)
{
	return board;
}

unsigned get_dip(void)
{
	return dip_switch;
}

unsigned get_flash_size(void)
{
	return flash_size;
}
