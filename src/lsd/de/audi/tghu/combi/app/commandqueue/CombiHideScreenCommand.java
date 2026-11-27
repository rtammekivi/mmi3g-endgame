// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.combi.app.commandqueue;

import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.pool.CombiFramePool;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.Logger;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiStatusFrame;

public class CombiHideScreenCommand implements CombiScreenCommand
{
    private final int frameID;
    private int frameToHideID;
    private int commandStep;
    private CombiStatusFrame statusFrameData;
    private int id;
    
    public CombiHideScreenCommand(final CombiStatusFrame statusFrameData, final int frameToHideID) {
        this.frameID = 0;
        this.frameToHideID = 0;
        this.commandStep = 1;
        this.statusFrameData = null;
        this.id = -1;
        this.statusFrameData = statusFrameData;
        this.frameToHideID = frameToHideID;
    }
    
    public int getFrameID() {
        return 0;
    }
    
    public int getFrameToHideID() {
        return this.frameToHideID;
    }
    
    public void setData(final CombiStatusFrame statusFrameData, final int frameToHideID) {
        this.statusFrameData = statusFrameData;
        this.frameToHideID = frameToHideID;
    }
    
    public void execute() {
        this.updateFirstFrame(true);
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
    
    public void dsiResponse(final int n) {
        if (n == 2) {
            if (this.statusFrameData.isDSIResponseExpected()) {
                if (this.commandStep == 2) {
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiHideFrameCommand#dsiResponse] DSI response received (id %1) ", this.id);
                    this.statusFrameData.setDSIResponseExpected(false);
                    this.setCommandStep(4);
                    CombiCommandQueue.getInstance().finishActiveCommand();
                }
                else {
                    Logger.getInstance().COMBI_COMMANDS.log(10000000, "[CombiHideFrameCommand#dsiResponse] DSI Response during unknown Command Step received: %1", this.commandStep);
                }
            }
            else {
                Logger.getInstance().COMBI_COMMANDS.log(10000, 1245277);
            }
        }
        else {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245278);
        }
    }
    
    public void updateFirstFrame(final boolean b) {
        if (this.frameToHideID == 2) {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245279);
            this.setCommandStep(2);
            CombiDriver.getInstance().hideListFrame(this);
        }
        else if (this.frameToHideID == 3) {
            Logger.getInstance().COMBI_COMMANDS.log(10000000, 1245280);
            this.setCommandStep(2);
            CombiDriver.getInstance().hideNaviFrame(this);
        }
        else {
            Logger.getInstance().COMBI_COMMANDS.log(10000, 1245281);
            this.setCommandStep(4);
            CombiCommandQueue.getInstance().finishActiveCommand();
        }
    }
    
    public void updateSecondFrame(final boolean b) {
    }
    
    public void setCommandStep(final int commandStep) {
        this.commandStep = commandStep;
    }
    
    public CombiStatusFrame getStatusFrameData() {
        return this.statusFrameData;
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
        return 0;
    }
    
    public boolean isHidden() {
        return false;
    }
    
    public void setHidden(final boolean b) {
    }
    
    public int getID() {
        return this.id;
    }
    
    public void setID(final int id) {
        this.id = id;
    }
    
    public void rollback() {
    }
}
