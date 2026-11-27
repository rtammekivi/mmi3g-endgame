#include "GLayermanagerClientResourcemanagerClient.h"
#include <stdint.h>
#include <sys/neutrino.h>
#include <sys/types.h>
#include <fcntl.h>
#include <errno.h>
#include <devctl.h>
#include <time.h>

















const uint64_t TIMEOUT = 3000000000ULL;








int openCtrl(const char *deviceName)
{
    int fileDescriptor = -1;


    if (deviceName != NULL)
    {

        int errCode = EOK;

        do
        {
            fileDescriptor = open(deviceName, O_RDWR | O_REALIDS);

            errCode = (fileDescriptor < 0) ? errno : EOK;
        } while (errCode == EINTR);
    }


    return fileDescriptor;
}








int closeCtrl(int fileDescriptor)
{
    int errCode = EOK;
    do
    {
        errCode = (close(fileDescriptor) < 0) ? errno : EOK;
    } while (errCode == EINTR);




    if (errCode == ENOSYS)
    {
        errCode = EOK;
    }
    if (errCode != EOK)
    {
        return FALSE;
    }

    return TRUE;
}













int sendReceiveCtrl(int fileDescriptor, int dcmd, void *devData, unsigned int nBytes)
{



    int errCode = EOK;


    uint64_t startTime, currentTime, timeout;

    ClockTime(CLOCK_MONOTONIC, NULL, &startTime);

    currentTime = startTime;

    do
    {

        if ((currentTime - startTime) < TIMEOUT)
        {
            timeout = TIMEOUT - (currentTime - startTime);






            if (TimerTimeout(CLOCK_MONOTONIC, _NTO_TIMEOUT_SEND | _NTO_TIMEOUT_REPLY, NULL, &timeout, NULL) >= 0)
            {





                errCode = devctl(fileDescriptor, dcmd, devData, nBytes, NULL);
            }
        }
        else
        {

            errCode = ETIMEDOUT;
        }

        ClockTime(CLOCK_MONOTONIC, NULL, &currentTime);
    } while (errCode == EINTR);



    return (errCode == EOK);
}
