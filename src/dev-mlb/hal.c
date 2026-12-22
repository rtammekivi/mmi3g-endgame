#include <errno.h>
#include <gulliver.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/slog.h>
#include "trace.h"
#include "thread.h"
#include "options.h"
#include "fpga.h"
#include "hal.h"
#include "device.h"

#define FEATURE_SWAP	0x00000001

#define MODULE_SIZE					32
#define MODULE_BASE(n)				((unsigned)regs + ((n) + 1) * MODULE_SIZE)

#define REG(base, offset)			(*(volatile unsigned *)((base) + (offset)))
#define rFPGA_MLB_CONTROL(base)			REG(base, 0x00)
#define rFPGA_MLB_VERSION(base)			REG(base, 0x1c)
#define rFPGA_MLB_MOD_DATA(base)		REG(base, 0x00)
#define rFPGA_MLB_MOD_TAG(base)			REG(base, 0x04)
#define rFPGA_MLB_MOD_CHANNEL(base)		REG(base, 0x08)
#define rFPGA_MLB_MOD_CONFIG(base)		REG(base, 0x0c)
#define rFPGA_MLB_MOD_DEBUG1(base)		REG(base, 0x10)
#define rFPGA_MLB_MOD_DEBUG2(base)		REG(base, 0x14)
#define rFPGA_MLB_MOD_INT_SOURCE(base)	REG(base, 0x18)
#define rFPGA_MLB_MOD_INT_ENABLE(base)	REG(base, 0x1c)

typedef struct {
	struct sigevent			*event;
	unsigned				base;
	DEVICE					*dev;
} HAL_MODULE;

typedef struct {
	unsigned				version;
	unsigned				mask;
	int						features;
} HAL_VERSION;

static const HAL_VERSION versions[] = {
	{ 0x55010000, 0xffff0000, 0 },
	{ 0x55020000, 0xffff0000, FEATURE_SWAP },
	{ 0x57010000, 0xffff0000, FEATURE_SWAP },
};

static unsigned char *regs;
static unsigned module_count;
static unsigned int_count;
static HAL_MODULE *modules;
static int features = -1;
static int int_id = -1;

unsigned halGetVersion(void)
{
	unsigned i, version = 0;

	for (i = 0; i < 4; i++) {
		rFPGA_MLB_VERSION(regs) = i;
		version |= rFPGA_MLB_VERSION(regs) << (24 - i * 8);
	}
	return version;
}

unsigned halGetDateCode(void)
{
	unsigned i, code = 0;

	for (i = 0; i < 4; i++) {
		rFPGA_MLB_VERSION(regs) = i + 4;
		code |= rFPGA_MLB_VERSION(regs) << (24 - i * 8);
	}
	return code;
}

int halInit(void)
{
	unsigned i, version;
	int ret = -1;

	if (fpgaAttach(options.vendor, options.device, options.offset, options.max_modules * MODULE_SIZE + 64,
			options.bar, (void **)&regs) != 0) {
		TRACE_LOG(_SLOG_ERROR, "dev-mlb: Problem attaching to PCI card");
	} else {
		version = halGetVersion();
		if (options.irq == -1)
			options.irq = fpgaGetIrq();
		TRACE_LOG(_SLOG_INFO, "dev-mlb: Core version:    %08X", version);
		TRACE_LOG(_SLOG_INFO, "dev-mlb: Core date code:  %08X", halGetDateCode());
		TRACE_LOG(_SLOG_INFO, "dev-mlb: PCI mem address: 0x%X", regs);
		TRACE_LOG(_SLOG_INFO, "dev-mlb: PCI int vector:  %u", options.irq);
		for (i = 0; i < 3; i++) {
			if (versions[i].version == (version & versions[i].mask)) {
				features = versions[i].features;
				break;
			}
		}
		if (features == -1) {
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Wrong core version (%08X)", halGetVersion());
			for (i = 0; i < 3; i++)
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: Supported core version (%08X)", versions[i].version);
		} else {
			module_count = 0;
			for (;;) {
				if ((rFPGA_MLB_MOD_CONFIG(MODULE_BASE(module_count)) >> 24) == 0)
					break;
				if (module_count < options.max_modules)
					module_count++;
				else {
					TRACE_LOG(_SLOG_ERROR, "dev-mlb: Maximum of %u supported FPGA modules reached",
						options.max_modules);
					break;
				}
			}
			modules = malloc(module_count * sizeof(HAL_MODULE));
			if (modules == NULL) {
				TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't allocate HAL parameter array");
			} else {
				for (i = 0; i < module_count; i++) {
					modules[i].base = MODULE_BASE(i);
					modules[i].event = NULL;
					modules[i].dev = NULL;
				}
				ret = 0;
			}
		}
	}
	return ret;
}

