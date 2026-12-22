#include <ctype.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "dcmdvideo.h"
#include "i2c.h"
#include "videoctrl.h"

#define CTRL_Z 26

enum {
    OPTION_DEVICE_NAME,
    OPTION_COUNT,
    OPTION_INDEX,
    OPTION_TYPE,
    OPTION_I2C_DEVICE,
    OPTION_I2C_ADDRESS,
    OPTION_SOURCES,
    OPTION_CONNECT,
    OPTION_INPUT,
    OPTION_INIT,
    OPTION_CAPTURE_INDEX,
    OPTION_FPGA_INDEX,
    OPTION_PRIORITY
};

extern const Saa7113 defaultSaa7113 __asm__("d_08046150");
extern const Saa7118 defaultSaa7118 __asm__("d_08045f20");
extern const Adv7179 defaultAdv7179 __asm__("d_08045d4c");
extern const Adv7180 defaultAdv7180 __asm__("d_08045a24");
extern const GfCapture defaultGf __asm__("d_08045a18");
extern const FpgaCapture defaultFpga __asm__("d_08045a0c");
extern char *optionNames[] __asm__("d_080483a4");

#define FPGA_GPO_ADDRESS 0x40
#define FPGA_GPO_REGISTER 0x59
#define FPGA_SOURCE(control) ((*(control) & 0xf0) >> 4)

int isInRange(int value, int min, int max)
{
    if (value < min)
        return 0;
    if (value > max)
        return 0;
    return 1;
}

Parameter *checkParameter(Parameter *parameter, int size, int min, int max)
{
    if (size == sizeof(Parameter) && parameter != NULL && isInRange(parameter->processor, 0, config.count - 1)
        && isInRange(parameter->value, min, max))
        return parameter;
    return NULL;
}

Parameter *checkSource(Parameter *parameter, int size)
{
    int max;

    if (size == sizeof(Parameter) && parameter != NULL && isInRange(parameter->processor, 0, config.count - 1)) {
        if (config.processors[parameter->processor].type == VP_SAA7113)
            max = config.processors[parameter->processor].u.saa7113.sources - 1;
        else if (config.processors[parameter->processor].type == VP_SAA7118)
            max = config.processors[parameter->processor].u.saa7118.sources - 1;
        else if (config.processors[parameter->processor].type == VP_ADV7180)
            max = config.processors[parameter->processor].u.adv7180.sources - 1;
        else if (config.processors[parameter->processor].type == VP_FPGA)
            max = config.processors[parameter->processor].u.fpga.sources - 1;
        else if (config.processors[parameter->processor].type == VP_GF)
            max = config.processors[parameter->processor].u.gf.sources - 1;
        else
            max = 0;
        if (isInRange(parameter->value, 0, max))
            return parameter;
    }
    return NULL;
}

int unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;

    if ((ret = iofunc_unblock_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return ret;
    return _RESMGR_DEFAULT;
}

static int updateProcessors(void)
{
    VideoProcessorType type;
    unsigned i;
    int fd;
    int address;

    for (i = 0; i < config.count; i++) {
        Settings *set = &settings[i];

        type = config.processors[i].type;
        if (type == VP_SAA7113) {
            Saa7113 *saa = &config.processors[i].u.saa7113;

            fd = saa->fd;
            address = saa->address;
            if (set->changed & CHANGED_BRIGHTNESS) {
                if (!writeI2CRegister(fd, address, 10, set->brightness + 128))
                    return EIO;
                logDebug("VP%d: brightness changed to %d ", i, set->brightness);
            }
            if (set->changed & CHANGED_CONTRAST) {
                if (!writeI2CRegister(fd, address, 11, (set->contrast + 128) / 2))
                    return EIO;
                logDebug("VP%d: contrast changed to %d", i, set->contrast);
            }
            if (set->changed & CHANGED_SATURATION) {
                if (!writeI2CRegister(fd, address, 12, (set->saturation + 128u) / 2))
                    return EIO;
                logDebug("VP%d: saturation changed to %d", i, set->saturation);
            }
            if (set->changed & CHANGED_HUE) {
                if (!writeI2CRegister(fd, address, 13, set->hue))
                    return EIO;
                logDebug("VP%d: hue changed to %d", i, set->hue);
            }
            if (set->changed & CHANGED_STANDARD) {
                if (set->standard != STANDARD_PAL && set->standard != STANDARD_NTSC)
                    return EINVAL;
                logDebug("VP%d: standard changed to %d", i, set->standard);
            }
            if (set->changed & CHANGED_SOURCE) {
                saa->inputs[set->source][0] &= 0x0f;
                saa->registers[2] = (saa->registers[2] & 0xf0) | (saa->inputs[set->source][0] & 0x0f);
                if (!writeI2CRegister(fd, address, 2, saa->registers[2]))
                    return EIO;
                if (saa->inputs[set->source][1])
                    saa->registers[9] &= 0x7f;
                else
                    saa->registers[9] |= 0x80;
                if (!writeI2CRegister(fd, address, 9, saa->registers[9]))
                    return EIO;
                logDebug("VP%d: source changed to %d", i, set->source);
            }
        } else if (type == VP_SAA7118) {
            Saa7118 *saa = &config.processors[i].u.saa7118;

            fd = saa->fd;
            address = saa->address;
            if (set->changed & CHANGED_BRIGHTNESS) {
                if (!writeI2CRegister(fd, address, 10, set->brightness + 128))
                    return EIO;
                logDebug("VP%d: brightness changed to %d", i, set->brightness);
            }
            if (set->changed & CHANGED_CONTRAST) {
                if (!writeI2CRegister(fd, address, 11, (set->contrast + 128) / 2))
                    return EIO;
                logDebug("VP%d: contrast changed to %d", i, set->contrast);
            }
            if (set->changed & CHANGED_SATURATION) {
                if (!writeI2CRegister(fd, address, 12, (set->saturation + 128u) / 2))
                    return EIO;
                logDebug("VP%d: saturation changed to %d", i, set->saturation);
            }
            if (set->changed & CHANGED_HUE) {
                if (!writeI2CRegister(fd, address, 13, set->hue))
                    return EIO;
                logDebug("VP%d: hue changed to %d", i, set->hue);
            }
            if (set->changed & CHANGED_STANDARD) {
                if (set->standard != STANDARD_PAL && set->standard != STANDARD_NTSC)
                    return EINVAL;
                logDebug("VP%d: standard changed to %d", i, set->standard);
            }
            if (set->changed & CHANGED_SOURCE) {
                saa->registers[2] = saa->inputs[set->source][0];
                if (!writeI2CRegister(fd, address, 2, saa->registers[2]))
                    return EIO;
                saa->registers[4] = saa->inputs[set->source][1];
                if (!writeI2CRegister(fd, address, 4, saa->registers[4]))
                    return EIO;
                saa->registers[9] = saa->inputs[set->source][2];
                if (!writeI2CRegister(fd, address, 9, saa->registers[9]))
                    return EIO;
                saa->registers[14] = saa->inputs[set->source][3];
                if (!writeI2CRegister(fd, address, 14, saa->registers[14]))
                    return EIO;
                saa->registers[41] = saa->inputs[set->source][4];
                if (!writeI2CRegister(fd, address, 41, saa->registers[41]))
                    return EIO;
            }
            logDebug("VP%d: source changed to %d", i, set->source);
        } else if (type == VP_GF) {
            gf_vcap_t *vcap = &config.processors[i].u.gf.vcap;

            if (set->changed & CHANGED_BRIGHTNESS) {
                gf_vcap_set_brightness(*vcap, set->brightness);
                logDebug("VP%d: brightness changed to %d", i, set->brightness);
            }
            if (set->changed & CHANGED_CONTRAST) {
                gf_vcap_set_contrast(*vcap, set->contrast);
                logDebug("VP%d: contrast changed to %d", i, set->contrast);
            }
            if (set->changed & CHANGED_SATURATION) {
                gf_vcap_set_saturation(*vcap, set->saturation);
                logDebug("VP%d: saturation changed to %d", i, set->saturation);
            }
            if (set->changed & CHANGED_SOURCE) {
                gf_vcap_set_input_source(*vcap, set->source);
                logDebug("VP%d: source changed to %d", i, set->source);
            }
            if (set->changed & CHANGED_STANDARD) {
                switch (set->standard) {
                case STANDARD_PAL:
                    logDebug("VP%d: standard changed to PAL", i);
                    break;
                case STANDARD_NTSC:
                    logDebug("VP%d: standard changed to NTSC", i);
                    break;
                case STANDARD_RGB:
                    gf_vcap_set_sync_values(*vcap, 212, 31, 1055, 0);
                    logDebug("VP%d: standard changed to RGB", i);
                    break;
                default:
                    return EINVAL;
                }
            }
            if (set->changed & CHANGED_VIEWPORT) {
                gf_vcap_set_input_viewport(*vcap, set->x, set->y, set->x + set->w - 1, set->y + set->h - 1);
                logDebug("VP%d: input viewport changed to     x1: %d", i, set->x);
                logDebug("VP%d: input viewport changed to     y1: %d", i, set->y);
                logDebug("VP%d: input viewport changed to  width: %d", i, set->w);
                logDebug("VP%d: input viewport changed to height: %d", i, set->h);
            }
            if (set->changed & CHANGED_DIMENSION) {
                gf_vcap_set_input_dimensions(*vcap, set->width, set->height);
                logDebug("VP%d: input dimension changed to %d", i, set->width);
                logDebug("VP%d: input dimension changed to %d", i, set->height);
            }
            if (set->changed & CHANGED_CAPTURE) {
                if (set->capture) {
                    gf_vcap_enable(*vcap);
                    logDebug("VP%d: vcap enabled", i);
                } else {
                    gf_vcap_disable(*vcap);
                    logDebug("VP%d: vcap disabled", i);
                }
            }
            if (set->changed & CHANGED_MODE) {
                switch (set->mode) {
                case MODE_BOB:
                    gf_vcap_set_flags(*vcap, GF_VCAP_FLAG_BOB);
                    logDebug("VP%d: mode changed to BOB", i);
                    break;
                case MODE_WEAVE:
                    gf_vcap_set_flags(*vcap, GF_VCAP_FLAG_WEAVE);
                    logDebug("VP%d: mode changed to WEAVE", i);
                    break;
                case MODE_ODD_ONLY:
                    gf_vcap_set_flags(*vcap, GF_VCAP_FLAG_ODD_ONLY);
                    logDebug("VP%d: mode changed to ODD ONLY", i);
                    break;
                default:
                    return EINVAL;
                }
            }
            if (gf_vcap_update(*vcap, 0) != GF_ERR_OK)
                logError("VP%d: vcap update failed", i);
        } else if (type == VP_ADV7179) {
            Adv7179 *adv = &config.processors[i].u.adv7179;

            fd = adv->fd;

            if (set->changed & CHANGED_STANDARD) {
                if (set->standard == STANDARD_PAL) {
                    int reg;

                    for (reg = 1; reg <= 32; reg++) {
                        if (adv->pal[reg] >= 0 && !writeI2CRegister(fd, adv->address, reg - 1, adv->pal[reg])) {
                            logError("error initializing VP%d (7179)", i);
                            return -1;
                        }
                    }
                    logDebug("VP%d: standard changed to %d", i, set->standard);
                } else if (set->standard == STANDARD_NTSC) {
                    int reg;

                    for (reg = 1; reg <= 32; reg++) {
                        if (adv->ntsc[reg] >= 0 && !writeI2CRegister(fd, adv->address, reg - 1, adv->ntsc[reg])) {
                            logError("error initializing VP%d (7179)", i);
                            return -1;
                        }
                    }
                    logDebug("VP%d: standard changed to %d", i, set->standard);
                } else {
                    return EINVAL;
                }
            }
        } else if (type == VP_ADV7180) {
            Adv7180 *adv = &config.processors[i].u.adv7180;

            fd = adv->fd;
            address = adv->address;

            if (set->changed & CHANGED_BRIGHTNESS) {
                if (!writeI2CRegister(fd, address, 10, set->brightness))
                    return EIO;
                logDebug("VP%d: brightness changed to %d", i, set->brightness);
            }
            if (set->changed & CHANGED_CONTRAST) {
                if (!writeI2CRegister(fd, address, 8, set->contrast + 128))
                    return EIO;
                logDebug("VP%d: contrast changed to %d", i, set->contrast);
            }
            if (set->changed & CHANGED_SATURATION) {
                if (!writeI2CRegister(fd, address, 227, set->saturation + 128))
                    return EIO;
                if (!writeI2CRegister(fd, address, 228, set->saturation + 128))
                    return EIO;
                logDebug("VP%d: saturation changed to %d", i, set->saturation);
            }
            if (set->changed & CHANGED_HUE) {
                if (!writeI2CRegister(fd, address, 11, set->hue))
                    return EIO;
                logDebug("VP%d: hue changed to %d", i, set->hue);
            }
            if (set->changed & CHANGED_STANDARD) {
                if (set->standard != STANDARD_PAL && set->standard != STANDARD_NTSC)
                    return EINVAL;
                logDebug("VP%d: standard changed to %d", i, set->standard);
            }
            if (set->changed & CHANGED_SOURCE) {
                adv->registers[0] = adv->inputs[set->source][0];
                if (!writeI2CRegister(fd, address, 0, adv->registers[0]))
                    return EIO;
                adv->registers[88] = adv->inputs[set->source][1];
                if (!writeI2CRegister(fd, address, 88, adv->registers[88]))
                    return EIO;
                logDebug("VP%d: source changed to %d", i, set->source);
            }
        } else if (type == VP_FPGA) {
            FpgaCapture *fpga = &config.processors[i].u.fpga;
            int tries;

            if (set->changed & CHANGED_SOURCE) {
                if (fpga->sources > set->source) {
                    if (set->source == 0) {
                        if (!writeI2CRegister(-1, FPGA_GPO_ADDRESS, FPGA_GPO_REGISTER, 0x11)) {
                            logDebug("Couldn't set the gpo pin of the 7180 with address 0x40");
                            return EIO;
                        }
                    } else if (!writeI2CRegister(-1, FPGA_GPO_ADDRESS, FPGA_GPO_REGISTER, 0x10)) {
                        logDebug("Couldn't set the gpo pin of the 7180 with address 0x40");
                        return EIO;
                    }
                    for (tries = 0; FPGA_SOURCE(fpga->control) != set->source && tries <= 2; tries++) {
                        *fpga->control = set->source & 0x0f;
                        usleep(6);
                    }
                    if (FPGA_SOURCE(fpga->control) == set->source)
                        logDebug("VP%d: source changed to %d", i, set->source);
                    else
                        logDebug("VP%d: couldn't select source %d", i, set->source);
                } else {
                    logDebug("VP%d: couldn't select source %d", i, set->source);
                }
            }
        }
        set->changed = 0;
    }
    return EOK;
}

int handleDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int ret = EOK;
    int size;
    void *data = NULL;
    int valid;
    Parameter *parameter;
    Parameter *checked;
    InputViewport *viewport;
    Dimension *dimension;
    uint8_t value = 0;
    int status;

    if ((status = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return status;
    data = _DEVCTL_DATA(msg->i);
    if (data == NULL)
        return EINVAL;
    size = msg->i.nbytes;
    switch ((unsigned)msg->i.dcmd) {
    case DCMD_VIDEO_STANDARD: {
        Parameter *standard;

        parameter = data;
        standard = NULL;
        if (size == sizeof(*parameter) && isInRange(parameter->processor, 0, config.count - 1)) {
            if (parameter->value == STANDARD_PAL || parameter->value == STANDARD_NTSC)
                standard = parameter;
            else if (parameter->value == STANDARD_RGB && config.processors[parameter->processor].type == VP_GF)
                standard = parameter;
        }
        if (standard != NULL) {
            settings[standard->processor].standard = standard->value;
            settings[standard->processor].changed |= CHANGED_STANDARD;
            ret = EOK;
        }
        break;
    }
    case DCMD_VIDEO_SOURCE:
        parameter = data;
        checked = checkSource(parameter, size);
        if (checked != NULL) {
            settings[checked->processor].source = checked->value;
            settings[checked->processor].changed |= CHANGED_SOURCE;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_BRIGHTNESS:
        parameter = data;
        checked = checkParameter(parameter, size, -128, 127);
        if (checked != NULL) {
            settings[checked->processor].brightness = checked->value;
            settings[checked->processor].changed |= CHANGED_BRIGHTNESS;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_CONTRAST:
        parameter = data;
        checked = checkParameter(parameter, size, -128, 127);
        if (checked != NULL) {
            settings[checked->processor].contrast = checked->value;
            settings[checked->processor].changed |= CHANGED_CONTRAST;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_SATURATION:
        parameter = data;
        checked = checkParameter(parameter, size, -128, 127);
        if (checked != NULL) {
            settings[checked->processor].saturation = checked->value;
            settings[checked->processor].changed |= CHANGED_SATURATION;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_HUE:
        parameter = checkParameter(data, size, -128, 127);
        if (parameter != NULL) {
            settings[parameter->processor].hue = parameter->value;
            settings[parameter->processor].changed |= CHANGED_HUE;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_CAPTURE:
        parameter = data;
        checked = checkParameter(parameter, size, 0, 128);
        if (checked != NULL) {
            settings[checked->processor].capture = checked->value;
            settings[checked->processor].changed |= CHANGED_CAPTURE;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_MODE:
        parameter = data;
        valid = size == sizeof(*parameter) && isInRange(parameter->processor, 0, config.count - 1);
        if (valid) {
            settings[parameter->processor].mode = parameter->value;
            settings[parameter->processor].changed |= CHANGED_MODE;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_INPUT_VIEWPORT:
        viewport = data;
        valid = size == sizeof(*viewport) && isInRange(viewport->processor, 0, config.count - 1);
        if (valid) {
            settings[viewport->processor].x = viewport->x;
            settings[viewport->processor].y = viewport->y;
            settings[viewport->processor].w = viewport->w;
            settings[viewport->processor].h = viewport->h;
            settings[viewport->processor].changed |= CHANGED_VIEWPORT;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_INPUT_DIMENSION:
        dimension = data;
        valid = size == sizeof(*dimension) && isInRange(dimension->processor, 0, config.count - 1);
        if (valid) {
            settings[dimension->processor].width = dimension->w;
            settings[dimension->processor].height = dimension->h;
            settings[dimension->processor].changed |= CHANGED_DIMENSION;
            ret = EOK;
        }
        break;
    case DCMD_VIDEO_RESERVED:
        break;
    case DCMD_VIDEO_STATUS:
        parameter = data;
        checked = checkSource(parameter, size);
        if (checked != NULL) {
            if (config.processors[checked->processor].type == VP_SAA7113) {
                Saa7113 *saa = &config.processors[checked->processor].u.saa7113;

                if (!readI2C(saa->fd, saa->address, 31, &value, 1)) {
                    ret = EIO;
                    break;
                }
                parameter->value = ret;
                if (value & 0x40) {
                    parameter->value |= STATUS_NO_SIGNAL;
                } else {
                    parameter->value |= STATUS_SIGNAL;
                    if (value & 0x01)
                        parameter->value |= STATUS_LOCKED;
                    if (value & 0x20)
                        parameter->value |= STATUS_60HZ;
                    parameter->value |= STATUS_ANY_STANDARD;
                }
                logDebug("VP%d: status of the SAF7113 0x%08x", checked->processor, parameter->value);
            } else if (config.processors[checked->processor].type == VP_SAA7118) {
                Saa7118 *saa = &config.processors[checked->processor].u.saa7118;

                if (!readI2C(saa->fd, saa->address, 30, &value, 1)) {
                    ret = EIO;
                    break;
                }
                parameter->value = ret;
                if (value & 0x40) {
                    parameter->value |= STATUS_NO_SIGNAL;
                } else {
                    parameter->value |= STATUS_SIGNAL;
                    if (value & 0x03)
                        parameter->value |= STATUS_LOCKED;
                    if (readI2C(saa->fd, saa->address, 31, &value, 1)) {
                        if (value & 0x20)
                            parameter->value |= STATUS_60HZ;
                        parameter->value |= STATUS_ANY_STANDARD;
                    }
                }
                logDebug("VP%d: status of the SAF7118 0x%08x", checked->processor, parameter->value);
            } else if (config.processors[checked->processor].type == VP_ADV7180) {
                Adv7180 *adv = &config.processors[checked->processor].u.adv7180;

                if (!readI2C(adv->fd, adv->address, 16, &value, 1)) {
                    ret = EIO;
                    break;
                }
                parameter->value = 0;
                if (value & 0x01) {
                    parameter->value |= STATUS_SIGNAL;
                    if (value & 0x04)
                        parameter->value |= STATUS_LOCKED;
                    if (value & 0x70) {
                        if ((value & 0x70) == 0x40)
                            parameter->value |= STATUS_PAL;
                        else
                            parameter->value |= STATUS_NTSC;
                    }
                    if (readI2C(adv->fd, adv->address, 19, &value, 1) && !(value & 0x04))
                        parameter->value |= STATUS_60HZ;
                } else {
                    parameter->value |= STATUS_NO_SIGNAL;
                }
                logDebug("VP%d: status of the ADV7180 0x%08x", checked->processor, parameter->value);
            } else {
                parameter->value = STATUS_UNAVAILABLE;
                logDebug("VP%d: no status (0x%08x) available for this device!", checked->processor, parameter->value);
            }
            msg->o.ret_val = EOK;
            msg->o.nbytes = size;
            ret = _RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + size);
        }
        break;
    case DCMD_VIDEO_UPDATE: {
        struct sched_param param;
        int priority = -1;
        int policy = -1;

        if (config.priority > 0) {
            if (pthread_getschedparam(pthread_self(), &policy, &param) != EOK)
                logError("pthread_getschedparam failed");
            priority = param.sched_priority;
            param.sched_priority = (uint8_t)config.priority;
            if (pthread_setschedparam(pthread_self(), policy, &param) != EOK)
                logError("pthread_setschedparam failed");
        }
        ret = updateProcessors();
        if (config.priority > 0) {
            param.sched_priority = (uint8_t)priority;
            if (pthread_setschedparam(pthread_self(), policy, &param) != EOK)
                logError("pthread_setschedparam failed");
        }
        if (ret == EOK && *(int *)data == 1)
            ret = _RESMGR_NOREPLY;
        break;
    }
    default:
        ret = EINVAL;
        break;
    }
    return ret;
}

int readConfig(const char *filename)
{
    char line[256];
    struct sched_param param;
    FILE *file = NULL;
    char *options;
    char *value = NULL;
    char *end = NULL;
    int policy;
    int processor;
    int inputs;
    int registers;
    char *option;
    int index;
    char *cursor;
    char *ptr;
    unsigned number;

    options = NULL;
    processor = -1;
    inputs = -1;
    registers = -1;

    if (filename == NULL) {
        logDebug("no config file specified, using default parameters");
        return 1;
    }
    file = fopen(filename, "r");
    if (file == NULL) {
        logError("Could not open config file \"%s\": %s", filename, strerror(errno));
        return 0;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        cursor = line;
        while (isspace(*cursor) || (iscntrl(*cursor) && *cursor != '\0'))
            cursor++;
        if (*cursor == '\r' || *cursor == CTRL_Z || *cursor == '\0' || *cursor == '#')
            continue;
        options = cursor;
        while (*cursor == '\r' || *cursor == CTRL_Z || (*cursor != '\0' && *cursor != '\n' && *cursor != '#'))
            cursor++;
        *cursor = '\0';
        if (options != NULL) {
            while (*options != '\0') {
                option = options;
                index = getsubopt(&options, optionNames, &value);
                if (value == NULL) {
                    logDebug("Option %s requires an argument", option);
                    continue;
                }
                switch (index) {
                case OPTION_DEVICE_NAME:
                    strncpy(config.name, value, sizeof(config.name) - 1);
                    break;
                case OPTION_COUNT:
                    number = strtoul(value, NULL, 0);
                    if (!isInRange(number, 0, MAX_VIDEO_PROCESSORS)) {
                        logError("Invalid value for number videoprocessors %d", number);
                        return 0;
                    }
                    config.count = number;
                    break;
                case OPTION_INDEX:
                    number = strtoul(value, NULL, 0);
                    if (!isInRange(number, 0, config.count - 1)) {
                        logError("Invalid value for VPidx %d", number);
                        return 0;
                    }
                    processor = number;
                    break;
                case OPTION_TYPE:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    if (strnicmp(value, "7113", 4) == 0) {
                        config.processors[processor].type = VP_SAA7113;
                        config.processors[processor].u.saa7113 = defaultSaa7113;
                        inputs = 2;
                        registers = 96;
                    } else if (strnicmp(value, "7118", 4) == 0) {
                        config.processors[processor].type = VP_SAA7118;
                        config.processors[processor].u.saa7118 = defaultSaa7118;
                        inputs = 5;
                        registers = 240;
                    } else if (strnicmp(value, "7179", 4) == 0) {
                        config.processors[processor].type = VP_ADV7179;
                        config.processors[processor].u.adv7179 = defaultAdv7179;
                        registers = 33;
                    } else if (strnicmp(value, "7180", 4) == 0) {
                        config.processors[processor].type = VP_ADV7180;
                        config.processors[processor].u.adv7180 = defaultAdv7180;
                        inputs = 2;
                        registers = 257;
                    } else if (strnicmp(value, "VCAP", 4) == 0) {
                        config.processors[processor].type = VP_GF;
                        config.processors[processor].u.gf = defaultGf;
                        inputs = 0;
                        registers = 0;
                    } else if (strnicmp(value, "FPGA", 4) == 0) {
                        config.processors[processor].type = VP_FPGA;
                        config.processors[processor].u.fpga = defaultFpga;
                        inputs = 0;
                        registers = 0;
                    } else {
                        logError("Invalid video processor type %s", value);
                        return 0;
                    }
                    break;
                case OPTION_I2C_DEVICE:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    if (config.processors[processor].type == VP_SAA7113) {
                        strncpy(config.processors[processor].u.saa7113.device, value, DEVICE_NAME_SIZE - 1);
                    } else if (config.processors[processor].type == VP_SAA7118) {
                        strncpy(config.processors[processor].u.saa7118.device, value, DEVICE_NAME_SIZE - 1);
                    } else if (config.processors[processor].type == VP_ADV7179) {
                        strncpy(config.processors[processor].u.adv7179.device, value, DEVICE_NAME_SIZE - 1);
                    } else if (config.processors[processor].type == VP_ADV7180) {
                        strncpy(config.processors[processor].u.adv7180.device, value, DEVICE_NAME_SIZE - 1);
                    } else {
                        logError("Invalid parameter for device name in VP %i", processor);
                        return 0;
                    }
                    break;
                case OPTION_I2C_ADDRESS:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    number = strtoul(value, NULL, 0);
                    if (config.processors[processor].type == VP_SAA7113) {
                        config.processors[processor].u.saa7113.address = number;
                    } else if (config.processors[processor].type == VP_SAA7118) {
                        config.processors[processor].u.saa7118.address = number;
                    } else if (config.processors[processor].type == VP_ADV7179) {
                        config.processors[processor].u.adv7179.address = number;
                    } else if (config.processors[processor].type == VP_ADV7180) {
                        config.processors[processor].u.adv7180.address = number;
                    } else {
                        logError("I2C Addr not possible for this device");
                        return 0;
                    }
                    break;
                case OPTION_SOURCES:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    number = strtoul(value, NULL, 0);
                    if (!isInRange(number, 0, MAX_INPUTS)) {
                        logError("Invalid number of inputs (max. %i) for VP %i", MAX_INPUTS, processor);
                        return 0;
                    }
                    if (config.processors[processor].type == VP_SAA7113) {
                        config.processors[processor].u.saa7113.sources = number;
                    } else if (config.processors[processor].type == VP_SAA7118) {
                        config.processors[processor].u.saa7118.sources = number;
                    } else if (config.processors[processor].type == VP_GF) {
                        config.processors[processor].u.gf.sources = number;
                    } else if (config.processors[processor].type == VP_ADV7180) {
                        config.processors[processor].u.adv7180.sources = number;
                    } else if (config.processors[processor].type == VP_FPGA) {
                        config.processors[processor].u.fpga.sources = number;
                    } else {
                        logError("Invalid parameter: numberInputs for VP %i", processor);
                        return 0;
                    }
                    break;
                case OPTION_CONNECT:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    number = strtoul(value, NULL, 0);
                    ptr = value;
                    while (*ptr == ':' || (isspace(*ptr) && *ptr != '\0')) {
                        if (*ptr == ':') {
                            logError("A source is missing before ':' at parameter input for VP %i", processor);
                            return 0;
                        }
                        ptr++;
                    }
                    if (config.processors[processor].type == VP_ADV7180) {
                        config.processors[processor].u.adv7180.processor = strtoul(ptr, &end, 0);
                    } else {
                        logError("Invalid parameter: VPConnect for VP %i", processor);
                        return 0;
                    }
                    ptr = end;
                    while (*ptr != ':') {
                        if (*ptr == '\0') {
                            logError("A value (: value) is missing at parameter input for VP %i", processor);
                            return 0;
                        }
                        ptr++;
                    }
                    ptr++;
                    while (isspace(*ptr)) {
                        if (*ptr == '\0') {
                            logError("A value (: value) is missing at parameter input for VP %i", processor);
                            return 0;
                        }
                        ptr++;
                    }
                    if (config.processors[processor].type == VP_ADV7180) {
                        config.processors[processor].u.adv7180.source = strtoul(ptr, &end, 0);
                    } else {
                        logError("Invalid parameter: VPConnect for VP %i", processor);
                        return 0;
                    }
                    break;
                case OPTION_INPUT: {
                    int source;
                    int i;

                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    if (inputs < 0) {
                        logError("VPType must be set first");
                        return 0;
                    }
                    ptr = value;
                    while (*ptr == ':' || (isspace(*ptr) && *ptr != '\0')) {
                        if (*ptr == ':') {
                            logError("A source is missing before ':' at parameter input for VP %i", processor);
                            return 0;
                        }
                        ptr++;
                    }
                    source = strtoul(ptr, &end, 0);
                    ptr = end;
                    for (i = 0; *ptr != '\0' && i < inputs; i++) {
                        while (*ptr != ':') {
                            if (*ptr == '\0') {
                                logError("A value (: value) is missing at parameter input for VP %i", processor);
                                return 0;
                            }
                            ptr++;
                        }
                        ptr++;
                        while (isspace(*ptr)) {
                            if (*ptr == '\0') {
                                logError("A value (: value) is missing at parameter input for VP %i", processor);
                                return 0;
                            }
                            ptr++;
                        }
                        number = strtoul(ptr, &end, 0);
                        ptr = end;
                        if (config.processors[processor].type == VP_SAA7113) {
                            config.processors[processor].u.saa7113.inputs[source][i] = number;
                        } else if (config.processors[processor].type == VP_SAA7118) {
                            config.processors[processor].u.saa7118.inputs[source][i] = number;
                        } else if (config.processors[processor].type == VP_ADV7180) {
                            config.processors[processor].u.adv7180.inputs[source][i] = number;
                        } else {
                            logError("Invalid parameter: input for VP %i", processor);
                            return 0;
                        }
                    }
                    break;
                }
                case OPTION_INIT: {
                    int address;

                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    if (registers < 0) {
                        logError("VPType must be set first");
                        return 0;
                    }
                    ptr = value;
                    while (*ptr != '\0') {
                        while (*ptr == ':' || (isspace(*ptr) && *ptr != '\0')) {
                            if (*ptr == ':') {
                                logError("A source is missing before ':' at parameter input for VP %i", processor);
                                return 0;
                            }
                            ptr++;
                        }
                        address = strtoul(ptr, &end, 0);
                        if (address >= registers) {
                            logError("Registeradress 0x%x is to large in VPInit for VP %i", address, processor);
                            logError("Max. allowed size of Registeradress is 0x%x", registers);
                            return 0;
                        }
                        ptr = end;
                        while (*ptr != ':') {
                            if (*ptr == '\0') {
                                logError("A value (: value) is missing at parameter input for VP %i", processor);
                                return 0;
                            }
                            ptr++;
                        }
                        ptr++;
                        while (isspace(*ptr)) {
                            if (*ptr == '\0') {
                                logError("A value (: value) is missing at parameter input for VP %i", processor);
                                return 0;
                            }
                            ptr++;
                        }
                        number = strtoul(ptr, &end, 0);
                        ptr = end;
                        if (address < 0) {
                            logError("Registeradress 0x%x is interpreted as negativ in VPInit for VP %i", address,
                                     processor);
                            return 0;
                        }
                        if (config.processors[processor].type == VP_SAA7113) {
                            config.processors[processor].u.saa7113.registers[address] = number;
                        } else if (config.processors[processor].type == VP_SAA7118) {
                            config.processors[processor].u.saa7118.registers[address] = number;
                        } else if (config.processors[processor].type == VP_ADV7180) {
                            config.processors[processor].u.adv7180.registers[address + 1] = number;
                        } else {
                            logError("Invalid parameter: VPInit for VP %i", processor);
                            return 0;
                        }
                    }
                    break;
                }
                case OPTION_CAPTURE_INDEX:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    if (config.processors[processor].type == VP_GF) {
                        config.processors[processor].u.gf.index = strtoul(value, NULL, 0);
                    } else {
                        logError("Invalid parameter: VPVcapIdx for VP %i", processor);
                        return 0;
                    }
                    break;
                case OPTION_FPGA_INDEX:
                    if (processor < 0) {
                        logError("VPidx must be set first");
                        return 0;
                    }
                    if (config.processors[processor].type == VP_FPGA) {
                        config.processors[processor].u.fpga.index = strtoul(value, NULL, 0);
                    } else {
                        logError("Invalid parameter: VPFPGAIdx for VP %i", processor);
                        return 0;
                    }
                    break;
                case OPTION_PRIORITY: {
                    int priority;

                    if (pthread_getschedparam(pthread_self(), &policy, &param) != EOK)
                        logError("pthread_getschedparam failed");
                    priority = strtol(value, NULL, 0);
                    config.priority = strtol(value, NULL, 0);
                    if (param.sched_priority > priority) {
                        logError("The prio %i to set is lower than the actual prio %i ", config.priority,
                                 param.sched_priority);
                        return 0;
                    }
                    break;
                }
                default:
                    logError("Unknown option %s", option);
                    return 0;
                }
            }
        }
    }
    fclose(file);
    return 1;
}
