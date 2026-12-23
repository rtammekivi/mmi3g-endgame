#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include <unistd.h>

#include "dcmdvideo.h"
#include "hblog.h"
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
extern int signals[] __asm__("d_08048388");
extern char *optionNames[] __asm__("d_080483a4");

#define ADV7174_ADDRESS 212
#define ADV7180_ID 27

#define FPGA_CONTROL 0xc00
#define FPGA_RESET_7179 0x2
#define FPGA_GPO_ADDRESS 0x40
#define FPGA_GPO_REGISTER 0x59
#define FPGA_SOURCE(control) ((*(control) & 0xf0) >> 4)

int attachFpga(void)
{
    if (fpgaMemory != NULL)
        return 0;
    if (pciServer != 0)
        return -1;
    pciServer = pci_attach(0);
    if (pciServer == -1) {
        logError("could not attach to PCI server\n");
        return -1;
    }
    memset(&pciInfo, 0, sizeof(pciInfo));
    pciInfo.VendorId = 0x10ee;
    pciHandle = pci_attach_device(NULL, 0xfd0011, 0, &pciInfo);
    if (pciHandle != NULL) {
        fpgaMemory = mmap_device_memory(NULL, ((volatile struct pci_dev_info *)&pciInfo)->BaseAddressSize[0],
                                        PROT_READ | PROT_WRITE | PROT_NOCACHE, 0, pciInfo.CpuBaseAddress[0]);
        if (fpgaMemory == MAP_FAILED) {
            logError("could not map device memory\n");
            return -1;
        }
    } else {
        logError("no FPGA or unable to locate FPGA\n");
        return -1;
    }
    return 0;
}

int readI2C(int fd, unsigned address, uint8_t reg, void *data, unsigned length)
{
    struct {
        i2c_sendrecv_t header;
        uint8_t data[I2C_BUFFER_SIZE];
    } message;
    int ret;

    if (data == NULL || length > I2C_BUFFER_SIZE) {
        logError("readI2C invalid buffer or length");
        return 0;
    }
    if (fd >= 0) {
        message.header.stop = 1;
        message.header.send_len = 1;
        message.header.recv_len = length;
        message.header.slave.addr = address >> 1;
        message.header.slave.fmt = I2C_ADDRFMT_7BIT;
        message.data[0] = reg;
        ret = devctl(fd, DCMD_I2C_SENDRECV, &message, length + sizeof(message.header), NULL);
        if (ret != 0) {
            logError("devctl(DCMD_I2C_SENDRECV): %d", ret);
            return 0;
        }
        memcpy(data, message.data, length);
    } else {
        ret = gf_i2c_writeread(gfDevice, 0, address, &reg, 1, data, length);
        if (ret != 0) {
            logError("gf_i2c_writeread() failed Nr. ret=%d, Adr=%d", ret, address);
            return 0;
        }
    }
    return 1;
}

int writeI2C(int fd, unsigned address, const void *data, unsigned length)
{
    struct {
        i2c_send_t header;
        uint8_t data[I2C_BUFFER_SIZE];
    } message;
    int ret;

    if (data == NULL || length + 3 > I2C_BUFFER_SIZE) {
        logError("writeI2C invalid buffer or length");
        return 0;
    }
    if (fd >= 0) {
        message.header.slave.addr = address >> 1;
        message.header.slave.fmt = I2C_ADDRFMT_7BIT;
        message.header.len = length;
        message.header.stop = 1;
        memcpy(message.data, data, length);
        ret = devctl(fd, DCMD_I2C_SEND, &message, message.header.len + sizeof(message.header), NULL);
        if (ret != 0) {
            logError("devctl(DCMD_I2C_SEND): %d", ret);
            return 0;
        }
    } else {
        ret = gf_i2c_write(gfDevice, 0, address, data, length);
        if (ret != 0) {
            logError("gf_i2c_write() failed Nr. ret=%d, Adr=%d", ret, address);
            return 0;
        }
    }
    return 1;
}

int writeI2CRegister(int fd, unsigned address, uint8_t reg, uint8_t value)
{
    uint8_t data[2];

    data[0] = reg;
    data[1] = value;
    return writeI2C(fd, address, data, sizeof(data));
}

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

static inline int attachCapture(Config *c, unsigned i)
{
    gf_vcap_t *vcap = &c->processors[i].u.gf.vcap;
    const int *size;
    const int *view;
    int ret;
    GfCapture *gf = &c->processors[i].u.gf;

    ret = gf_vcap_attach(vcap, gfDevice, gf->index, 0);
    if (ret != GF_ERR_OK) {
        fprintf(stderr, "gf_vcap_attach() failed (%d)", ret);
        return -1;
    }
    size = (const int *)&settings[i].width;
    view = (const int *)&settings[i].x;
    gf_vcap_set_input_dimensions(*vcap, size[0], size[1]);
    gf_vcap_set_input_viewport(*vcap, view[0], view[1], view[0] + view[2] - 1, view[1] + view[3] - 1);
    gf_vcap_set_output_dimensions(*vcap, size[0], size[1]);
    if (gf_vcap_update(*vcap, 0) != GF_ERR_OK)
        logError("VP%d: vcap update failed", i);
    return 0;
}