void halDestroy(void)
{
	if (modules != NULL)
		free(modules);
}

static const struct sigevent *halInterrupt(void *area, int id)
{
	unsigned i;

	int_count++;
	for (i = 0; i < module_count; i++) {
		if (modules[i].event != NULL && (rFPGA_MLB_MOD_INT_SOURCE(modules[i].base) & 1) != 0) {
			if (modules[i].dev != NULL)
				modules[i].dev->int_count++;
			rFPGA_MLB_MOD_INT_ENABLE(modules[i].base) &= ~1;
			return modules[i].event;
		}
	}
	return NULL;
}

int halAttachInterrupt(void)
{
	int_id = InterruptAttach(options.irq, halInterrupt, NULL, 0, _NTO_INTR_FLAGS_TRK_MSK | _NTO_INTR_FLAGS_PROCESS);
	if (int_id != -1) {
		TRACE_LOG(_SLOG_INFO, "dev-mlb: Interrupt handler attached");
		return 0;
	}
	TRACE_LOG(_SLOG_ERROR, "dev-mlb: Can't attach interrupt handler");
	return -1;
}

void halDetachInterrupt(void)
{
	unsigned i;

	InterruptDisable();
	for (i = 0; i < module_count; i++) {
		rFPGA_MLB_MOD_INT_ENABLE(modules[i].base) &= ~1;
		rFPGA_MLB_MOD_INT_SOURCE(modules[i].base) = 1;
	}
	InterruptEnable();
	if (int_id != -1) {
		if (InterruptDetach(int_id) == -1)
			TRACE_LOG(_SLOG_ERROR, "dev-mlb: Error in detaching interrupt ('%s')", strerror(errno));
	}
	TRACE_LOG(_SLOG_INFO, "dev-mlb: Interrupt handler detached");
}

unsigned halGetIntCount(void)
{
	return int_count;
}

void halSetEvent(unsigned mod, struct sigevent *event, DEVICE *dev)
{
	InterruptDisable();
	modules[mod].event = event;
	modules[mod].dev = dev;
	InterruptEnable();
}

void halClearEvent(unsigned mod)
{
	InterruptDisable();
	modules[mod].event = NULL;
	InterruptEnable();
}

void halDisableInterrupt(unsigned mod)
{
	InterruptDisable();
	rFPGA_MLB_MOD_INT_ENABLE(modules[mod].base) &= ~1;
	InterruptEnable();
}

void halEnableInterrupt(unsigned mod)
{
	InterruptDisable();
	rFPGA_MLB_MOD_INT_SOURCE(modules[mod].base) = 1;
	rFPGA_MLB_MOD_INT_ENABLE(modules[mod].base) |= 1;
	InterruptEnable();
}

unsigned halGetModuleCount(void)
{
	return module_count;
}

unsigned halGetModuleType(unsigned mod)
{
	return rFPGA_MLB_MOD_CONFIG(modules[mod].base) >> 24;
}

unsigned halGetBufferCount(unsigned mod)
{
	return (rFPGA_MLB_MOD_CONFIG(modules[mod].base) >> 16) & 0xff;
}

unsigned halGetBufferSize(unsigned mod)
{
	return (rFPGA_MLB_MOD_CONFIG(modules[mod].base) & 0xffff) * 4;
}

