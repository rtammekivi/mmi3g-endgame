/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.combi.app.Logger;
import org.dsi.ifc.datadisplay.CVersion;

public class CombiDisplayStatus {
    public static final int COMBI_STATUS_NOTINITIALIZED = 0;
    public static final int COMBI_STATUS_RUNNING = 1;
    public static final int COMBI_STATUS_ERROR = 2;
    public static final int COMBI_STATUS_OFF = 3;
    private boolean processMFLEvents = true;
    protected CVersion combiInfoVersion = null;
    protected byte combiInfoNumOfStateLines = (byte)-1;
    protected byte combiInfoNumOfListLines = (byte)-1;
    public int status = -1;
    private static CombiDisplayStatus instance;
    private boolean resetCurrentStyle = false;
    private int naviFrameState = -1;
    private int naviFrameReason = -1;
    private int statusFrameState = -1;
    private int statusFrameReason = -1;
    private int listFrameState = -1;
    private int listFrameReason = -1;
    public static int BC_SCREEN_STATE_NORMAL;
    public static int BC_SCREEN_STATE_NAVI;
    public int bcScreenState = 0;

    public static synchronized CombiDisplayStatus getInstance() {
        if (instance == null) {
            instance = new CombiDisplayStatus();
        }
        return instance;
    }

    private CombiDisplayStatus() {
    }

    public synchronized boolean displayIsWriteable() {
        return true;
    }

    public synchronized boolean statusFrameIsWritable() {
        return true;
    }

    public synchronized boolean listFrameIsWritable() {
        return true;
    }

    public synchronized boolean naviFrameIsWritable() {
        return true;
    }

    public synchronized boolean listFrameIsHidden() {
        return this.listFrameState == 1;
    }

    public synchronized boolean naviFrameIsHidden() {
        return this.naviFrameState == 1;
    }

    public synchronized int getNaviFrameState() {
        return this.naviFrameState;
    }

    public synchronized int getNaviFrameReason() {
        return this.naviFrameReason;
    }

    public synchronized void setNaviFrameState(int n, int n2) {
        this.checkFrameStates(3, n, n2);
    }

    public synchronized int getStatusFrameState() {
        return this.statusFrameState;
    }

    public synchronized void setStatusFrameState(int n, int n2) {
        this.checkFrameStates(1, n, n2);
    }

    public synchronized int getListFrameState() {
        return this.listFrameState;
    }

    public synchronized void setListFrameState(int n, int n2) {
        this.checkFrameStates(2, n, n2);
    }

    public synchronized void setResetModel() {
        Logger.getInstance().COMBI_DSI.log(10000000, 1245240);
        ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(17));
        if (choiceModelApp.getValue() == 0) {
            choiceModelApp.setValue(1);
        } else {
            choiceModelApp.setValue(0);
        }
    }

    private void checkFrameStates(int n, int n2, int n3) {
        Logger.getInstance().COMBI_DSI.log(10000000, 1245241, (long)n, (long)n2, (long)n3);
        switch (n) {
            case 2: {
                Logger.getInstance().COMBI_DSI.log(10000000, 1245242, (long)this.listFrameState, (long)this.listFrameReason);
                if (n2 == 1) {
                    if (n3 == 5) {
                        if (this.listFrameState != 1) {
                            Logger.getInstance().COMBI_DSI.log(10000000, 1245243);
                            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(11));
                            choiceModelApp.setValue(BC_SCREEN_STATE_NORMAL);
                            this.bcScreenState = BC_SCREEN_STATE_NORMAL;
                            Logger.getInstance().COMBI_DSI.log(10000000, 1245244);
                            this.setResetModel();
                        } else {
                            Logger.getInstance().COMBI_DSI.log(10000000, 1245245);
                        }
                    }
                } else {
                    ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(18));
                }
                this.listFrameState = n2;
                this.listFrameReason = n3;
                break;
            }
            case 3: {
                Logger.getInstance().COMBI_DSI.log(10000000, 1245242, (long)this.naviFrameState, (long)this.naviFrameReason);
                if (n2 == 2) {
                    if (this.bcScreenState == BC_SCREEN_STATE_NORMAL) {
                        Logger.getInstance().COMBI_DSI.log(10000000, 1245246);
                        ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(11));
                        choiceModelApp.setValue(BC_SCREEN_STATE_NAVI);
                        this.bcScreenState = BC_SCREEN_STATE_NAVI;
                    }
                } else if (this.naviFrameState == 1) {
                    Logger.getInstance().COMBI_DSI.log(10000000, 1245247);
                } else if (n3 == 5 && this.bcScreenState == BC_SCREEN_STATE_NAVI) {
                    Logger.getInstance().COMBI_DSI.log(10000000, 1245248);
                    ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(11));
                    choiceModelApp.setValue(BC_SCREEN_STATE_NORMAL);
                    this.bcScreenState = BC_SCREEN_STATE_NORMAL;
                }
                this.naviFrameState = n2;
                this.naviFrameReason = n3;
                break;
            }
            case 1: {
                Logger.getInstance().COMBI_DSI.log(10000000, 1245242, (long)this.statusFrameState, (long)this.statusFrameReason);
                this.statusFrameState = n2;
                this.statusFrameReason = n3;
                break;
            }
            default: {
                Logger.getInstance().COMBI_DSI.log(10000, "[CombiDisplayStatus#checkFrameStates] wrong frame: %1", (long)n);
            }
        }
    }

    public void setBCScreenModelToNaviIfActive() {
        ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(18));
        if (choiceModelApp.getValue() == 2) {
            Logger.getInstance().COMBI_DSI.log(10000000, 1245249);
            ChoiceModelApp choiceModelApp2 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(11));
            choiceModelApp2.setValue(BC_SCREEN_STATE_NAVI);
            this.bcScreenState = BC_SCREEN_STATE_NAVI;
        }
    }

    protected void setSDSTitle() {
        try {
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(19));
            choiceModelApp.setValue(7);
        }
        catch (NullPointerException nullPointerException) {
            Logger.getInstance().COMBI_DSI.log(10000, 1245250);
        }
    }

    protected void setSDSClosedTitle() {
        try {
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(297));
            choiceModelApp.setValue(8);
        }
        catch (NullPointerException nullPointerException) {
            Logger.getInstance().COMBI_DSI.log(10000, 1245251);
        }
    }

    protected void setNavTTSymbol() {
        try {
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(16));
            choiceModelApp.setValue(13);
        }
        catch (NullPointerException nullPointerException) {
            Logger.getInstance().COMBI_DSI.log(10000, 1245252);
        }
    }

    protected void setMediaGoupSymbol() {
        try {
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)Framework.getHMIService().getModel(13));
            choiceModelApp.setValue(36);
        }
        catch (NullPointerException nullPointerException) {
            Logger.getInstance().COMBI_DSI.log(10000, 1245253);
        }
    }

    public synchronized boolean isProcessMFLEvents() {
        return this.processMFLEvents;
    }

    public synchronized void setProcessMFLEvents(boolean bl) {
        Logger.getInstance().COMBI_DRIVER.log(10000000, "[CombiDisplayStatus#setProcessMFLEvents] set to %1", bl);
        this.processMFLEvents = bl;
    }

    public boolean isResetCurrentStyle() {
        return this.resetCurrentStyle;
    }

    public void setResetCurrentStyle(boolean bl) {
        this.resetCurrentStyle = bl;
    }

    static {
        BC_SCREEN_STATE_NORMAL = 0;
        BC_SCREEN_STATE_NAVI = 1;
    }
}

