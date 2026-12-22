#include <stddef.h>

#include "videoctrl.h"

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
