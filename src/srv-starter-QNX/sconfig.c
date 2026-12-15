#include "srv-starter.h"

struct sconfig {
    unsigned pad00[7];
    unsigned value1c;
    unsigned pad20[2];
    unsigned value28;
    unsigned count2c;
    unsigned count30;
    unsigned value34;
    unsigned value38;
    unsigned value3c;
    unsigned block40[2];
    unsigned block48[2];
    unsigned block50[2];
    unsigned block58[2];
    unsigned pad60;
    unsigned value64;
    unsigned value68;
    unsigned index6c;
    unsigned pad70;
    unsigned value74;
    unsigned value78;
    unsigned index7c;
};

extern struct sconfig *sconfig __asm__("d_0804e600");

unsigned *sconfig_block40(void)
{
    return sconfig->block40;
}

unsigned *sconfig_block48(void)
{
    return sconfig->block48;
}

unsigned *sconfig_block50(void)
{
    return sconfig->block50;
}

unsigned *sconfig_block58(void)
{
    return sconfig->block58;
}

unsigned sconfig_value1c(void)
{
    return sconfig->value1c;
}

unsigned sconfig_value28(void)
{
    return sconfig->value28;
}

unsigned sconfig_value3c(void)
{
    return sconfig->value3c;
}

unsigned sconfig_count2c(void)
{
    return sconfig->count2c;
}

unsigned sconfig_count30(void)
{
    return sconfig->count30;
}

unsigned sconfig_value38(void)
{
    return sconfig->value38;
}

unsigned sconfig_value34(void)
{
    return sconfig->value34;
}

void sconfig_setValue64(unsigned value)
{
    sconfig->value64 = value;
}

void sconfig_setValue68(unsigned value)
{
    sconfig->value68 = value;
}

unsigned sconfig_value64(void)
{
    return sconfig->value64;
}

unsigned sconfig_value68(void)
{
    return sconfig->value68;
}

unsigned sconfig_index6c(void)
{
    return sconfig->index6c;
}

void sconfig_setValue74(unsigned value)
{
    sconfig->value74 = value;
}

void sconfig_setValue78(unsigned value)
{
    sconfig->value78 = value;
}

unsigned sconfig_value74(void)
{
    return sconfig->value74;
}

unsigned sconfig_value78(void)
{
    return sconfig->value78;
}

unsigned sconfig_next6c(void)
{
    if (sconfig->index6c < sconfig->count30) {
        sconfig->index6c++;
    }
    return sconfig->index6c;
}

unsigned sconfig_prev6c(void)
{
    if (sconfig->index6c != 0) {
        sconfig->index6c--;
    }
    return sconfig->index6c;
}

unsigned sconfig_next7c(void)
{
    if (sconfig->index7c < sconfig->count2c) {
        sconfig->index7c++;
    }
    return sconfig->index7c;
}

unsigned sconfig_prev7c(void)
{
    if (sconfig->index7c != 0) {
        sconfig->index7c--;
    }
    return sconfig->index7c;
}
