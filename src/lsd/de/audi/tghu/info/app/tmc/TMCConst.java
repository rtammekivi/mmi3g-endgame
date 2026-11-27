/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import org.dsi.ifc.tmc.TmcMessageExt;

public abstract class TMCConst {
    public static final int NEXT_ROWS = 0;
    public static final int PREVIOUS_ROWS = 1;
    public static final int[] INITIAL_WINDOW = new int[]{-1};
    public static int WINDOW_SIZE = 15;
    public static int OFFSET = -7;
    public static int UPPER_BARRIER = 20;
    public static int LOWER_BARRIER = 10;
    private static final String SYSTEM_PROPERTY_TMC_WINDOW_SIZE = "TmcWindowSize";
    private static final String SYSTEM_PROPERTY_USING_TWO_TMC_WINDOWS = "TwoTmcWindows";
    private static final String SYSTEM_PROPERTY_NO_TMC_READ_OUT = "NoTmcReadOut";
    public static final long UPDATE_DISTANCE_TIMESPAN = 10000L;
    public static final int TMC_READ_OUT_MODEL_ID = -1;
    public static final int NAR_TMC_SERVICE_NOT_AVAILABLE = -1;
    public static final String LOGCH_MAIN = "App.TMC.Main";
    public static final String LOGCH_LIST = "App.TMC.List";
    public static final String LOGCH_HMI = "App.TMC.HMI";
    public static final String LOGCH_DSI = "App.TMC.DSI";
    public static final String LOGCH_ICON_DSI = "App.TMC.DSI.Icon";
    private static final LogChannel LOG;
    public static final int WINDOW_OVERVIEW_LIST = 1;
    public static final int WINDOW_READ_OUT_LIST = 2;
    public static final int WINDOW_READ_OUT_LIST_BROWSE = 3;
    public static final int TMC_MESSAGES_AVAILABLE = 1;
    public static final int TMC_MESSAGES_NOT_AVAILABLE = 0;
    public static final int INFO_SETTINGS_NAV_TMC = 1;
    public static final int INFO_SETTINGS_DEC = 2;
    public static final int INFO_SETTINGS_TP = 3;
    static final int ICON_ONE_DIRECTION = 0;
    static final int ICON_BI_DIRECTION = 1;
    static final int ICON_NONE = -1;
    public static final int TMC_READ_OUT_ON = 0;
    public static final int TMC_READ_OUT_OFF = 1;
    public static final int TMC_READ_OUT_ON_ROUTE = 2;
    static final int AUTOMATIC_REDIRECTION_OFF = 1;
    static final int AUTOMATIC_REDIRECTION_ON = 0;
    static final int ANNOUNCEMENT_DURING_TEL_ON = 0;
    static final int ANNOUNCEMENT_DURING_TEL_OFF = 1;
    static final int DISABLE_NEXT_BUTTON = 0;
    static final int ENABLE_NEXT_BUTTON = 1;
    static final int ENABLE_SK_IN_MAP = 0;
    static final int DISABLE_SK_IN_MAP = 1;
    static final int COLOURED_ICON = 0;
    static final int GREY_ICON = 1;
    public static final long POINT_LOCATION_FLAG = Long.MIN_VALUE;

    public static boolean usingOnlyTwoWindows() {
        if (System.getProperty(SYSTEM_PROPERTY_USING_TWO_TMC_WINDOWS) != null) {
            return true;
        }
        return false;
    }

    public static boolean readOutTmcMessagesDeactivated() {
        if (System.getProperty(SYSTEM_PROPERTY_NO_TMC_READ_OUT) != null) {
            return true;
        }
        return false;
    }

    static boolean isNarVariant() {
        int n = SysConst.getSysConst(29);
        if (n == 1) {
            return true;
        }
        return false;
    }

    public static void changeReturnToOverviewListModel() {
        InfoModelBank infoModelBank;
        int n = (infoModelBank = ModelAccess.getModels()).tmcReturnToOverviewListChoice.getValue();
        if (n == 0) {
            LOG.log(10000000, "[TMCConst#changeReturnToOverviewListModel] Set value to 1.");
            infoModelBank.tmcReturnToOverviewListChoice.setValue(1);
        } else {
            LOG.log(10000000, "[TMCConst#changeReturnToOverviewListModel] Set value to 0.");
            infoModelBank.tmcReturnToOverviewListChoice.setValue(0);
        }
    }

