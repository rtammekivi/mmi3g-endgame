/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.CommandList;
import de.audi.tghu.commandlist.CommandListManager;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.commands.TMCCommand;
import org.dsi.ifc.tmc.TmcMessageExt;

public class RequestWindowCommand
extends TMCCommand {
    private long windowId;
    private int windowSize;
    private int offset;
    private int[] possibleIds;

    protected RequestWindowCommand(int n, int n2, int[] nArray, long l, AppTMC appTMC, LogChannel logChannel) {
        super(appTMC, logChannel);
        this.windowSize = n;
        this.offset = n2;
        this.possibleIds = nArray;
        this.windowId = l;
        this.logger.log(10000000, 328401);
    }

    public void execute() {
        this.logger.log(10000000, 328402, this.windowId, (long)this.windowSize, (long)this.offset);
        this.tmcApp.requestTMCWindow(this.windowSize, this.offset, this.possibleIds, this.windowId);
    }

    public void tmcWindowOne(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logger.log(10000000, 328403, (long)tmcMessageExtArray.length, l);
        this.defaultListener.tmcWindowOne(tmcMessageExtArray, l, n);
        this.commandList.commandFinished();
    }

    public void tmcWindowTwo(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logger.log(10000000, 328404, (long)tmcMessageExtArray.length, l);
        this.defaultListener.tmcWindowTwo(tmcMessageExtArray, l, n);
        this.commandList.commandFinished();
    }

    public void tmcWindowThree(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logger.log(10000000, 328405, (long)tmcMessageExtArray.length, l);
        this.defaultListener.tmcWindowThree(tmcMessageExtArray, l, n);
        this.commandList.commandFinished();
    }

    public void windowChange(long l) {
        this.logger.log(10000000, 328406, l, this.windowId);
        if (l == this.windowId) {
            this.logger.log(10000000, 328407);
        } else {
            this.logger.log(10000000, 328408);
            this.defaultListener.windowChange(l);
        }
    }

    public String toString() {
        return this.getClass().getName();
    }

    public static void createRequestWindowCmd(int n, int n2, int[] nArray, long l, AppTMC appTMC, LogChannel logChannel) {
        RequestWindowCommand requestWindowCommand = null;
        if (TMCConst.usingOnlyTwoWindows()) {
            if (l == 3L) {
                logChannel.log(10000000, 328409, l);
                return;
            }
            requestWindowCommand = new RequestWindowCommand(n, n2, nArray, l, appTMC, logChannel);
        } else if (TMCConst.readOutTmcMessagesDeactivated()) {
            if (l == 3L || l == 2L) {
                logChannel.log(10000000, 328410, l);
                return;
            }
            requestWindowCommand = new RequestWindowCommand(n, n2, nArray, l, appTMC, logChannel);
        } else {
            requestWindowCommand = new RequestWindowCommand(n, n2, nArray, l, appTMC, logChannel);
        }
        CommandListManager commandListManager = null;
        switch ((int)l) {
            case 1: {
                commandListManager = appTMC.getCmdListManagerOverview();
                break;
            }
            case 2: {
                commandListManager = appTMC.getCmdListManagerInvisibleReadout();
                break;
            }
            case 3: {
                commandListManager = appTMC.getCmdListManagerVisibleReadout();
                break;
            }
            default: {
                return;
            }
        }
        CommandList commandList = new CommandList(commandListManager);
        commandList.add(requestWindowCommand);
        commandListManager.setActiveCommandList(commandList);
    }
}

