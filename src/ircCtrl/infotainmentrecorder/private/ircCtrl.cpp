#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include "infotainmentrecorder/dev-irc.h"
#include "infotainmentrecorder/private/IrcUtil.hpp"

void usage(char const* progName)
{
    printf(
        "%s writes control commands to infotainment device.\n\n"
        "%s Device Command [arguments]\n\n\n"
        "Command = \n"
        "\tNotification [configFile] U16functionID U32NumberOfEntriesToRead\n"
        "\t\t Register for some log and reads a number of entries.\n"
        "\t\t Filter settings in config group \"SLogReader\" is used for\n"
        "\t\t functionID mapping (as for dev-irc config).\n"
        "\t\t If no config is given, the default functionID mapping is used.\n\n"
        "\tGetBlockInfo\n"
        "\tGetLogfile U16FunctionID U8Instance U16BlockNb\n\n"
        "\tStartoperation U16FId U16Parameter\n"
        "\t\t Starts an internal operation.\n"
        "\t\t  0x502 = SessionControl 1 = start\n"
        "\t\t                         2 = stop\n"
        "\t\t  0x503 = LogFileInit    FId\n"
        "\t\t  0x504 = SaveLog        FId\n\n"
        "\tData\n"
        "\tError\n"
        "\tStatus\n"
        "\twrite_Misc source type message\n\n"
        "i.e.: %s /dev/irc Status\n",
        progName, progName, progName);
}

UInt32 parseIntValue(char const* value)
{
    UInt32 i32Val = 0;
    if (value != 0)
    {
        i32Val = strtoul(value, 0, 0);
    }
    return i32Val;
}

int runNotification(char const* sConfig, GIrc::CGIrcConnection& conn, UInt16 functionID, Int32 count)
{
    GIrc::CGIrcConfig config;

    if (sConfig != 0)
    {
        config.readConfigFile(sConfig);
    }

    config.setPrefix("SLogReader");

    GIrc::CGIrcCommandNotify nCmd;

    nCmd.configureLogTypes(config);
    nCmd.setNotification(functionID, true);

    printf("Register notification...\n");

    if (conn.executeCommand(nCmd))
    {
        printf("Succeed!\nWaiting for %d entries...\n", count);

        while (count > 0)
        {
            if (nCmd.readNotifyHeaderFromStream(conn.getInputStream()))
            {
                GIrc::CGIrcLogEntry* logEntry =
                    nCmd.readLogEntry(nCmd.getResponseFunctionID(), conn.getInputStream());
                if (logEntry != 0)
                {
                    printf("Log entry read %p\n", logEntry);
                    delete logEntry;
                }
                --count;
            }
        }

        printf("De-registering notifaction for %d!\n", functionID);
        nCmd.setNotification(functionID, false);
        if (conn.executeCommand(nCmd))
        {
            printf("De-registered!\n");
        }
        else
        {
            printf("Error during execution!\n");
        }
    }
    else
    {
        printf("Error during execution!\n");
    }

    return 0;
}