static inline int init7113(Config *c, unsigned i)
{
    Saa7113 *saa;
    unsigned tries = 0;
    uint8_t id7113;
    int bus7113;

    id7113 = 0;
    bus7113 = 1;
    saa = &c->processors[i].u.saa7113;
    if (saa->device[0] != '\0') {
        saa->fd = open(saa->device, O_RDWR);
        if (saa->fd < 0) {
            logError("Unable to open device %s", saa->device);
            return -1;
        }
        if (devctl(saa->fd, DCMD_I2C_SELECT_BUS, &bus7113, sizeof(bus7113), NULL) != EOK) {
            logError("switching i2c-multiplexer for VP%d (7113) failed", i);
            return -1;
        }
    }
    do {
        usleep(5000);
        if (!writeI2CRegister(saa->fd, saa->address, 1, saa->registers[1]))
            logError("Init7113: I2C write failed at VP %d", i);
        if (!readI2C(saa->fd, saa->address, 1, &id7113, 1))
            logError("Init7113: I2C read failed at VP %d", i);
        tries++;
    } while (id7113 != saa->registers[1] && tries <= 3);
    if (id7113 != saa->registers[1]) {
        logError("Chip identification of VP %d failed. ID is 0x%x", i, id7113);
        return -1;
    }
    if (!writeI2C(saa->fd, saa->address, saa->registers, sizeof(saa->registers))) {
        logError("error initializing VP%d (7113)", i);
        return -1;
    }
    return 0;
}

static inline int init7118(Config *c, unsigned i)
{
    Saa7118 *saa;
    unsigned tries = 0;
    uint8_t id7118;
    int bus7118;

    id7118 = 0;
    bus7118 = 1;
    saa = &c->processors[i].u.saa7118;
    if (saa->device[0] != '\0') {
        saa->fd = open(saa->device, O_RDWR);
        if (saa->fd < 0) {
            logError("Unable to open device %s", saa->device);
            return -1;
        }
        if (devctl(saa->fd, DCMD_I2C_SELECT_BUS, &bus7118, sizeof(bus7118), NULL) != EOK) {
            logError("switching i2c-multiplexer for VP%d (7118) failed", i);
            return -1;
        }
    }
    do {
        usleep(5000);
        if (!writeI2CRegister(saa->fd, saa->address, 1, saa->registers[1]))
            logError("Init7118: I2C write failed at VP %d", i);
        if (!readI2C(saa->fd, saa->address, 1, &id7118, 1))
            logError("Init7118: I2C read failed at VP %d", i);
        tries++;
    } while (id7118 != saa->registers[1] && tries <= 3);
    if (id7118 != saa->registers[1]) {
        logError("Chip identification of VP %d failed. ID is 0x%x", i, id7118);
        return -1;
    }
    if (!writeI2C(-1, saa->address, saa->registers, sizeof(saa->registers))) {
        logError("error initializing VP%d (7118)", i);
        return -1;
    }
    return 0;
}

static inline int init7179(Config *c, unsigned i)
{
    Adv7179 *adv;
    unsigned maxTries;
    int combined;
    unsigned tries;
    int reg;
    uint8_t id7179;
    int bus7179;

    if (attachFpga() < 0)
        return -1;
    maxTries = 4;
    tries = 0;
    combined = 0;
    id7179 = 0;
    bus7179 = 1;
    adv = &c->processors[i].u.adv7179;
    if (c->processors[i].type == VP_ADV7179 && adv->address == ADV7174_ADDRESS)
        combined = 1;
    if (adv->device[0] != '\0') {
        adv->fd = open(adv->device, O_RDWR);
        if (adv->fd < 0) {
            logError("Unable to open device %s", adv->device);
            return -1;
        }
        if (devctl(adv->fd, DCMD_I2C_SELECT_BUS, &bus7179, sizeof(bus7179), NULL) != EOK) {
            logError("switching i2c-multiplexer for VP%d (7179) failed", i);
            return -1;
        }
    }
    if (fpgaMemory == NULL || fpgaMemory == MAP_FAILED) {
        logError("could not map device memory of fpga\n");
        return -1;
    }
    *fpgaMemory |= FPGA_RESET_7179;
    adv->fpga = fpgaMemory;
    usleep(6);
    *adv->fpga &= ~FPGA_RESET_7179;
    do {
        usleep(5000);
        if (!writeI2CRegister(adv->fd, adv->address, 0, 5)) {
            if (adv->address == ADV7174_ADDRESS)
                logError("Init7174: I2C write failed at VP %d", i);
            else
                logError("Init7179: I2C write failed at VP %d", i);
        }
        if (!readI2C(adv->fd, adv->address, 0, &id7179, 1)) {
            if (adv->address == ADV7174_ADDRESS)
                logError("Init7174: I2C read failed at VP %d", i);
            else
                logError("Init7179: I2C read failed at VP %d", i);
        }
        if (tries == 3 && combined != 0) {
            maxTries = 8;
            adv->address &= 0x7f;
            logDebug("There is no AD7174 available. Check if AD7179 is available!", i);
        }
        tries++;
    } while (id7179 != 5 && tries < maxTries);
    if (id7179 != 5) {
        logError("Chip identification of VP %d failed. ID is 0x%x", i, id7179);
        return -1;
    }
    for (reg = 1; reg <= 32; reg++) {
        if (adv->registers[reg] >= 0
            && !writeI2CRegister(adv->fd, adv->address, reg - 1, adv->registers[reg])) {
            logError("error initializing VP%d (7179)", i);
            return -1;
        }
    }
    return 0;
}

