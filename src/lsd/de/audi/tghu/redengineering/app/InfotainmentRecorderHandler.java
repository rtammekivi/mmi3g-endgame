/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.util.SimpleIntObjectMap;
import de.audi.tghu.swdl.app.SwdlApp;
import java.util.Arrays;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorder;
import org.dsi.ifc.infotainmentrecorder.DSIInfotainmentRecorderListener;

public class InfotainmentRecorderHandler
implements ButtonListener,
MessageListener {
    private static final LogChannel log = Framework.getLogChannel("Fw.IRC");
    private static InfotainmentRecorderHandler instance;
    private IRCDSIHandler dsiHandler = new IRCDSIHandler(this);
    private IRCListHandler triggerList;
    private IRCListHandler initList;
    private IRCListHandler saveList;
    private static final int INIT_SAVE_ROWS = 100;
    private static final int INIT_SAVE_COLS = 3;
    private static final int INDEX_SWITCH_VALUE = 1;
    private static SimpleIntObjectMap fidMapping;

    private InfotainmentRecorderHandler() {
        this.triggerList = new IRCListHandler(SwdlApp.modelPool.engModeIrcTriggerList, 4, 100, 1);
        this.initList = new IRCListHandler(SwdlApp.modelPool.engModeIrcInitList, 3, 100, 2);
        this.saveList = new IRCListHandler(SwdlApp.modelPool.engModeIrcSaveList, 3, 100, 2);
        SwdlApp.modelPool.engModeIrcInitButton.setButtonListener(this);
        SwdlApp.modelPool.engModeIrcSaveButton.setButtonListener(this);
        SwdlApp.modelPool.engModeChangeTriggerButton.setButtonListener(this);
        SwdlApp.modelPool.engModeInitAbortIrcButton.setButtonListener(this);
        SwdlApp.modelPool.engModeInitLogfilesButton.setButtonListener(this);
        SwdlApp.modelPool.engModeSaveAbortButton.setButtonListener(this);
        SwdlApp.modelPool.engModeSaveLogfilesButton.setButtonListener(this);
        this.initFidMapping();
        Framework.getMessageDistributor().addListener(this);
    }

    public static InfotainmentRecorderHandler getInstance() {
        if (instance == null) {
            instance = new InfotainmentRecorderHandler();
        }
        return instance;
    }

    private void initFidMapping() {
        fidMapping.add(1065, "Drive");
        fidMapping.add(1066, "Env");
        fidMapping.add(1030, "Audio");
        fidMapping.add(1028, "OnOff");
        fidMapping.add(1033, "Misc");
        fidMapping.add(1032, "Panel");
        fidMapping.add(1034, "Memory");
        fidMapping.add(1031, "KeyBoard");
        fidMapping.add(512, "Timer");
        fidMapping.add(1027, "Watchdog");
        fidMapping.add(1026, "Exception");
        fidMapping.add(1040, "TELFIX");
        fidMapping.add(1041, "TEL");
        fidMapping.add(1042, "BTFIX");
        fidMapping.add(1043, "GeneralPhonebook");
        fidMapping.add(1044, "TelException");
        fidMapping.add(1045, "BTDevices");
        fidMapping.add(1536, "Timer_RU");
        fidMapping.add(1538, "Exception_RU");
        fidMapping.add(1539, "WatchDog_RU");
        fidMapping.add(1542, "Audio_RU");
        fidMapping.add(1545, "Misc_RU");
        fidMapping.add(1546, "Memory_RU");
        fidMapping.add(1046, "USB");
        fidMapping.add(1047, "SD");
        fidMapping.add(1051, "MEDIA");
        fidMapping.add(1057, "TRIGGER");
        fidMapping.add(1547, "TUNER_HW_RU");
        fidMapping.add(1540, "OnOff_RU");
        fidMapping.add(1048, "TELHFPLOG");
        fidMapping.add(1058, "TELEXIT");
        fidMapping.add(1059, "TUNERIRQ");
        fidMapping.add(1060, "Diagnosis");
        fidMapping.add(1061, "MOST");
        fidMapping.add(1062, "MAPINFO");
        fidMapping.add(1063, "SDS");
        fidMapping.add(1064, "NAV");
    }

    void fidsUpdated() {
        int[] nArray = this.dsiHandler.getFids();
        log.log(10000000, 1114152, (long)nArray.length);
        ListCell[][] listCellArray = new ListCell[nArray.length][3];
        for (int i = 0; i < nArray.length; ++i) {
            listCellArray[i] = new ListCell[3];
            Object object = fidMapping.get(nArray[i]);
            if (object == null) {
                object = "unknown_fid";
            }
            listCellArray[i][0] = new TextListCell((String)object);
            listCellArray[i][1] = new IntegerListCell(0);
            listCellArray[i][2] = new IntegerListCell(nArray[i]);
        }
        this.initList.setData(listCellArray);
        this.saveList.setData(listCellArray);
    }

    void triggersUpdated() {
        boolean[] blArray = this.dsiHandler.getTriggers();
        ListCell[][] listCellArray = new ListCell[blArray.length][3];
        for (int i = 0; i < blArray.length; ++i) {
            listCellArray[i] = new ListCell[3];
            String string = this.getTriggerNameByPosition(i);
            if (string == null) continue;
            listCellArray[i][0] = new TextListCell(string);
            listCellArray[i][1] = new IntegerListCell(blArray[i] ? 1 : 0);
            listCellArray[1][2] = new IntegerListCell(i);
        }
        this.triggerList.setData(listCellArray);
    }

    public IRCDSIHandler getDsiHandler() {
        return this.dsiHandler;
    }

    private String getTriggerNameByPosition(int n) {
        switch (n) {
            case 0: {
                return "TEMP";
            }
            case 1: {
                return "DVD_DRIVE_TEMPHIGH";
            }
            case 2: {
                return "CD_DRIVE_TEMPHIGH";
            }
            case 3: {
                return "DVD_DRIVE_TEMPLOW";
            }
            case 4: {
                return "CD_DRIVE_TEMPLOW";
            }
            case 5: {
                return "DVD_DRIVE_DAMAGED";
            }
            case 6: {
                return "CD_DRIVE_DAMAGED";
            }
            case 7: {
                return "DRIVE_READERROR";
            }
            case 8: {
                return "HDD_DEFECT";
            }
            case 9: {
                return "HDD_PRESURE";
            }
            case 10: {
                return "OVER_HEAT";
            }
            case 11: {
                return "DRIVE_ERROR";
            }
            case 12: {
                return "PHONE_NOT_FUNCTIONAL";
            }
            case 13: {
                return "PHONE_TEMPERATURE_OFF";
            }
            case 14: {
                return "SECCO_BLOCKED";
            }
            case 15: {
                return "EXCEPTION_TRIGGER";
            }
            case 16: {
                return "RESET_TRIGGER";
            }
        }
        return null;
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        log.log(10000000, 1114153, (long)n);
        switch (n) {
            case 170160: {
                SwdlApp.modelPool.engModeSaveLogfilesButton.fireEvent(0);
                break;
            }
            case 170159: {
                SwdlApp.modelPool.engModeInitLogfilesButton.fireEvent(0);
                break;
            }
            case 170161: {
                SwdlApp.modelPool.engModeChangeTriggerButton.fireEvent(0);
                break;
            }
            case 170168: {
                this.processSaveFids();
                break;
            }
            case 170163: {
                this.processInitFids();
                break;
            }
            default:
        }
    }

    private void processSaveFids() {
        int[] nArray = this.saveList.getActiveValues(2);
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == -1) continue;
            this.dsiHandler.saveFid(nArray[i]);
        }
        this.saveList.resetSwitchValues();
    }

    private void processInitFids() {
        int[] nArray = this.initList.getActiveValues(2);
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i] == -1) continue;
            this.dsiHandler.initFid(nArray[i]);
        }
        this.initList.resetSwitchValues();
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void processMessage(int n) {
        if (n == 41) {
            log.log(1000000, 1114154);
            Framework.getInfotainmentrecorder().logSystemState(63);
            int[] nArray = this.dsiHandler.getFids();
            for (int i = 0; i < nArray.length; ++i) {
                this.dsiHandler.saveFid(nArray[i]);
            }
        }
    }

    static {
        fidMapping = new SimpleIntObjectMap();
    }

    class IRCListHandler
    implements ListListener {
        public static final int TYPE_TRIGGER = 1;
        public static final int TYPE_FID = 2;
        private ListModelApp model;
        private int columns = 0;
        private int handlerType;

        public IRCListHandler(ListModelApp listModelApp, int n, int n2, int n3) {
            this.model = listModelApp;
            this.model.setListListener(this);
            this.model.setMaxRows(n2);
            this.model.setMaxColumns(n);
            this.columns = n;
            this.handlerType = n3;
        }

        public void itemSelected(int n, int n2, int n3) {
            log.log(10000000, 0x11001C, (long)n2);
            boolean bl = ((IntegerListCell)this.model.getCell(n2, 1)).getValue() == 0;
            this.model.setCell(n2, 1, new IntegerListCell(bl ? 1 : 0));
            if (this.handlerType == 1) {
                int n4 = ((IntegerListCell)this.model.getCell(n2, 2)).getValue();
                InfotainmentRecorderHandler.getInstance().getDsiHandler().setTriggerState(n4, bl);
            }
        }

        public void itemFocused(int n, int n2, int n3) {
        }

        public void itemReleased(int n, int n2, int n3) {
        }

        public void setData(ListCell[][] listCellArray) {
            this.model.clear();
            for (int i = 0; i < listCellArray.length; ++i) {
                this.model.addRow(listCellArray[i]);
            }
        }

        public int[] getActiveValues(int n) {
            int n2 = this.model.getLength();
            ListCell[] listCellArray = new ListCell[this.columns];
            int[] nArray = new int[n2];
            Arrays.fill(nArray, 0, n2, -1);
            for (int i = 0; i < n2; ++i) {
                this.model.getRow(i, listCellArray);
                if (!(listCellArray == null || listCellArray[1] == null || ((IntegerListCell)listCellArray[1]).getValue() != 1)) {
                    nArray[i] = ((IntegerListCell)listCellArray[n]).getValue();
                }
            }
            return nArray;
        }

        public int getValue(int n) {
            IntegerListCell integerListCell = (IntegerListCell)this.model.getCell(n, 1);
            return integerListCell.getValue();
        }

        public void resetSwitchValues() {
            for (int length = this.model.getLength(), i = 0; i < length; ++i) {
                this.model.setCell(i, 1, new IntegerListCell(0));
            }
        }
    }

    static class IRCDSIHandler
    implements DSIInfotainmentRecorderListener {
        private int[] fids;
        private boolean[] triggers;
        private DSIInfotainmentRecorder ircDSI;
        private InfotainmentRecorderHandler ircHandler;

        IRCDSIHandler(InfotainmentRecorderHandler infotainmentRecorderHandler) {
            this.ircHandler = infotainmentRecorderHandler;
        }

        public void setDSI(DSIInfotainmentRecorder dSIInfotainmentRecorder) {
            log.log(10000000, 0x11001D, (Object)dSIInfotainmentRecorder);
            this.ircDSI = dSIInfotainmentRecorder;
            if (dSIInfotainmentRecorder != null) {
                try {
                    log.log(10000000, 0x11001E);
                    dSIInfotainmentRecorder.setNotification(new short[]{2, 1}, (DSIListener)this);
                }
                catch (DSIFatalException dSIFatalException) {
                    log.log(10000000, 0x11001F, (Throwable)dSIFatalException);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    log.log(10000000, 0x11001F, (Throwable)dSINonFatalException);
                }
            }
        }

        public void updateAvailableFids(int[] nArray, int n) {
            if (n == 1) {
                log.log(10000000, 0x110020, (long)nArray.length);
                this.fids = nArray;
                this.ircHandler.fidsUpdated();
            } else {
                log.log(10000000, 0x110021, (long)nArray.length);
            }
        }

        public void updateEnabledTriggers(boolean[] blArray, int n) {
            if (n == 1) {
                log.log(10000000, 0x110022, (Object)blArray);
                this.triggers = blArray;
                this.ircHandler.triggersUpdated();
            }
        }

        public void asyncException(int n, String string, int n2) {
            log.log(100000, 1114147, (Object)string, (long)n, (long)n2);
        }

        public void setTriggerState(int n, boolean bl) {
            if (this.ircDSI != null) {
                try {
                    this.ircDSI.enableTrigger(bl, n);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    log.log(10000000, 1114148, (Throwable)dSINonFatalException);
                }
                catch (DSIFatalException dSIFatalException) {
                    log.log(10000000, 1114148, (Throwable)dSIFatalException);
                }
            }
        }

        public void initFid(int n) {
            if (this.ircDSI != null) {
                try {
                    log.log(10000000, 1114149, (long)n);
                    this.ircDSI.logInit(n);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    log.log(10000000, 1114148, (Throwable)dSINonFatalException);
                }
                catch (DSIFatalException dSIFatalException) {
                    log.log(10000000, 1114148, (Throwable)dSIFatalException);
                }
            }
        }

        public void saveFid(int n) {
            if (this.ircDSI != null) {
                try {
                    log.log(10000000, 1114150, (long)n);
                    this.ircDSI.logBackup(n);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    log.log(10000000, 1114151, (Throwable)dSINonFatalException);
                }
                catch (DSIFatalException dSIFatalException) {
                    log.log(10000000, 1114151, (Throwable)dSIFatalException);
                }
            }
        }

        public int[] getFids() {
            return this.fids;
        }

        public boolean[] getTriggers() {
            return this.triggers;
        }
    }
}

