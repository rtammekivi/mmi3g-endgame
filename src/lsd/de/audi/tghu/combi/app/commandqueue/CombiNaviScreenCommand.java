/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app.commandqueue;

import de.audi.tghu.combi.app.CombiAppConnector;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.CombiNaviFrame;
import de.audi.tghu.combi.app.CombiStatusFrame;
import de.audi.tghu.combi.app.Logger;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import de.audi.tghu.combi.app.commandqueue.CombiScreenCommand;
import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.pool.CombiFramePool;

public class CombiNaviScreenCommand
implements CombiScreenCommand {
    private CombiStatusFrame statusFrameData = null;
    private CombiNaviFrame naviFrameData = null;
    private int commandStep = 1;
    private boolean hidden = false;
    private int id = -1;

    public CombiNaviScreenCommand(CombiStatusFrame combiStatusFrame, CombiNaviFrame combiNaviFrame, boolean bl) {
        this.statusFrameData = combiStatusFrame;
        this.naviFrameData = combiNaviFrame;
        this.hidden = bl;
    }

    public void setData(CombiStatusFrame combiStatusFrame, CombiNaviFrame combiNaviFrame) {
        this.statusFrameData = combiStatusFrame;
        this.naviFrameData = combiNaviFrame;
    }

    public void execute() {
        if (!this.hidden) {
            if (!this.hidden) {
                CombiDriver.getInstance().updateStyle(this.getStatusFrameData());
            }
            CombiDriver.getInstance().updateStatusFrameDraw(CombiDisplayStatus.getInstance().statusFrameIsWritable(), this);
            CombiDriver.getInstance().updateNaviFrameDraw(CombiDisplayStatus.getInstance().naviFrameIsWritable(), this);
            if (this.getStatusFrameData().isUpdated()) {
                this.updateFirstFrame(CombiDisplayStatus.getInstance().statusFrameIsWritable());
            } else if (CombiAppConnector.getInstance().isRgActive()) {
                this.updateSecondFrame(CombiDisplayStatus.getInstance().naviFrameIsWritable());
            } else {
                Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiNaviScreenCommand#execute] rg already inactive. no showFrame send! Finishing command...");
                this.setCommandStep(4);
                this.setHidden(true);
                CombiCommandQueue.getInstance().finishActiveCommand();
            }
        } else {
            if (!this.getNaviFrameData().isUpdated()) {
                Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245255);
            } else {
                Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245256);
                CombiDriver.getInstance().updateNaviFrameDraw(CombiDisplayStatus.getInstance().naviFrameIsWritable(), this);
            }
            this.setCommandStep(4);
            CombiCommandQueue.getInstance().finishActiveCommand();
        }
    }

    public void reset() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.setCommandStep(1);
        this.statusFrameData.setUpdated(true);
        this.statusFrameData.setDSIResponseExpected(false);
        this.naviFrameData.setUpdated(true);
        this.naviFrameData.setDSIResponseExpected(false);
    }

    public void abort() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.setCommandStep(4);
        this.statusFrameData.setUpdated(false);
        this.statusFrameData.setDSIResponseExpected(false);
        this.naviFrameData.setUpdated(false);
        this.naviFrameData.setDSIResponseExpected(false);
    }

    public CombiNaviFrame getNaviFrameData() {
        return this.naviFrameData;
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
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245257);
        this.setCommandStep(2);
        CombiDriver.getInstance().updateStatusFrameShow(bl, this);
    }

    public void updateSecondFrame(boolean bl) {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245258);
        this.setCommandStep(3);
        CombiDriver.getInstance().updateNaviFrameShow(bl, this);
    }

    public int getFrameID() {
        return 3;
    }

    public void dsiResponse(int n) {
        if (n == 2) {
            if (this.commandStep == 2) {
                if (this.statusFrameData.isDSIResponseExpected()) {
                    this.statusFrameData.setDSIResponseExpected(false);
                    this.statusFrameData.setUpdated(false);
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiNaviScreenCommand#dsiResponse] DSI Response for showFrame(status) received; id %1", (long)this.id);
                    if (CombiAppConnector.getInstance().isRgActive()) {
                        this.updateSecondFrame(CombiDisplayStatus.getInstance().naviFrameIsWritable());
                    } else {
                        Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiNaviScreenCommand#dsiResponse] rg already inactive. no showFrame send! Finishing command...");
                        this.setCommandStep(4);
                        this.setHidden(true);
                        CombiCommandQueue.getInstance().finishActiveCommand();
                    }
                } else {
                    Logger.getInstance().COMBI_COMMANDS.log(10000, 1245259);
                }
            } else if (this.commandStep == 3) {
                if (this.naviFrameData.isDSIResponseExpected()) {
                    this.naviFrameData.setDSIResponseExpected(false);
                    this.naviFrameData.setUpdated(false);
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiNaviScreenCommand#dsiResponse] DSI Response for showFrame(navi) received (id %1)", (long)this.id);
                    this.setCommandStep(4);
                    CombiCommandQueue.getInstance().finishActiveCommand();
                } else {
                    Logger.getInstance().COMBI_COMMANDS.log(10000, 1245260);
                }
            } else {
                Logger.getInstance().COMBI_COMMANDS.log(10000, "[CombiNaviScreenCommand#dsiResponse] Unexpected DSIRespons received. Step: %1", (long)this.commandStep);
            }
        } else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245261);
        }
    }

    public void deinitialize() {
        CombiDisplayStatus.getInstance().setProcessMFLEvents(true);
        this.commandStep = -1;
        this.hidden = false;
        this.naviFrameData.deinitialize();
        CombiFramePool.getInstance().add(this.naviFrameData);
        this.naviFrameData = null;
        this.statusFrameData.deinitialize();
        CombiFramePool.getInstance().add(this.statusFrameData);
        this.statusFrameData = null;
        CombiCommandPool.getInstance().add(this);
    }

    public int getStyle() {
        return 5;
    }

    public boolean isHidden() {
        return this.hidden;
    }

    public void setHidden(boolean bl) {
        this.hidden = bl;
    }

    public int getID() {
        return this.id;
    }

    public void setID(int n) {
        this.id = n;
    }

    public void rollback() {
        Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245262);
        this.naviFrameData.rollback();
    }
}

