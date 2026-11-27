// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.combi.app.commandqueue;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiWidgetConnector;
import de.audi.tghu.combi.app.pool.CombiFramePool;
import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.Logger;
import de.audi.atip.log.LogChannel;
import java.util.ArrayList;
import de.audi.tghu.combi.app.commandqueue.CombiHideScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiListScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiNaviScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiStatusScreenCommand;

public class CombiCommandQueue
{
    private ArrayList commands;
    private static CombiCommandQueue commandQueue;
    private boolean currentCommandActive;
    public int lastCommandFrameID;
    public int lastShowableFrameID;
    private LogChannel logChan;
    
    private CombiCommandQueue() {
        this.lastCommandFrameID = 1;
        this.lastShowableFrameID = 1;
        this.commands = new ArrayList();
        this.currentCommandActive = false;
        this.logChan = Logger.getInstance().COMBI_COMMANDS;
    }
    
    public void setLogchannel(final LogChannel logChan) {
        this.logChan = logChan;
    }
    
    public ArrayList getCommands() {
        return this.commands;
    }
    
    public static synchronized CombiCommandQueue getInstance() {
        if (CombiCommandQueue.commandQueue == null) {
            CombiCommandQueue.commandQueue = new CombiCommandQueue();
        }
        return CombiCommandQueue.commandQueue;
    }
    
    public CombiHideScreenCommand getNaviHideCommand() {
        return CombiCommandPool.getInstance().getNewHideCommand(CombiFramePool.getInstance().getNewStatusFrame(CombiWidgetConnector.getInstance().combiElementBank, true), 3);
    }
    
    public CombiHideScreenCommand getListHideCommand() {
        return CombiCommandPool.getInstance().getNewHideCommand(CombiFramePool.getInstance().getNewStatusFrame(CombiWidgetConnector.getInstance().combiElementBank, true), 2);
    }
    