int main(int argc, char** argv)
{
    int ret = -1;

    if (argc > 2)
    {
        GIrc::CGIrcCommand* cmd = 0;

        GIrc::CGIrcConnection conn(argv[1]);

        printf("Open connection to '%s'...\n", argv[1]);
        if (conn.open())
        {
            printf("Inside Open to\n");
            if (stricmp("Notification", argv[2]) == 0)
            {
                if (argc > 4)
                {
                    UInt16 functionID;
                    UInt32 count;
                    char const* config = 0;

                    if (argc > 5)
                    {
                        config = argv[3];
                        functionID = parseIntValue(argv[4]);
                        count = parseIntValue(argv[5]);
                    }
                    else
                    {
                        functionID = parseIntValue(argv[3]);
                        count = parseIntValue(argv[4]);
                    }

                    ret = runNotification(config, conn, functionID, count);
                }
            }

            else if (stricmp("GetBlockInfo", argv[2]) == 0)
            {
                printf("Start of GetBlockInfo...\n");

                GIrc::CGIrcCommandStartOperation sessionCmd;
                sessionCmd.setSessionControlCommand(true);

                if (conn.executeCommand(sessionCmd))
                {
                    printf("Session Open...\n");

                    GIrc::CGIrcCommandGetBlockInfo blockCmd;
                    if (conn.executeCommand(blockCmd))
                    {
                        GIrc::tBlockinfo const* data = 0;
                        printf("Execute Block Cmd Complete...\n");
                        printf(" Number of blocks infos is %d\n", blockCmd.getResponseBlockCount());

                        for (int idx = 0; idx < blockCmd.getResponseBlockCount(); ++idx)
                        {
                            data = blockCmd.getResponseBlock(idx);
                            if (data != 0)
                            {
                                printf("## Block %02d ###########################\n", idx);
                                printf(" FunctionID: %#X\n", data->FunctionID);
                                printf(" InstanceID: %d\n", data->InstanceID);
                                printf(" Filesize:   %d\n", data->Filesize);
                                printf(" Blocksize:  %d\n", data->Blocksize);
                                printf(" Blockcount: %d\n", data->Blockcount);
                            }
                        }
                    }
                    else
                    {
                        printf("Error: Could not execute BlockInfo.\n");
                    }

                    sessionCmd.setSessionControlCommand(false);

                    if (conn.executeCommand(sessionCmd))
                    {
                        printf("Session Closed.\n");
                    }
                    else
                    {
                        printf("Error: Session Close failed.\n");
                    }
                    conn.close();
                    printf("Connection Closed.\n");
                }
                ret = 0;
            }
            else if (stricmp("GetLogfile", argv[2]) == 0)
            {
                if (argc > 5)
                {
                    printf("Start GetLogFile...\n");
                    GIrc::CGIrcCommandStartOperation sessionCmd;
                    sessionCmd.setSessionControlCommand(true);

                    if (conn.executeCommand(sessionCmd))
                    {
                        printf("Session Open - success!\n");

                        GIrc::CGIrcCommandGetLogFile LogFileCmd;
                        UInt16 functionID = parseIntValue(argv[3]);
                        UInt8 instance = parseIntValue(argv[4]);
                        UInt16 blockNb = parseIntValue(argv[5]);
                        LogFileCmd.setBlockRequest(functionID, instance, blockNb);

                        printf("Executing GetLogFile - FunctionID: %#X Instance: %d BlockNum: %d\n",
                               functionID, instance, blockNb);

                        if (conn.executeCommand(LogFileCmd))
                        {
                            GIrc::tfiledata const* fData = LogFileCmd.getResponseFileData();
                            Int32 i32BlockSize = LogFileCmd.getResponseBlockDataSize();

                            if (fData != 0 && i32BlockSize > 0)
                            {
                                printf("FunctionID:\t%#X\n", fData->FunctionID);
                                printf("InstanceID:\t%d\n", fData->InstanceID);
                                printf("Blocknumber:\t%d\n", fData->Blocknumber);
                                printf("BlockData:\n");
                                GIrc::printHexArray(fData->Blockdata, i32BlockSize, 32);
                            }
                            else
                            {
                                printf("Error: No data!\n");
                            }
                        }
                        else
                        {
                            printf("Error: Could not execute GetLogFile.\n");
                        }

                        sessionCmd.setSessionControlCommand(false);

                        if (conn.executeCommand(sessionCmd))
                        {
                            printf("Session Closed.\n");
                        }
                        else
                        {
                            printf("Error: Session Close failed.\n");
                        }
                        conn.close();
                    }
                    else
                    {
                        printf("Error: Could not execute Session Open.\n");
                    }
                    ret = 0;
                }
            }
            else if (stricmp("Startoperation", argv[2]) == 0)
            {
                if (argc > 4)
                {
                    printf("Inside Startoperation\n");
                    GIrc::CGIrcCommandStartOperation* nCmd =
                        new GIrc::CGIrcCommandStartOperation;
                    nCmd->setInternalCommand(static_cast<GIrc::EDevIrcFunctionID>(parseIntValue(argv[3])),
                                             parseIntValue(argv[4]));
                    cmd = nCmd;
                    ret = 0;
                }
            }
            else if (stricmp("Data", argv[2]) == 0)
            {
                printf("Not yet supported. Sorry.\n");
                ret = 0;
            }
            else if (stricmp("Status", argv[2]) == 0)
            {
                printf("Not yet supported. Sorry.\n");
                ret = 0;
            }
            else if (stricmp("Write_Misc", argv[2]) == 0)
            {
                if (argc > 5)
                {
                    GIrc::Misc_LogEntry(argv[3], argv[4][0], argv[5], false, 0);
                    ret = 0;
                }
            }
            if (cmd != 0)
            {
                printf("Executing...\n");
                if (conn.executeCommand(*cmd))
                {
                    printf("Succeed!\n");
                }
                else
                {
                    printf("Error during execution!\n");
                }
            }

            conn.close();
            printf("closed.\n");
        }
        else
        {
            printf("Open Failed!\n");
            ret = 0;
        }
    }

    if (ret < 0)
    {
        usage(argv[0]);
    }

    return ret;
}