    static void checkActivateSkInMap(TmcMessageExt tmcMessageExt) {
        LOG.log(10000000, 328127);
        InfoModelBank infoModelBank = ModelAccess.getModels();
        if (!tmcMessageExt.isHasGeoPos()) {
            LOG.log(10000000, 328128, (Object)tmcMessageExt);
            infoModelBank.tmcShowInMapPossibleChoice.setValue(1);
            return;
        }
        if (!TMCConst.containsValidEventIconIds(tmcMessageExt)) {
            LOG.log(10000000, 328129, (Object)tmcMessageExt);
            infoModelBank.tmcShowInMapPossibleChoice.setValue(1);
            return;
        }
        LOG.log(10000000, 328130, (Object)tmcMessageExt);
        infoModelBank.tmcShowInMapPossibleChoice.setValue(0);
    }

    static void checkShowNextReturnButtonInDetailView(TmcMessageExt tmcMessageExt, long l) {
        LOG.log(10000000, "[TMCConst#checkShowNextReturnButtonInDetailView] Called.");
        if (tmcMessageExt == null) {
            LOG.log(10000000, "[TMCConst#checkShowNextReturnButtonInDetailView] TMC message is null, do nothing.");
            return;
        }
        InfoModelBank infoModelBank = ModelAccess.getModels();
        if (tmcMessageExt.getMessageCount() == l) {
            infoModelBank.tmcInfoDetailLastEntryChoice.setValue(1);
            LOG.log(10000000, "[TMCConst#checkShowNextReturnButtonInDetailView] Show back button.");
        } else {
            infoModelBank.tmcInfoDetailLastEntryChoice.setValue(0);
            LOG.log(10000000, "[TMCConst#checkShowNextReturnButtonInDetailView] Show next button");
        }
    }

    static boolean containsValidEventIconIds(TmcMessageExt tmcMessageExt) {
        LOG.log(10000000, 328131);
        if (tmcMessageExt.getIconListId() == null || tmcMessageExt.getIconListId().length == 0) {
            LOG.log(10000000, 328132);
            return false;
        }
        int[] nArray = tmcMessageExt.getIconListId();
        boolean bl = true;
        for (int i = 0; i < nArray.length; ++i) {
            if (!(nArray[i] == -1)) {
                bl = false;
                break;
            }
        }
        if (bl) {
            LOG.log(10000000, 328133);
            return false;
        }
        LOG.log(10000000, 328134);
        return true;
    }

    static {
        String string = System.getProperty(SYSTEM_PROPERTY_TMC_WINDOW_SIZE);
        if (string != null) {
            try {
                int n;
                WINDOW_SIZE = n = Integer.parseInt(string);
                OFFSET = (WINDOW_SIZE - 2 * WINDOW_SIZE) / 2;
                LOWER_BARRIER = (int)((float)WINDOW_SIZE / 3.0f * 2.0f);
                UPPER_BARRIER = (int)((float)WINDOW_SIZE / 3.0f * 2.0f * 2.0f);
            }
            catch (NumberFormatException numberFormatException) {
                numberFormatException.printStackTrace();
            }
        }
        System.out.println("TMC_WINDOW_SIZE: " + WINDOW_SIZE);
        System.out.println("TMC_OFFSET: " + OFFSET);
        System.out.println("TMC_LOWER_BARRIER: " + LOWER_BARRIER);
        System.out.println("TMC_UPPER_BARRIER: " + UPPER_BARRIER);
        if (TMCConst.usingOnlyTwoWindows()) {
            System.out.println("TMC_READ_OUT: activated");
            System.out.println("TMC_WINDOWS: 2");
        } else if (TMCConst.readOutTmcMessagesDeactivated()) {
            System.out.println("TMC_READ_OUT: deactivated");
            System.out.println("TMC_WINDOWS: 1");
        } else {
            System.out.println("TMC_READ_OUT: activated");
            System.out.println("TMC_WINDOWS: 3");
        }
        LOG = Framework.getLogChannel(LOGCH_MAIN);
    }
}

