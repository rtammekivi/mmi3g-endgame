#include <stdio.h>
#include <errno.h>
#include "mme-update.h"

int update_device(int action, struct device *dev)
{
    if (dev == NULL)
        return -1;
    switch (action) {
    case 1:
        printf("USB SQL > DELETE FROM devices WHERE mountpath='%s';\n\n", dev->mountpath);
        if (qdb_statement(db, "DELETE FROM devices WHERE mountpath='%q';", dev->mountpath) == -1)
            return errno;
        printf("USB SQL > INSERT INTO devices(devicepath, mountpath, serialnumber, product, manufacturer)  VALUES('%s','%s','%s','%s','%s') \n\n",
               dev->devicepath, dev->mountpath, dev->serialnumber, dev->product, dev->manufacturer);
        if (qdb_statement(db, "INSERT INTO devices(devicepath, mountpath, serialnumber, product, manufacturer) VALUES('%q','%q','%q','%q','%q');",
                          dev->devicepath, dev->mountpath, dev->serialnumber, dev->product, dev->manufacturer) == -1)
            return errno;
        break;
    case 0:
        printf("USB SQL > DELETE FROM devices WHERE mountpath='%s';\n\n", dev->mountpath);
        if (qdb_statement(db, "DELETE FROM devices WHERE mountpath='%q';", dev->mountpath) == -1)
            return errno;
        break;
    }
    return 0;
}