static inline int init7180(Config *c, unsigned i)
{
    Adv7180 *adv;
    FpgaCapture *fpga;
    unsigned tries;
    int reg;
    uint8_t id7180;
    int bus7180;

    id7180 = 0;
    bus7180 = 1;
    adv = &c->processors[i].u.adv7180;
    fpga = NULL;
    if (adv->device[0] != '\0') {
        adv->fd = open(adv->device, O_RDWR);
        if (adv->fd < 0) {
            logError("Unable to open device %s", adv->device);
            return -1;
        }
        if (devctl(adv->fd, DCMD_I2C_SELECT_BUS, &bus7180, sizeof(bus7180), NULL) != EOK) {
            logError("switching i2c-multiplexer for VP%d (7180) failed", i);
            return -1;
        }
    }
    if (adv->processor >= 0 && adv->source >= 0) {
        if (c->processors[adv->processor].type == VP_FPGA) {
            fpga = &c->processors[adv->processor].u.fpga;
            for (tries = 0; FPGA_SOURCE(fpga->control) != adv->source && tries <= 2; tries++) {
                *fpga->control = adv->source & 0x0f;
                usleep(6);
            }
            if (FPGA_SOURCE(fpga->control) != adv->source)
                logError("VP%d: couldn't select source %d", adv->processor, adv->source);
            tries = 0;
            do {
                usleep(5000);
                if (!readI2C(adv->fd, adv->address, 17, &id7180, 1))
                    logError("Init7180: I2C read failed at VP %d", i);
                tries++;
            } while (id7180 != ADV7180_ID && tries <= 3);
            if (id7180 != ADV7180_ID) {
                logError("Chip identification of VP %d failed. ID is 0x%x", i, id7180);
                return -1;
            }
        } else if (c->processors[adv->processor].type == VP_GF) {
            gf_vcap_t *vcap = &c->processors[adv->processor].u.gf.vcap;

            gf_vcap_set_input_source(*vcap, adv->source & 0x0f);
            if (gf_vcap_update(*vcap, 0) != GF_ERR_OK)
                logError("VP%d: vcap update failed", i);
            tries = 0;
            do {
                usleep(5000);
                if (!readI2C(adv->fd, adv->address, 17, &id7180, 1))
                    logError("Init7180: I2C read failed from VP %d", i);
                tries++;
            } while (id7180 != ADV7180_ID && tries <= 3);
            if (id7180 != ADV7180_ID) {
                logError("Chip identification of VP %d failed. ID is 0x%x", i, id7180);
                return -1;
            }
        } else {
            logError("Invalid parameter %i at VPConnect for VP %i", adv->processor, i);
            return -1;
        }
    } else {
        tries = 0;
        do {
            usleep(5000);
            if (!readI2C(adv->fd, adv->address, 17, &id7180, 1))
                logError("Init7180: I2C read failed from VP %d", i);
            tries++;
        } while (id7180 != ADV7180_ID && tries <= 3);
        if (id7180 != ADV7180_ID) {
            logError("Chip identification of VP %d failed. ID is 0x%x", i, id7180);
            return -1;
        }
    }
    for (reg = 1; reg <= 256; reg++) {
        if (adv->registers[reg] >= 0
            && !writeI2CRegister(adv->fd, adv->address, reg - 1, adv->registers[reg])) {
            logError("error initializing VP%d (7180)", i);
            return -1;
        }
    }
    return 0;
}

