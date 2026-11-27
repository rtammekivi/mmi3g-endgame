/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app.commandqueue;

import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.CombiStatusFrame;
import de.audi.tghu.combi.app.Logger;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import de.audi.tghu.combi.app.commandqueue.CombiScreenCommand;
import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.pool.CombiFramePool;

public class CombiStatusScreenCommand
implements CombiScreenCommand {
    private CombiStatusFrame statusFrameData = null;
    private int commandStep = 1;
    private int id = -1;

    public CombiStatusScreenCommand(CombiStatusFrame combiStatusFrame, boolean bl) {
        this.statusFrameData = combiStatusFrame;
    }

    public void setData(CombiStatusFrame combiStatusFrame) {
        this.statusFrameData = combiStatusFrame;
    }

    public void execute() {
        CombiDriver.getInstance().updateStyle(this.getStatusFrameData());
        CombiDriver.getInstance().updateStatusFrameDraw(CombiDisplayStatus.getInstance().statusFrameIsWritable(), this);
        if (this.getStatusFrameData().isUpdated()) {
            this.updateFirstFrame(CombiDisplayStatus.getInstance().statusFrameIsWritable());
        } else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245263);
            this.setCommandStep(4);
            CombiCommandQueue.getInstance().finishActiveCommand();
        }
    }

    public void reset() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.setCommandStep(1);
        this.statusFrameData.setUpdated(true);
        this.statusFrameData.setDSIResponseExpected(false);
    }

    public void abort() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.setCommandStep(4);
        this.statusFrameData.setUpdated(false);
        this.statusFrameData.setDSIResponseExpected(false);
    }

    public CombiStatusFrame getStatusFrameData() {
        return this.statusFrameData;
    }

    public int getCommandStep() {
        return this.commandStep;
    }

    public void setCommandStep(int n) {
        this.commandStep = n;
    }

    public void updateFirstFrame(boolean bl) {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245273);
        this.setCommandStep(2);
        CombiDriver.getInstance().updateStatusFrameShow(bl, this);
    }

    public void updateSecondFrame(boolean bl) {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245274);
        this.setCommandStep(3);
        CombiDriver.getInstance().updateListFrameShow(true, this);
    }

    public int getFrameID() {
        return 1;
    }

    public void dsiResponse(int n) {
        if (n == 2) {
            if (this.statusFrameData.isDSIResponseExpected()) {
                if (this.commandStep == 2) {
                    this.statusFrameData.setDSIResponseExpected(false);
                    this.setCommandStep(4);
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245275);
                    CombiCommandQueue.getInstance().finishActiveCommand();
                } else if (this.commandStep == 3) {
                    this.statusFrameData.setDSIResponseExpected(false);
                    this.setCommandStep(4);
                    CombiCommandQueue.getInstance().finishActiveCommand();
                } else {
                    Logger.getInstance().COMBI_COMMANDS.log(10000, "[CombiStatusScreenCommand#dsiResponse] DSI Response during unknown Command Step received: %1", (long)this.commandStep);
                }
            } else {
                Logger.getInstance().COMBI_COMMANDS.log(10000, "[CombiStatusScreenCommand#dsiResponse] Unexpected DSI Response received. Step: %1", (long)this.commandStep);
            }
        } else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245276);
        }
    }

    public void deinitialize() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.commandStep = -1;
        this.statusFrameData.deinitialize();
        CombiFramePool.getInstance().add(this.statusFrameData);
        this.statusFrameData = null;
        CombiCommandPool.getInstance().add(this);
    }

    public int getStyle() {
        return -1;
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

