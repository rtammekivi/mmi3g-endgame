/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiListener;
import de.audi.tghu.combi.app.CombiStatusFrame;
import de.audi.tghu.combi.app.Logger;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import de.audi.tghu.combi.app.commandqueue.CombiListScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiNaviScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiScreenCommand;
import de.audi.tghu.combi.app.commandqueue.CombiStatusScreenCommand;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.datadisplay.DSIDataDisplay;
import org.dsi.ifc.datadisplay.DSIDataDisplayListener;

public class CombiDriver
implements TimerListener {
    public static final long UPDATE_TIMER_MSECS = 50L;
    public static int UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND = 0;
    public static int UPDATE_FRAME_DRAWTEXT_NORMAL_EXCEPTION = 1;
    public static int UPDATE_FRAME_SHOWFRAME_EXCEPTION = 2;
    public static int UPDATE_FRAME_DRAWTEXT_OK = 3;
    private static CombiDriver combiApplication;
    private Logger logger;
    private LogChannel logChan;
    private DSIDataDisplay dsiCombi;
    private DSIDataDisplayListener dsiCombiListener;
    private CombiCommandQueue commandQueue;
    public boolean debugMode = false;
    private Timer combiTimer;
    public int dsiNoResponseCounter = 0;
    private int combiTimerCounter = 0;

    public CombiDriver() {
        this(Logger.getInstance(), Framework.getHMIService());
    }

    public CombiDriver(Logger logger, HMIService hMIService) {
        this.logChan = logger.COMBI_DRIVER;
        this.logChan.log(10000000, 0x130001);
        this.commandQueue = CombiCommandQueue.getInstance();
        this.logger = logger;
        this.dsiCombiListener = CombiListener.getInstance();
        this.combiTimer = new Timer("CombiUpdateTimer", 50L, false, this);
        CombiDisplayStatus.getInstance().status = 0;
        CombiDisplayStatus.getInstance().setSDSTitle();
        CombiDisplayStatus.getInstance().setSDSClosedTitle();
        CombiDisplayStatus.getInstance().setNavTTSymbol();
        CombiDisplayStatus.getInstance().setMediaGoupSymbol();
    }

    public static synchronized CombiDriver getInstance() {
        if (combiApplication == null) {
            combiApplication = new CombiDriver();
        }
        return combiApplication;
    }

    public void handleDSIException(Exception exception, String string) {
        if (exception instanceof DSIFatalException) {
            this.logChan.log(1000, string, (Throwable)exception);
        } else {
            this.logChan.log(10000, string);
        }
    }

    protected void initialize() {
        if (this.dsiCombi == null) {
            this.logChan.log(1000, 1245186);
        }
    }

    protected void initialize_complete() {
        CombiDisplayStatus.getInstance().status = 1;
        CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
        this.startTimer();
    }

    protected void initialize_error() {
        CombiDisplayStatus.getInstance().status = 2;
    }

    protected void reinitialze() {
        this.logChan.log(10000000, 0x130003);
        CombiDisplayStatus.getInstance().status = 1;
        CombiDisplayStatus.getInstance().setBCScreenModelToNaviIfActive();
        CombiCommandQueue.getInstance().reinitializeNew();
        CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
        this.startTimer();
    }

    protected void errorOccured() {
        this.logChan.log(10000000, 1245188);
        CombiDisplayStatus.getInstance().status = 2;
        this.combiTimer.cancel();
        CombiDisplayStatus.getInstance().setBCScreenModelToNaviIfActive();
        CombiCommandQueue.getInstance().resetActiveCommand();
        CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
    }

    protected void combi_off() {
        this.logChan.log(10000000, 1245189);
        CombiDisplayStatus.getInstance().status = 3;
        this.combiTimer.cancel();
        CombiCommandQueue.getInstance().resetActiveCommand();
        CombiDisplayStatus.getInstance().setBCScreenModelToNaviIfActive();
        CombiDisplayStatus.getInstance().setResetModel();
        CombiDisplayStatus.getInstance().setResetCurrentStyle(true);
    }

    public void startTimer() {
        if (!this.combiTimer.isRunning()) {
            this.combiTimer.start();
        }
    }

    protected Logger getLogger() {
        return this.logger;
    }

    protected void setDSI(DSIDataDisplay dSIDataDisplay) {
        this.dsiCombi = dSIDataDisplay;
        this.initialize();
    }

    protected DSIDataDisplayListener getDSIListener() {
        return this.dsiCombiListener;
    }

    protected void deregisterDSIs() {
        this.logChan.log(10000000, 1245190);
        this.dsiCombi = null;
        CombiDriver.getInstance().combi_off();
    }

    protected DSIDataDisplay getDSI() {
        return this.dsiCombi;
    }

    public void updateStyle(CombiStatusFrame combiStatusFrame) {
        int n = combiStatusFrame.getStyle().value;
        this.logChan.log(10000000, "[CombiDriver#updateStyle] updateStyle called (style %1)", (long)n);
        if (combiStatusFrame.getStyle().dirty || CombiDisplayStatus.getInstance().isResetCurrentStyle()) {
            if (n >= 1 && n <= 6) {
                try {
                    this.logChan.log(10000000, "[CombiDriver#updateStyle] Updating Style: %1", (long)n);
                    CombiDisplayStatus.getInstance().setResetCurrentStyle(false);
                    this.dsiCombi.setStyle(n);
                    combiStatusFrame.getStyle().dirty = false;
                }
                catch (Exception exception) {
                    this.handleDSIException(exception, "[CombiDriver#updateStyle] Exception during style.");
                }
            } else {
                this.logChan.log(10000000, "[CombiDriver#updateStyle] unknown style set: %1, no dsi call made", (long)n);
                combiStatusFrame.getStyle().dirty = false;
            }
        } else {
            this.logChan.log(10000000, 1245191);
        }
    }

    public int updateStatusFrameDraw(boolean bl, CombiScreenCommand combiScreenCommand) {
        return this.updateStatusFrame(bl, combiScreenCommand);
    }

    public int updateStatusFrameShow(boolean bl, CombiScreenCommand combiScreenCommand) {
        try {
            if (bl) {
                this.logChan.log(10000000, 1245192);
                this.dsiCombi.showFrame(1);
                combiScreenCommand.getStatusFrameData().setDSIResponseExpected(true);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateStatusFrameShow]: Exception during updating StatusFrame.");
            return UPDATE_FRAME_SHOWFRAME_EXCEPTION;
        }
        return UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND;
    }

    private int updateStatusFrame(boolean bl, CombiScreenCommand combiScreenCommand) {
        this.logChan.log(10000000, 1245193);
        this.logChan.log(10000000, "[CombiDriver#updateStatusFrame] bargraph visible: %1", combiScreenCommand.getStatusFrameData().isBargraphVisible());
        if (!combiScreenCommand.getStatusFrameData().isBargraphVisible()) {
            try {
                if (combiScreenCommand.getStatusFrameData().getCiElementTitle().dirty) {
                    combiScreenCommand.getStatusFrameData().getCiElementTitle().dirty = false;
                    this.logChan.log(10000000, "[CombiDriver#updateStatusFrame] Writing TitleComplete: %1", (Object)combiScreenCommand.getStatusFrameData().getCiElementTitle().text);
                    if (combiScreenCommand.getStatusFrameData().getCiElementTitle().text.length() > 0) {
                        this.logChan.log(10000000, "[CombiDriver#updateStatusFrame] First Special Unicode sign: %1", (Object)Integer.toHexString(combiScreenCommand.getStatusFrameData().getCiElementTitle().text.charAt(0)));
                    }
                    this.dsiCombi.setStateLine(combiScreenCommand.getStatusFrameData().getCiElementTitle().text, 2);
                }
            }
            catch (Exception exception) {
                this.handleDSIException(exception, "[CombiDriver#updateStatusFrame]: Exception during updating StatusFrame.");
            }
        } else {
            try {
                if (combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().dirty) {
                    combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().dirty = false;
                    this.logChan.log(10000000, "[CombiDriver#updateStatusFrame] Writing TitleCenter: %1", (Object)combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().text);
                    if (combiScreenCommand.getStatusFrameData().getCiElementTitle().text.length() > 0) {
                        this.logChan.log(10000000, "[CombiDriver#updateStatusFrame] First Special Unicode sign: %1", (Object)Integer.toHexString(combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().text.charAt(0)));
                    }
                    this.dsiCombi.setStateLine(combiScreenCommand.getStatusFrameData().getCiElementTitleCenter().text, 1);
                }
            }
            catch (Exception exception) {
                this.handleDSIException(exception, "[CombiDriver#updateStatusFrame]: Exception during updating StatusFrame.");
            }
            try {
                if (combiScreenCommand.getStatusFrameData().getCiElementBargraph().dirty) {
                    combiScreenCommand.getStatusFrameData().getCiElementBargraph().dirty = false;
                    this.logChan.log(10000000, 1245194);
                    this.dsiCombi.setPhoneFieldStrength(combiScreenCommand.getStatusFrameData().getCiElementBargraph().text);
                }
            }
            catch (Exception exception) {
                this.handleDSIException(exception, "[CombiDriver#updateStatusFrame]: Exception during updating StatusFrame.");
            }
        }
        try {
            if (combiScreenCommand.getStatusFrameData().getCiElementSubtitle().dirty) {
                combiScreenCommand.getStatusFrameData().getCiElementSubtitle().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateStatusFrame] Writing Subtitle: %1", (Object)combiScreenCommand.getStatusFrameData().getCiElementSubtitle().text);
                this.dsiCombi.setTitleLine(combiScreenCommand.getStatusFrameData().getCiElementSubtitle().text);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateStatusFrame]: Exception during updating StatusFrame.");
        }
        return UPDATE_FRAME_DRAWTEXT_OK;
    }

    public int hideListFrame(CombiScreenCommand combiScreenCommand) {
        try {
            this.logChan.log(10000000, 1245195);
            this.dsiCombi.hideFrame(2);
            combiScreenCommand.getStatusFrameData().setDSIResponseExpected(true);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#hideListFrame] Exception during hiding ListFrame.");
            return UPDATE_FRAME_SHOWFRAME_EXCEPTION;
        }
        return UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND;
    }

    public int updateListFrameDraw(boolean bl, CombiListScreenCommand combiListScreenCommand) {
        return this.updateListFrame(bl, combiListScreenCommand);
    }

    public int updateListFrameShow(boolean bl, CombiListScreenCommand combiListScreenCommand) {
        if (bl) {
            try {
                this.logChan.log(10000000, 1245196);
                this.dsiCombi.showFrame(2);
                combiListScreenCommand.getListFrameData().setDSIResponseExpected(true);
            }
            catch (Exception exception) {
                this.handleDSIException(exception, "[CombiDriver#updateListFrameShow] Exception during updating NaviFrame.");
                return UPDATE_FRAME_SHOWFRAME_EXCEPTION;
            }
        }
        return UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND;
    }

    public int updateListFrameShow(boolean bl, CombiStatusScreenCommand combiStatusScreenCommand) {
        if (bl) {
            try {
                this.logChan.log(10000000, 1245196);
                this.dsiCombi.showFrame(2);
                combiStatusScreenCommand.getStatusFrameData().setDSIResponseExpected(true);
            }
            catch (Exception exception) {
                this.handleDSIException(exception, "[CombiDriver#updateListFrameShow] Exception during updating NaviFrame.");
                return UPDATE_FRAME_SHOWFRAME_EXCEPTION;
            }
        }
        return UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND;
    }

    private int updateListFrame(boolean bl, CombiListScreenCommand combiListScreenCommand) {
        this.logChan.log(10000000, 1245197);
        try {
            if (combiListScreenCommand.getListFrameData().getCiElementListLine1().dirty) {
                combiListScreenCommand.getListFrameData().getCiElementListLine1().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateListFrame] Writing Line 1: %1", (Object)combiListScreenCommand.getListFrameData().getCiElementListLine1().text);
                this.dsiCombi.setTextInList(combiListScreenCommand.getListFrameData().getCiElementListLine1().text, 1, combiListScreenCommand.getListFrameData().getCiElementListLine1().highlighted);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateListFrame] Exception during updating ListFrame.");
        }
        try {
            if (combiListScreenCommand.getListFrameData().getCiElementListLine2().dirty) {
                combiListScreenCommand.getListFrameData().getCiElementListLine2().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateListFrame] Writing Line 2: %1", (Object)combiListScreenCommand.getListFrameData().getCiElementListLine2().text);
                this.dsiCombi.setTextInList(combiListScreenCommand.getListFrameData().getCiElementListLine2().text, 2, combiListScreenCommand.getListFrameData().getCiElementListLine2().highlighted);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateListFrame] Exception during updating ListFrame.");
        }
        try {
            if (combiListScreenCommand.getListFrameData().getCiElementListLine3().dirty) {
                combiListScreenCommand.getListFrameData().getCiElementListLine3().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateListFrame] Writing Line 3: %1", (Object)combiListScreenCommand.getListFrameData().getCiElementListLine3().text);
                this.dsiCombi.setTextInList(combiListScreenCommand.getListFrameData().getCiElementListLine3().text, 3, combiListScreenCommand.getListFrameData().getCiElementListLine3().highlighted);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateListFrame] Exception during updating ListFrame.");
        }
        try {
            if (combiListScreenCommand.getListFrameData().getCiElementListLine4().dirty) {
                combiListScreenCommand.getListFrameData().getCiElementListLine4().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateListFrame] Writing Line 4: %1", (Object)combiListScreenCommand.getListFrameData().getCiElementListLine4().text);
                this.dsiCombi.setTextInList(combiListScreenCommand.getListFrameData().getCiElementListLine4().text, 4, combiListScreenCommand.getListFrameData().getCiElementListLine4().highlighted);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateListFrame] Exception during updating ListFrame.");
        }
        try {
            if (combiListScreenCommand.getListFrameData().getCiElementListCursorBar().dirty) {
                combiListScreenCommand.getListFrameData().getCiElementListCursorBar().dirty = false;
                this.logChan.log(10000000, 1245198);
                this.dsiCombi.setCursor(combiListScreenCommand.getListFrameData().getCiElementListCursorBar().position + 1, combiListScreenCommand.getListFrameData().getCiElementListCursorBar().showCursor, combiListScreenCommand.getListFrameData().getCiElementListCursorBar().showArrowUp, combiListScreenCommand.getListFrameData().getCiElementListCursorBar().showArrowDown);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateListFrame] Exception during updating ListFrame.");
        }
        return UPDATE_FRAME_DRAWTEXT_OK;
    }

    public int hideNaviFrame(CombiScreenCommand combiScreenCommand) {
        try {
            this.logChan.log(10000000, 1245199);
            this.dsiCombi.hideFrame(3);
            combiScreenCommand.getStatusFrameData().setDSIResponseExpected(true);
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#hideNaviFrame] Exception during hiding NaviFrame.");
            return UPDATE_FRAME_SHOWFRAME_EXCEPTION;
        }
        return UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND;
    }

    public int updateNaviFrameDraw(boolean bl, CombiNaviScreenCommand combiNaviScreenCommand) {
        return this.updateNaviFrame(bl, combiNaviScreenCommand);
    }

    public int updateNaviFrameShow(boolean bl, CombiNaviScreenCommand combiNaviScreenCommand) {
        if (bl) {
            try {
                this.logChan.log(10000000, 0x130010);
                this.dsiCombi.showFrame(3);
                combiNaviScreenCommand.getNaviFrameData().setDSIResponseExpected(true);
            }
            catch (Exception exception) {
                this.handleDSIException(exception, "[CombiDriver#updateNaviFrameShow] Exception during updating NaviFrame.");
                return UPDATE_FRAME_SHOWFRAME_EXCEPTION;
            }
        }
        return UPDATE_FRAME_REQUEST_SUCCESSFULLY_SEND;
    }

    private int updateNaviFrame(boolean bl, CombiNaviScreenCommand combiNaviScreenCommand) {
        this.logChan.log(10000000, 0x130011);
        try {
            if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToDest().dirty) {
                combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToDest().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateNaviFrame] Writing Distance to Destination: %1", (Object)combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToDest().text);
                this.dsiCombi.setDistanceToDestination(combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToDest().text);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateNaviFrame] Exception during updating NaviFrame.");
        }
        try {
            if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToMan().dirty) {
                combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToMan().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateNaviFrame] Writing Distance to Maneuver: %1", (Object)combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToMan().text);
                this.dsiCombi.setDistanceToManeuver(combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToMan().text);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateNaviFrame] Exception during updating NaviFrame.");
        }
        try {
            if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviRGI().dirty) {
                combiNaviScreenCommand.getNaviFrameData().getCiElementNaviRGI().dirty = false;
                if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviRGI().rgiStream != null) {
                    this.logChan.log(10000000, 1245202);
                    this.dsiCombi.setManeuver(combiNaviScreenCommand.getNaviFrameData().getCiElementNaviRGI().rgiStream);
                } else {
                    this.logChan.log(10000000, 0x130013);
                }
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateNaviFrame] Exception during updating NaviFrame.");
        }
        try {
            if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviStreetName().dirty) {
                combiNaviScreenCommand.getNaviFrameData().getCiElementNaviStreetName().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateNaviFrame] Writing Streetname: %1", (Object)combiNaviScreenCommand.getNaviFrameData().getCiElementNaviStreetName().text);
                this.dsiCombi.setStreetName(combiNaviScreenCommand.getNaviFrameData().getCiElementNaviStreetName().text);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateNaviFrame] Exception during updating NaviFrame.");
        }
        try {
            if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviTimeToArrival().dirty) {
                combiNaviScreenCommand.getNaviFrameData().getCiElementNaviTimeToArrival().dirty = false;
                this.logChan.log(10000000, "[CombiDriver#updateNaviFrame] Writing ETA: %1", (Object)combiNaviScreenCommand.getNaviFrameData().getCiElementNaviTimeToArrival().text);
                this.dsiCombi.setEstimatedTimeOfArrive(combiNaviScreenCommand.getNaviFrameData().getCiElementNaviTimeToArrival().text);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateNaviFrame] Exception during updating NaviFrame.");
        }
        try {
            if (combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToManBargraph().dirty) {
                combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToManBargraph().dirty = false;
                this.logChan.log(10000000, 1245204);
                this.dsiCombi.setDistanceBar((byte)combiNaviScreenCommand.getNaviFrameData().getCiElementNaviDistToManBargraph().value);
            }
        }
        catch (Exception exception) {
            this.handleDSIException(exception, "[CombiDriver#updateNaviFrame] Exception during updating NaviFrame.");
        }
        return UPDATE_FRAME_DRAWTEXT_OK;
    }

    public void fireTimer(Timer timer) {
        if (CombiDisplayStatus.getInstance().status == 1) {
            if (this.combiTimerCounter < 4) {
                ++this.combiTimerCounter;
            } else {
                this.combiTimerCounter = 0;
            }
            if (!this.commandQueue.isCurrentCommandActive()) {
                if (!this.commandQueue.isEmpty()) {
                    if (this.combiTimerCounter == 0) {
                        this.dsiNoResponseCounter = 0;
                        this.logChan.log(10000000, 1245205);
                        this.commandQueue.executeNextCommand();
                    } else if (this.commandQueue.isNextCommandHiddenNaviCommand()) {
                        this.dsiNoResponseCounter = 0;
                        this.logChan.log(10000000, "[CombiDriver#fireTimer] execute hidden navi command; counter: %1", (long)this.combiTimerCounter);
                        this.commandQueue.executeNextCommand();
                    }
                }
            } else {
                ++this.dsiNoResponseCounter;
                if (this.dsiNoResponseCounter > 100) {
                    this.dsiNoResponseCounter = 0;
                    this.logChan.log(10000, 1245206);
                    this.commandQueue.abortActiveCommand();
                }
            }
        } else {
            this.logChan.log(10000000, "[CombiDriver#fireTimer] trying to update data, but display is not initialized! status: %1", (long)CombiDisplayStatus.getInstance().status);
        }
    }

    public void cancelTimer(Timer timer) {
        this.logChan.log(10000000, 1245207);
    }
}

