/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.hmi.combi.CombiConnector;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.combi.FrameElement;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.pool.CombiFramePool;

public class CombiWidgetConnector
implements CombiConnector {
    private static CombiWidgetConnector combiWidgetConnector;
    private LogChannel logChan;
    private CombiCommandQueue commandQueue;
    public CombiElementBank combiElementBank;
    private boolean firstTime = true;
    private int signSetVersion = 2;

    private CombiWidgetConnector() {
        this.logChan = CombiDriver.getInstance().getLogger().COMBI_WIDGETCONNECTOR;
        this.commandQueue = CombiCommandQueue.getInstance();
        this.logChan.log(10000000, 1245220);
    }

    public void paint(FrameElement frameElement, boolean bl) {
        this.logChan.log(10000000, "[CombiWidgetConnector#paint] paint called from combiscreen, hidden: %1", bl);
        if (this.firstTime) {
            this.firstTime = false;
            CombiCommandQueue.getInstance().lastCommandFrameID = 1;
            CombiCommandQueue.getInstance().lastShowableFrameID = 1;
        }
        switch (frameElement.frameID) {
            case 3: {
                this.logChan.log(10000000, 1245221);
                this.commandQueue.addCommand(CombiCommandPool.getInstance().getNewStatusCommand(CombiFramePool.getInstance().getNewStatusFrame(this.combiElementBank, false)));
                break;
            }
            case 2: {
                this.logChan.log(10000000, 1245222);
                this.commandQueue.addCommand(CombiCommandPool.getInstance().getNewListCommand(CombiFramePool.getInstance().getNewStatusFrame(this.combiElementBank, false), CombiFramePool.getInstance().getNewListFrame(this.combiElementBank, false)));
                break;
            }
            case 1: {
                this.logChan.log(10000000, 1245223);
                this.commandQueue.addCommand(CombiCommandPool.getInstance().getNewNaviCommand(CombiFramePool.getInstance().getNewStatusFrame(this.combiElementBank, false), CombiFramePool.getInstance().getNewNaviFrame(this.combiElementBank, false), bl));
                break;
            }
            default: {
                this.logChan.log(10000, "[CombiWidgetConnector#paint] Wrong FrameID or ID not supported: %1", (long)frameElement.frameID);
            }
        }
    }

    public static synchronized CombiWidgetConnector getInstance() {
        if (combiWidgetConnector == null) {
            combiWidgetConnector = new CombiWidgetConnector();
            CombiWidgetConnector.combiWidgetConnector.combiElementBank = CombiElementBank.getInstance();
        }
        return combiWidgetConnector;
    }

    public int getCombiVersion() {
        if (CombiDisplayStatus.getInstance().combiInfoVersion == null) {
            return -1;
        }
        return CombiDisplayStatus.getInstance().combiInfoVersion.variant;
    }

    public void setSignSetVersion(int n) {
        this.signSetVersion = n;
    }

    public int getSignSetVersion() {
        return this.signSetVersion;
    }

    public boolean processMFLEvents() {
        return CombiDisplayStatus.getInstance().isProcessMFLEvents();
    }
}

