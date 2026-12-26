#include <errno.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "infotainmentrecorder/IIrcNewLogEntry.hpp"
#include "infotainmentrecorder/dev-irc.h"
#include "infotainmentrecorder/private/IrcUtil.hpp"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

namespace GIrc
{
void writeToIrc(SClientToDevIrc* cmd, Int32 dataSize, bool use_timestamp, Int32 timestamp)
{
    Int32 fh = open("/dev/irc", O_WRONLY, 0);
    if (fh != -1)
    {
        if (cmd)
        {
            Int32 cmdSize = dataSize + sizeof(tCommandHeader) + sizeof(UInt32);
            cmd->header.length = cmdSize - sizeof(UInt16);
            cmd->header.command = WriteEntry;
            cmd->header.sequencenumber = 0;
            if (use_timestamp)
                cmd->data.logEntry.timestamp = timestamp & 0xffffff;
            else
                cmd->data.logEntry.timestamp = getHundredthSecond();
            Int32 actWritten;
            Int32 tmpErrno;
            UInt32 count = 0;
            do
            {
                tmpErrno = 0;
                actWritten = write(fh, cmd, cmdSize);
                if (actWritten < 0)
                {
                    ++count;
                    tmpErrno = errno;
                }
            } while (tmpErrno == EINTR && count < 10);
        }
        close(fh);
    }
}

void Misc_LogEntry(char const* source, char type, char const* message, bool use_timestamp, Int32 timestamp)
{
    SClientToDevIrc command;
    int NofBytes;
    int stringlen;
    command.header.functionId = LogType_Misc;
    command.data.logEntry.data.u8Data[0] = type;
    stringlen = MIN(strlen(source), 3);
    strncpy(reinterpret_cast<char*>(&command.data.logEntry.data.u8Data[1]), source, stringlen);
    NofBytes = stringlen + 1;
    command.data.logEntry.data.u8Data[NofBytes] = 0;
    ++NofBytes;
    stringlen = MIN(strlen(message), 59);
    strncpy(reinterpret_cast<char*>(&command.data.logEntry.data.u8Data[NofBytes]), message, stringlen);
    NofBytes += stringlen;
    command.data.logEntry.data.u8Data[NofBytes] = 0;
    writeToIrc(&command, NofBytes + 1, use_timestamp, timestamp);
}
}
