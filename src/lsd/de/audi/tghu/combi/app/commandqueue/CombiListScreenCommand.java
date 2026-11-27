/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app.commandqueue;

import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.CombiListFrame;
import de.audi.tghu.combi.app.CombiStatusFrame;
import de.audi.tghu.combi.app.Logger;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import de.audi.tghu.combi.app.commandqueue.CombiScreenCommand;
import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.pool.CombiFramePool;

public class CombiListScreenCommand
implements CombiScreenCommand {
    private CombiStatusFrame statusFrameData = null;
    private CombiListFrame listFrameData = null;
    private int commandStep = 1;
    private int id = -1;

    public CombiListScreenCommand(CombiStatusFrame combiStatusFrame, CombiListFrame combiListFrame, boolean bl) {
        this.statusFrameData = combiStatusFrame;
        this.listFrameData = combiListFrame;
    }

    public void setData(CombiStatusFrame combiStatusFrame, CombiListFrame combiListFrame) {
        this.statusFrameData = combiStatusFrame;
        this.listFrameData = combiListFrame;
    }

    public void execute() {
        CombiDriver.getInstance().updateStyle(this.getStatusFrameData());
        if (!CombiDisplayStatus.getInstance().isProcessMFLEvents()) {
            CombiDriver.getInstance().updateListFrameDraw(CombiDisplayStatus.getInstance().listFrameIsWritable(), this);
        } else {
            CombiDriver.getInstance().updateStatusFrameDraw(CombiDisplayStatus.getInstance().statusFrameIsWritable(), this);
            CombiDriver.getInstance().updateListFrameDraw(CombiDisplayStatus.getInstance().listFrameIsWritable(), this);
        }
        if (this.getListFrameData().isUpdated()) {
            this.updateFirstFrame(CombiDisplayStatus.getInstance().listFrameIsWritable());
        } else if (this.getStatusFrameData().isUpdated()) {
            this.updateSecondFrame(CombiDisplayStatus.getInstance().statusFrameIsWritable());
        } else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245263);
            this.setCommandStep(4);
            CombiCommandQueue.getInstance().finishActiveCommand();
        }
    }

    public void reset() {
        this.setCommandStep(1);
        this.statusFrameData.setUpdated(true);
        this.statusFrameData.setDSIResponseExpected(false);
        this.listFrameData.setUpdated(true);
        this.listFrameData.setDSIResponseExpected(false);
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
    }

    public void abort() {
        this.setCommandStep(4);
        this.statusFrameData.setUpdated(false);
        this.statusFrameData.setDSIResponseExpected(false);
        this.listFrameData.setUpdated(false);
        this.listFrameData.setDSIResponseExpected(false);
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
    }

    public CombiListFrame getListFrameData() {
        return this.listFrameData;
    }

    public int getCommandStep() {
        return this.commandStep;
    }

    public void setCommandStep(int n) {
        this.commandStep = n;
    }

    public CombiStatusFrame getStatusFrameData() {
        return this.statusFrameData;
    }

    public void updateFirstFrame(boolean bl) {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245264);
        this.setCommandStep(2);
        CombiDriver.getInstance().updateListFrameShow(bl, this);
    }

    public void updateSecondFrame(boolean bl) {
        if (!CombiDisplayStatus.getInstance().isProcessMFLEvents()) {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245265);
            CombiDriver.getInstance().updateStatusFrameDraw(CombiDisplayStatus.getInstance().statusFrameIsWritable(), this);
        }
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245266);
        this.setCommandStep(3);
        CombiDriver.getInstance().updateStatusFrameShow(bl, this);
    }

    public int getFrameID() {
        return 2;
    }

    public void dsiResponse(int n) {
        if (n == 2) {
            if (this.commandStep == 2) {
                if (this.listFrameData.isDSIResponseExpected()) {
                    this.listFrameData.setDSIResponseExpected(false);
                    this.listFrameData.setUpdated(false);
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiListScreenCommand#dsiResponse] DSI Response for showFrame(list) received; id %1", (long)this.id);
                    if (CombiDisplayStatus.getInstance().getListFrameState() == 1) {
                        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245267);
                        CombiCommandQueue.getInstance().clearQueueForBlindUsage();
                        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245268);
                        this.setCommandStep(4);
                        CombiCommandQueue.getInstance().finishActiveCommand();
                        CombiDisplayStatus.getInstance().setResetModel();
                    } else if (this.getStatusFrameData().isUpdated()) {
                        this.updateSecondFrame(CombiDisplayStatus.getInstance().statusFrameIsWritable());
                    } else {
                        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245269);
                        this.setCommandStep(4);
                        CombiCommandQueue.getInstance().finishActiveCommand();
                    }
                } else {
                    Logger.getInstance().COMBI_COMMANDS.log(10000, 1245270);
                }
            } else if (this.commandStep == 3) {
                if (this.statusFrameData.isDSIResponseExpected()) {
                    this.statusFrameData.setDSIResponseExpected(false);
                    this.statusFrameData.setUpdated(false);
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiListScreenCommand#dsiResponse] DSI Response for showFrame(status) received; id %1", (long)this.id);
                    this.setCommandStep(4);
                    CombiCommandQueue.getInstance().finishActiveCommand();
                } else {
                    Logger.getInstance().COMBI_COMMANDS.log(10000, 1245271);
                }
            } else {
                Logger.getInstance().COMBI_COMMANDS.log(10000, "[CombiListScreenCommand#dsiResponse] Unexpected DSIRespons received. Step: %1", (long)this.commandStep);
            }
        } else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245272);
        }
    }

    public void deinitialize() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.commandStep = -1;
        this.listFrameData.deinitialize();
        CombiFramePool.getInstance().add(this.listFrameData);
        this.listFrameData = null;
        this.statusFrameData.deinitialize();
        CombiFramePool.getInstance().add(this.statusFrameData);
        this.statusFrameData = null;
        CombiCommandPool.getInstance().add(this);
    }

    public int getStyle() {
        return this.getStatusFrameData().getStyle().value;
    }

    public boolean isHidden() {
        return false;
    }

    public void setHidden(boolean bl) {
    }

    public int getID() {
        return this.id;
    }

    public void setID(int n) {
        this.id = n;
    }

    public void rollback() {
    }
}