static inline int initProcessor(Config *c, unsigned i)
{
    if (c->processors[i].type == VP_SAA7113) {
        if (init7113(c, i) < 0)
            return -1;
    } else if (c->processors[i].type == VP_SAA7118) {
        if (init7118(c, i) < 0)
            return -1;
    } else if (c->processors[i].type == VP_ADV7179) {
        if (init7179(c, i) < 0)
            return -1;
    } else if (c->processors[i].type == VP_ADV7180) {
        if (init7180(c, i) < 0)
            return -1;
    }
    return 0;
}

static int initProcessors(void)
{
    unsigned i;
    int ret;

    ret = gf_dev_attach(&gfDevice, NULL, NULL);
    if (ret != GF_ERR_OK) {
        logError("gf_dev_attach() failed (%d, %s)", ret, strerror(errno));
        return -1;
    }
    for (i = 0; i < config.count; i++) {
        if (config.processors[i].type == VP_FPGA) {
            FpgaCapture *fpga;

            if (attachFpga() < 0)
                return -1;
            fpga = &config.processors[i].u.fpga;
            if (fpgaMemory == NULL || fpgaMemory == MAP_FAILED) {
                logError("could not map device memory\n");
                return -1;
            }
            fpga->control = fpgaMemory + fpga->index * 2 + FPGA_CONTROL;
        } else if (config.processors[i].type == VP_GF) {
            if (attachCapture(&config, i) < 0)
                return -1;
        }
    }
    for (i = 0; i < config.count; i++) {
        if (initProcessor(&config, i) < 0)
            return -1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    resmgr_attr_t resmgrAttr;
    resmgr_connect_funcs_t connectFuncs;
    resmgr_io_funcs_t ioFuncs;
    iofunc_attr_t attr;
    dispatch_t *dispatch;
    dispatch_context_t *ctp;
    int level;
    int j;
    int i;

    hb_process_started();
    hb_info("Label: %s QNX: %s Built: %s", getVersionInfo("PLABEL"), getVersionInfo("QNX_LABEL"),
            getVersionInfo("DATE"));
    for (i = 0; signals[i] != 0; i++) {
        if (signal(signals[i], signalHandler) == SIG_ERR) {
            logError("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i);
            logError("Could not attach signal errno %d <%s>", errno, strerror(errno));
        }
    }
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        logError("Can't Get I/O privity >ThreadCtl: %s", strerror(errno));
        exit(1);
    }
    config.verbose = 0;
    strcpy(config.name, "/dev/videoctrl");
    config.count = 2;
    config.reserved[0] = 0;
    config.reserved[1] = 0;
    config.reserved[2] = 0;
    config.priority = -1;
    for (j = 0; j < MAX_VIDEO_PROCESSORS; j++) {
        config.processors[j].type = VP_NONE;
        memset(&config.processors[j].u, 0, sizeof(config.processors[j].u));
    }
    while ((i = getopt(argc, argv, "vs:c:")) != -1) {
        switch (i) {
        case 's':
            level = strtoul(optarg, NULL, 0);
            if (level <= 7) {
                hb_slog_level = level & 7;
                break;
            }
            logError("Slog severity out of range 0...7");
            return -1;
        case 'c':
            if (!readConfig(optarg)) {
                logError("Error while reading the config file");
                return -1;
            }
            break;
        case 'v':
            config.verbose++;
            break;
        default:
            exit(0);
        }
    }
    if (initProcessors() < 0) {
        logDebug("Couldn't initialize dev-videoctrl. Shutting down.");
        return -1;
    }
    usleep(10000);
    dispatch = dispatch_create();
    if (dispatch == NULL) {
        logError("Unable to allocate dispatch handle");
        return -1;
    }
    memset(&resmgrAttr, 0, sizeof(resmgrAttr));
    resmgrAttr.nparts_max = 1;
    resmgrAttr.msg_max_size = 2048;
    iofunc_attr_init(&attr, S_IFNAM | 0666, NULL, NULL);
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connectFuncs, _RESMGR_IO_NFUNCS, &ioFuncs);
    ioFuncs.devctl = handleDevctl;
    ioFuncs.unblock = unblock;
    if (resmgr_attach(dispatch, &resmgrAttr, config.name, _FTYPE_ANY, 0, &connectFuncs, &ioFuncs, &attr) < 0) {
        logError("Unable to attach name: %s", strerror(errno));
        hb_process_terminated();
        return -1;
    }
    ctp = dispatch_context_alloc(dispatch);
    for (;;) {
        ctp = dispatch_block(ctp);
        if (ctp == NULL)
            break;
        if (dispatch_handler(ctp))
            logError("dispatch_handler: %s", strerror(errno));
    }
    logError("ctp-block error");
    hb_process_terminated();
    return -1;
}