    public synchronized void addCommand(final CombiScreenCommand combiScreenCommand) {
        int n = 1;
        if (!this.currentCommandActive) {
            n = 0;
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] addCommand called (no active command), frameID: %1, checking; id: %2", combiScreenCommand.getFrameID(), combiScreenCommand.getID());
        }
        else {
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] addCommand called (active command), frameID: %1,checking id: %2", combiScreenCommand.getFrameID(), combiScreenCommand.getID());
        }
        int n2 = this.lastCommandFrameID;
        int n3 = this.lastShowableFrameID;
        boolean b = false;
        int n4 = 0;
        if (this.commands.size() > 0) {
            for (int i = 0; i < this.commands.size(); ++i) {
                final CombiScreenCommand combiScreenCommand2 = (CombiScreenCommand)this.commands.get(i);
                if (combiScreenCommand2.getFrameID() == 2) {
                    b = false;
                }
                else if (combiScreenCommand2.getFrameID() == 0 && ((CombiHideScreenCommand)combiScreenCommand2).getFrameToHideID() == 2) {
                    b = true;
                }
                if (!combiScreenCommand2.isHidden()) {
                    if (combiScreenCommand2.getFrameID() != 0) {
                        n3 = combiScreenCommand2.getFrameID();
                    }
                    n2 = combiScreenCommand2.getFrameID();
                }
                else {
                    ++n4;
                }
            }
        }
        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] lastCommand: %1, lastShowable: %2", n2, n3);
        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] hideCommand found in queue: %1", b);
        switch (combiScreenCommand.getFrameID()) {
            case 1: {
                if (n3 == 2 && !b) {
                    this.logChan.log(10000000, "[CombiCommandQueue#addCommand] last showable frame was list, adding hide-list-frame command");
                    this.commands.add(this.getListHideCommand());
                }
                this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new command");
                this.commands.add(combiScreenCommand);
                n3 = 1;
                n2 = 1;
                break;
            }
            case 3: {
                if (!combiScreenCommand.isHidden()) {
                    if (n3 == 2) {
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new navi-command");
                        this.commands.add(combiScreenCommand);
                        n3 = 3;
                        n2 = 3;
                        if (!b) {
                            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] last showable frame was list, adding hidelist-command");
                            this.commands.add(this.getListHideCommand());
                            n2 = 0;
                        }
                    } else {
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new navi-command");
                        this.commands.add(combiScreenCommand);
                        n3 = 3;
                        n2 = 3;
                    }
                } else {
                    ++n4;
                    this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new (hidden) navi-command");
                    this.commands.add(combiScreenCommand);
                    n2 = 3;
                }
                break;
            }
            case 2: {
                this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new list-command");
                this.commands.add(combiScreenCommand);
                n3 = 2;
                n2 = 2;
                break;
            }
            case 0: {
                this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new hidenavi-command");
                this.commands.add(combiScreenCommand);
                n2 = 0;
                break;
            }
            default: {
                this.logChan.log(10000, "[CombiCommandQueue#addCommand] unknown frame ID: " + combiScreenCommand.getFrameID());
                break;
            }
        }
        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] starting merging commands... (%1 commands in queue)", this.commands.size());
        if (this.commands.size() > 1 + n) {
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] lastCommand: %1, lastShowable: %2", n2, n3);
            final int[] array = { 0, 0, 0, 0, 0 };
            final int[] array2 = { 0, 0, 0, 0, 0 };
            final int[] array3 = { -1, -1, -1, -1, 0 };
            final boolean[] array4 = { false, false, false, false };
            for (int j = 0; j < this.commands.size(); ++j) {
                final CombiScreenCommand combiScreenCommand3 = (CombiScreenCommand)this.commands.get(j);
                this.logChan.log(10000000, "[CombiCommandQueue#addCommand] command nr %1, frame: %2, id: %3 ", j, combiScreenCommand3.getFrameID(), combiScreenCommand3.getID());
                this.logChan.log(10000000, "[CombiCommandQueue#addCommand] hidden=%1", combiScreenCommand3.isHidden());
            }
            CombiScreenCommand combiScreenCommand4 = null;
            for (int k = n; k < this.commands.size(); ++k) {
                combiScreenCommand4 = (CombiScreenCommand)this.commands.get(k);
                if (!combiScreenCommand4.isHidden()) {
                    ++array[combiScreenCommand4.getFrameID()];
                    array3[combiScreenCommand4.getFrameID()] = k;
                }
                else {
                    ++array[4];
                    array3[4] = k;
                }
                if (combiScreenCommand4.getFrameID() == 0) {
                    ++array2[((CombiHideScreenCommand)this.commands.get(k)).getFrameToHideID()];
                }
            }
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] command count: %1, %2, %3", array[0], array[1], array[2]);
            this.logChan.log(10000000, "%1, %2", array[3], array[4]);
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] hideCommand c: %1, %2, %3", array2[0], array2[1], array2[2]);
            this.logChan.log(10000000, "%1", array2[3]);
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] lastPositions: %1, %2, %3", array3[0], array3[1], array3[2]);
            this.logChan.log(10000000, "%1, %2", array3[3], array3[4]);
            switch (n3) {
                case 2: {
                    if (array[2] >= 2) {
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new list-command based on last commands");
                        this.commands.add(array3[n3] + 1, this.createMergedListCommand(n));
                        break;
                    }
                    break;
                }
                case 3: {
                    if (array[3] >= 2) {
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new navi-command based on last commands");
                        this.commands.add(array3[n3] + 1, this.createMergedNaviCommand(n));
                        break;
                    }
                    break;
                }
                case 1: {
                    if (array[1] >= 2) {
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] adding new status-command based on last commands");
                        this.commands.add(array3[n3] + 1, this.createMergedStatusCommand(n));
                        break;
                    }
                    break;
                }
                default: {
                    this.logChan.log(10000, "[CombiCommandQueue#addCommand] error for localLastShowableFrameID during merging: %1", n3);
                    break;
                }
            }
            for (int l = this.commands.size() - 2; l > n - 1; --l) {
                final CombiScreenCommand combiScreenCommand5 = (CombiScreenCommand)this.commands.get(l);
                if (combiScreenCommand5.getFrameID() != 0) {
                    if (array[combiScreenCommand5.getFrameID()] >= 2 && n3 == combiScreenCommand5.getFrameID() && !combiScreenCommand5.isHidden() && array3[combiScreenCommand5.getFrameID()] + 1 != l) {
                        this.commands.remove(l);
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] removing at position %1 (id: %2)", l, combiScreenCommand5.getID());
                        combiScreenCommand5.deinitialize();
                    }
                    else if (n3 != combiScreenCommand5.getFrameID() && !combiScreenCommand5.isHidden()) {
                        combiScreenCommand5.rollback();
                        this.commands.remove(l);
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] removing at position %1 (id: %2)", l, combiScreenCommand5.getID());
                        combiScreenCommand5.deinitialize();
                    }
                    else {
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] ignoring hidden navi-command (id: %1)", combiScreenCommand5.getID());
                    }
                }
                else {
                    final int frameToHideID2 = ((CombiHideScreenCommand)combiScreenCommand5).getFrameToHideID();
                    if (array2[frameToHideID2] > 1) {
                        if (!array4[frameToHideID2]) {
                            array4[frameToHideID2] = true;
                        }
                        else {
                            this.commands.remove(l);
                            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] removing duplicate hide-command at position %1 (id: %2)", l, combiScreenCommand5.getID());
                            combiScreenCommand5.deinitialize();
                        }
                    }
                }
            }
            if (n4 > 1) {
                final CombiScreenCommand mergedHiddenNaviCommand = this.createMergedHiddenNaviCommand(n);
                this.logChan.log(10000000, "[CombiCommandQueue#addCommand] hiddenNaviFrameCount > 1, creating merged hidden command (id: %1), based on deltas ", mergedHiddenNaviCommand.getID());
                this.commands.add(array3[4] + 1, mergedHiddenNaviCommand);
                for (int n6 = array3[4]; n6 > 0; --n6) {
                    final CombiScreenCommand combiScreenCommand6 = (CombiScreenCommand)this.commands.get(n6);
                    if (combiScreenCommand6.isHidden()) {
                        this.commands.remove(n6);
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] removing old hidden command (id: %1) at position %2", combiScreenCommand6.getID(), n6);
                        combiScreenCommand6.deinitialize();
                    }
                }
            }
            int n7 = -1;
            for (int n8 = this.commands.size() - 1; n8 > n - 1; --n8) {
                final CombiScreenCommand combiScreenCommand7 = (CombiScreenCommand)this.commands.get(n8);
                if (combiScreenCommand7.getFrameID() == 2) {
                    final int frameID = combiScreenCommand7.getFrameID();
                    n7 = n8;
                }
                else if (combiScreenCommand7.getFrameID() == 0) {
                    final int frameToHideID = ((CombiHideScreenCommand)combiScreenCommand7).getFrameToHideID();
                    if (n8 < n7) {
                        this.commands.remove(n8);
                        this.logChan.log(10000000, "[CombiCommandQueue#addCommand] removing unnecessary hidden command (id: %1) at position %2; a corresponding command is following, no hiding necessary", combiScreenCommand7.getID(), n8);
                        combiScreenCommand7.deinitialize();
                    }
                }
            }
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] merging finished");
        }
        else {
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] no merging necessary");
        }
        if (!this.currentCommandActive && this.commands.size() > 0 && CombiDisplayStatus.getInstance().status == 1) {
            this.logChan.log(10000000, "[CombiCommandQueue#addCommand] no command currently active, starting next command");
            CombiDriver.getInstance().dsiNoResponseCounter = 0;
            this.executeNextCommand();
        }
    }
    
    public synchronized CombiScreenCommand getActiveCommand() {
        if (!this.commands.isEmpty() && this.currentCommandActive) {
            return (CombiScreenCommand)this.commands.get(0);
        }
        return null;
    }
    
    public synchronized void executeNextCommand() {
        if (CombiDriver.getInstance().debugMode) {
            Logger.getInstance().COMBI_COMMANDS.log(10000, 1245282);
            if (!this.currentCommandActive) {
                this.commands.clear();
            }
            return;
        }
        if (!this.commands.isEmpty() && !this.currentCommandActive) {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#executeNextCommand] executing next command (id " + ((CombiScreenCommand)this.commands.get(0)).getID() + "), commands in list: " + this.commands.size());
            this.currentCommandActive = true;
            ((CombiScreenCommand)this.commands.get(0)).execute();
        }
        else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245283);
        }
    }
    
    private boolean addANewCommand() {
        if (this.commands.size() == 0) {
            return true;
        }
        for (int i = 0; i < this.commands.size(); ++i) {
            CombiScreenCommand combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
            if (combiScreenCommand.getFrameID() == 1) {
                return false;
            }
        }
        return true;
    }
    
    public synchronized void reinitializeNew() {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245284);
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245285);
        ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(18));
        if (choiceModelApp.getValue() == 2) {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245286);
            this.addCommand(CombiCommandPool.getInstance().getNewNaviCommand(CombiFramePool.getInstance().getNewStatusFrame(CombiWidgetConnector.getInstance().combiElementBank, true), CombiFramePool.getInstance().getNewNaviFrame(CombiWidgetConnector.getInstance().combiElementBank, true), false));
        } else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245287);
            this.addCommand(CombiCommandPool.getInstance().getNewStatusCommand(CombiFramePool.getInstance().getNewStatusFrame(CombiWidgetConnector.getInstance().combiElementBank, true)));
        }
        if (this.commands.size() > 0) {
            for (int i = this.commands.size() - 1; i >= 0; --i) {
                CombiScreenCommand combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
                Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#reinitialize] command position " + i + ", frame: " + combiScreenCommand.getFrameID() + ", id: " + combiScreenCommand.getID());
                if (combiScreenCommand.getFrameID() == 2) {
                    this.commands.remove(i);
                    CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#reinitialize] removing id " + combiScreenCommand.getID());
                }
            }
        }
    }
    
    protected synchronized void finishActiveCommand() {
        if (!this.commands.isEmpty() && this.currentCommandActive) {
            final CombiScreenCommand combiScreenCommand = (CombiScreenCommand)this.commands.get(0);
            Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#finishActiveCommand] finishing active command (id: " + combiScreenCommand.getID() + "; frame:" + combiScreenCommand.getFrameID() + "), commands in list: " + (this.commands.size() - 1));
            if (!combiScreenCommand.isHidden()) {
                this.lastCommandFrameID = combiScreenCommand.getFrameID();
                if (combiScreenCommand.getFrameID() != 0) {
                    this.lastShowableFrameID = this.lastCommandFrameID;
                }
            }
            this.commands.remove(0);
            combiScreenCommand.deinitialize();
            this.currentCommandActive = false;
            if (!this.commands.isEmpty()) {
                Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245289);
                CombiDriver.getInstance().dsiNoResponseCounter = 0;
                this.executeNextCommand();
            }
        }
    }
    
    public synchronized void abortActiveCommand() {
        if (!this.commands.isEmpty() && this.currentCommandActive) {
            final CombiScreenCommand combiScreenCommand = (CombiScreenCommand)this.commands.get(0);
            Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#abortActiveCommand] aborting current command (id: " + combiScreenCommand.getID() + "), commands in list: " + this.commands.size());
            CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
            combiScreenCommand.abort();
            this.commands.remove(0);
            combiScreenCommand.deinitialize();
            this.currentCommandActive = false;
        }
    }
    
    public synchronized void resetActiveCommand() {
        if (!this.commands.isEmpty() && this.currentCommandActive) {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#resetActiveCommand] resetting current command, commands in list: " + this.commands.size());
            ((CombiScreenCommand)this.commands.get(0)).reset();
            CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
            this.currentCommandActive = false;
        }
    }
    
    public synchronized void clearQueue() {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiCommandQueue#clearQueue] clearQueue called, commands in list: " + this.commands.size());
        if (!this.currentCommandActive) {
            for (int i = 0; i < this.commands.size(); ++i) {
                ((CombiScreenCommand)this.commands.get(i)).deinitialize();
            }
            this.commands.clear();
        }
        CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
    }
    
    public synchronized boolean isNextCommandHiddenNaviCommand() {
        if (!this.commands.isEmpty() && !this.currentCommandActive && ((CombiScreenCommand)this.commands.get(0)).isHidden()) {
            return true;
        }
        return false;
    }
    
    public synchronized void clearQueueForBlindUsage() {
        if (this.commands.size() > 1) {
            for (int i = this.commands.size() - 1; i > 0; --i) {
                final CombiScreenCommand combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
                this.logChan.log(10000000, "[CombiCommandQueue#clearQueueForBlindUsage] id %1; frame %2, in queue: %3", combiScreenCommand.getID(), i, combiScreenCommand.getFrameID());
                this.logChan.log(10000000, "(hidden: %2)", combiScreenCommand.isHidden());
                if (combiScreenCommand.getFrameID() != 2) {
                    this.logChan.log(10000000, "[CombiCommandQueue#clearQueueForBlindUsage] ignoring command %1 in queue", i);
                }
                else {
                    this.commands.remove(i);
                    this.logChan.log(10000000, "[CombiCommandQueue#clearQueueForBlindUsage] deleting command %1 in queue", i);
                }
            }
        }
        CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
    }
    
    private void copyStatusFrameData(final CombiScreenCommand combiScreenCommand, final CombiScreenCommand combiScreenCommand2) {
        if (combiScreenCommand.getStatusFrameData().getStyle().dirty || (combiScreenCommand2.getStatusFrameData().getStyle().value != -1 && combiScreenCommand.getStatusFrameData().getStyle().value != combiScreenCommand2.getStatusFrameData().getStyle().value)) {
            combiScreenCommand2.getStatusFrameData().getStyle().dirty = true;
            combiScreenCommand.getStatusFrameData().getStyle().copy(combiScreenCommand2.getStatusFrameData().getStyle());
            combiScreenCommand2.getStatusFrameData().setUpdated(true);
        }
        combiScreenCommand2.getStatusFrameData().setBargraphVisible(combiScreenCommand.getStatusFrameData().isBargraphVisible());
        if (!combiScreenCommand.getStatusFrameData().isBargraphVisible()) {
            if (combiScreenCommand.getStatusFrameData().getCiElementTitle().dirty) {
                combiScreenCommand2.getStatusFrameData().getCiElementTitle().dirty = true;
                combiScreenCommand.getStatusFrameData().getCiElementTitle().copy(combiScreenCommand2.getStatusFrameData().getCiElementTitle());
                combiScreenCommand2.getStatusFrameData().setUpdated(true);
            }
            combiScreenCommand2.getStatusFrameData().getCiElementTitleCenter().dirty = false;
            combiScreenCommand2.getStatusFrameData().getCiElementTitleCenter().text = "";
            combiScreenCommand2.getStatusFrameData().getCiElementBargraph().dirty = false;
            combiScreenCommand2.getStatusFrameData().getCiElementBargraph().text = "";
        }
        else {
            if (combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().dirty) {
                combiScreenCommand2.getStatusFrameData().getCiElementTitleCenter().dirty = true;
                combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().copy(combiScreenCommand2.getStatusFrameData().getCiElementTitleCenter());
                combiScreenCommand2.getStatusFrameData().setUpdated(true);
            }
            combiScreenCommand2.getStatusFrameData().getCiElementTitle().dirty = false;
            combiScreenCommand2.getStatusFrameData().getCiElementTitle().text = "";
            if (combiScreenCommand.getStatusFrameData().getCiElementBargraph().dirty) {
                combiScreenCommand2.getStatusFrameData().getCiElementBargraph().dirty = true;
                combiScreenCommand.getStatusFrameData().getCiElementBargraph().copy(combiScreenCommand2.getStatusFrameData().getCiElementBargraph());
                combiScreenCommand2.getStatusFrameData().setUpdated(true);
            }
        }
        if (combiScreenCommand.getStatusFrameData().getCiElementSubtitle().dirty) {
            combiScreenCommand2.getStatusFrameData().getCiElementSubtitle().dirty = true;
            combiScreenCommand.getStatusFrameData().getCiElementSubtitle().copy(combiScreenCommand2.getStatusFrameData().getCiElementSubtitle());
            combiScreenCommand2.getStatusFrameData().setUpdated(true);
        }
    }
    
    private void copyListFrameData(final CombiListScreenCommand combiListScreenCommand, final CombiListScreenCommand combiListScreenCommand2) {
        if (combiListScreenCommand.getListFrameData().getCiElementListCursorBar().dirty) {
            combiListScreenCommand2.getListFrameData().getCiElementListCursorBar().dirty = true;
            combiListScreenCommand.getListFrameData().getCiElementListCursorBar().copy(combiListScreenCommand2.getListFrameData().getCiElementListCursorBar());
            combiListScreenCommand2.getListFrameData().setUpdated(true);
        }
        if (combiListScreenCommand.getListFrameData().getCiElementListLine1().dirty) {
            combiListScreenCommand2.getListFrameData().getCiElementListLine1().dirty = true;
            combiListScreenCommand.getListFrameData().getCiElementListLine1().copy(combiListScreenCommand2.getListFrameData().getCiElementListLine1());
            combiListScreenCommand2.getListFrameData().setUpdated(true);
        }
        if (combiListScreenCommand.getListFrameData().getCiElementListLine2().dirty) {
            combiListScreenCommand2.getListFrameData().getCiElementListLine2().dirty = true;
            combiListScreenCommand.getListFrameData().getCiElementListLine2().copy(combiListScreenCommand2.getListFrameData().getCiElementListLine2());
            combiListScreenCommand2.getListFrameData().setUpdated(true);
        }
        if (combiListScreenCommand.getListFrameData().getCiElementListLine3().dirty) {
            combiListScreenCommand2.getListFrameData().getCiElementListLine3().dirty = true;
            combiListScreenCommand.getListFrameData().getCiElementListLine3().copy(combiListScreenCommand2.getListFrameData().getCiElementListLine3());
            combiListScreenCommand2.getListFrameData().setUpdated(true);
        }
        if (combiListScreenCommand.getListFrameData().getCiElementListLine4().dirty) {
            combiListScreenCommand2.getListFrameData().getCiElementListLine4().dirty = true;
            combiListScreenCommand.getListFrameData().getCiElementListLine4().copy(combiListScreenCommand2.getListFrameData().getCiElementListLine4());
            combiListScreenCommand2.getListFrameData().setUpdated(true);
        }
    }
    
    private void copyNaviFrameData(final CombiNaviScreenCommand combiNaviScreenCommand, final CombiNaviScreenCommand combiNaviScreenCommand2) {
        if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToDest().dirty) {
            combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviDistToDest().dirty = true;
            combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToDest().copy(combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviDistToDest());
            combiNaviScreenCommand2.getNaviFrameData().setUpdated(true);
        }
        if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToMan().dirty) {
            combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviDistToMan().dirty = true;
            combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToMan().copy(combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviDistToMan());
            combiNaviScreenCommand2.getNaviFrameData().setUpdated(true);
        }
        if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToManBargraph().dirty) {
            combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviDistToManBargraph().dirty = true;
            combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToManBargraph().copy(combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviDistToManBargraph());
            combiNaviScreenCommand2.getNaviFrameData().setUpdated(true);
        }
        if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviRGI().dirty) {
            combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviRGI().dirty = true;
            combiNaviScreenCommand.getNaviFrameData().getCiElementNaviRGI().copy(combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviRGI());
            combiNaviScreenCommand2.getNaviFrameData().setUpdated(true);
        }
        if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviStreetName().dirty) {
            combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviStreetName().dirty = true;
            combiNaviScreenCommand.getNaviFrameData().getCiElementNaviStreetName().copy(combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviStreetName());
            combiNaviScreenCommand2.getNaviFrameData().setUpdated(true);
        }
        if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviTimeToArrival().dirty) {
            combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviTimeToArrival().dirty = true;
            combiNaviScreenCommand.getNaviFrameData().getCiElementNaviTimeToArrival().copy(combiNaviScreenCommand2.getNaviFrameData().getCiElementNaviTimeToArrival());
            combiNaviScreenCommand2.getNaviFrameData().setUpdated(true);
        }
    }
    
    private CombiScreenCommand createMergedListCommand(int n) {
        CombiListScreenCommand combiListScreenCommand = CombiCommandPool.getInstance().getNewListCommand(CombiFramePool.getInstance().getEmptyStatusFrame(), CombiFramePool.getInstance().getEmptyListFrame());
        CombiScreenCommand combiScreenCommand = null;
        CombiListScreenCommand combiListScreenCommand2 = null;
        for (int i = n; i < this.commands.size(); ++i) {
            combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
            if (combiScreenCommand.getFrameID() == 2) {
                combiListScreenCommand2 = (CombiListScreenCommand)combiScreenCommand;
                this.copyStatusFrameData(combiListScreenCommand2, combiListScreenCommand);
                this.copyListFrameData(combiListScreenCommand2, combiListScreenCommand);
            }
        }
        return combiListScreenCommand;
    }
    
    private CombiScreenCommand createMergedStatusCommand(int n) {
        CombiStatusScreenCommand combiStatusScreenCommand = CombiCommandPool.getInstance().getNewStatusCommand(CombiFramePool.getInstance().getEmptyStatusFrame());
        CombiScreenCommand combiScreenCommand = null;
        CombiStatusScreenCommand combiStatusScreenCommand2 = null;
        for (int i = n; i < this.commands.size(); ++i) {
            combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
            if (combiScreenCommand.getFrameID() == 1) {
                combiStatusScreenCommand2 = (CombiStatusScreenCommand)combiScreenCommand;
                this.copyStatusFrameData(combiStatusScreenCommand2, combiStatusScreenCommand);
            }
        }
        return combiStatusScreenCommand;
    }
    
    private CombiScreenCommand createMergedNaviCommand(int n) {
        CombiNaviScreenCommand combiNaviScreenCommand = CombiCommandPool.getInstance().getNewNaviCommand(CombiFramePool.getInstance().getEmptyStatusFrame(), CombiFramePool.getInstance().getEmptyNaviFrame(), false);
        CombiScreenCommand combiScreenCommand = null;
        CombiNaviScreenCommand combiNaviScreenCommand2 = null;
        for (int i = n; i < this.commands.size(); ++i) {
            combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
            if (combiScreenCommand.getFrameID() == 3) {
                combiNaviScreenCommand2 = (CombiNaviScreenCommand)combiScreenCommand;
                this.copyStatusFrameData(combiNaviScreenCommand2, combiNaviScreenCommand);
                this.copyNaviFrameData(combiNaviScreenCommand2, combiNaviScreenCommand);
            }
        }
        return combiNaviScreenCommand;
    }
    
    private CombiScreenCommand createMergedHiddenNaviCommand(int n) {
        CombiNaviScreenCommand combiNaviScreenCommand = CombiCommandPool.getInstance().getNewNaviCommand(CombiFramePool.getInstance().getEmptyStatusFrame(), CombiFramePool.getInstance().getEmptyNaviFrame(), false);
        combiNaviScreenCommand.setHidden(true);
        CombiScreenCommand combiScreenCommand = null;
        CombiNaviScreenCommand combiNaviScreenCommand2 = null;
        for (int i = n; i < this.commands.size(); ++i) {
            combiScreenCommand = (CombiScreenCommand)this.commands.get(i);
            if (!(combiScreenCommand.getFrameID() != 3 || !combiScreenCommand.isHidden())) {
                combiNaviScreenCommand2 = (CombiNaviScreenCommand)combiScreenCommand;
                this.copyNaviFrameData(combiNaviScreenCommand2, combiNaviScreenCommand);
            }
        }
        return combiNaviScreenCommand;
    }
    
    public synchronized boolean isCurrentCommandActive() {
        return this.currentCommandActive;
    }
    
    public synchronized boolean isEmpty() {
        return this.commands.isEmpty();
    }
    
    public synchronized int size() {
        return this.commands.size();
    }
}