unsigned halGetChannel(unsigned mod)
{
	return rFPGA_MLB_MOD_CHANNEL(modules[mod].base);
}

void halSetChannel(unsigned mod, unsigned channel)
{
	rFPGA_MLB_MOD_CHANNEL(modules[mod].base) = channel;
}

unsigned halGetTag(unsigned mod)
{
	return rFPGA_MLB_MOD_TAG(modules[mod].base);
}

void halSetTag(unsigned mod, unsigned tag)
{
	rFPGA_MLB_MOD_TAG(modules[mod].base) = tag;
}

void halReadData(unsigned mod, unsigned count, unsigned *buf)
{
	if (buf != NULL) {
		while (count > 0) {
			*buf = rFPGA_MLB_MOD_DATA(modules[mod].base);
			if (features & FEATURE_SWAP)
				ENDIAN_SWAP32(buf);
			buf++;
			count--;
		}
	}
}

void halWriteData(unsigned mod, unsigned count, unsigned *buf)
{
	unsigned value;

	if (buf != NULL) {
		while (count > 0) {
			value = *buf;
			if (features & FEATURE_SWAP)
				value = ENDIAN_RET32(value);
			rFPGA_MLB_MOD_DATA(modules[mod].base) = value;
			buf++;
			count--;
		}
	}
}

unsigned halReadWord(unsigned mod)
{
	return rFPGA_MLB_MOD_DATA(modules[mod].base);
}

void halWriteWord(unsigned mod, unsigned value)
{
	rFPGA_MLB_MOD_DATA(modules[mod].base) = value;
}

unsigned halGetDebug1(unsigned mod)
{
	return rFPGA_MLB_MOD_DEBUG1(modules[mod].base);
}

unsigned halGetDebug2(unsigned mod)
{
	return rFPGA_MLB_MOD_DEBUG2(modules[mod].base);
}

void halReset(void)
{
	TRACE_LOG(_SLOG_INFO, "dev-mlb: Reset");
	rFPGA_MLB_CONTROL(regs) |= 3;
	threadSleepUs(10000);
	rFPGA_MLB_CONTROL(regs) &= ~1;
	threadSleepUs(500000);
	rFPGA_MLB_CONTROL(regs) &= ~2;
}

void halResetInic(void)
{
	TRACE_LOG(_SLOG_INFO, "dev-mlb: INIC reset");
	rFPGA_MLB_CONTROL(regs) |= 1;
	threadSleepUs(10000);
	rFPGA_MLB_CONTROL(regs) &= ~1;
}

void halResetCore(void)
{
	TRACE_LOG(_SLOG_INFO, "dev-mlb: FPFA core reset");
	rFPGA_MLB_CONTROL(regs) |= 2;
	threadSleepUs(10000);
	rFPGA_MLB_CONTROL(regs) &= ~2;
}

void halDumpRegisters(unsigned mod)
{
	TRACE_LOG(_SLOG_ERROR, "dev-mlb: MLB register dump for module %u:", mod);
	TRACE_LOG(_SLOG_ERROR, "dev-mlb:    rFPGA_MLB_MOD_CONFIG     = 0x%08X", rFPGA_MLB_MOD_CONFIG(modules[mod].base));
	TRACE_LOG(_SLOG_ERROR, "dev-mlb:    rFPGA_MLB_MOD_DEBUG1     = 0x%08X", rFPGA_MLB_MOD_DEBUG1(modules[mod].base));
	TRACE_LOG(_SLOG_ERROR, "dev-mlb:    rFPGA_MLB_MOD_DEBUG2     = 0x%08X", rFPGA_MLB_MOD_DEBUG2(modules[mod].base));
	TRACE_LOG(_SLOG_ERROR, "dev-mlb:    rFPGA_MLB_MOD_INT_SOURCE = 0x%08X", rFPGA_MLB_MOD_INT_SOURCE(modules[mod].base));
	TRACE_LOG(_SLOG_ERROR, "dev-mlb:    rFPGA_MLB_MOD_INT_ENABLE = 0x%08X", rFPGA_MLB_MOD_INT_ENABLE(modules[mod].base));
}
