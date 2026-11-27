/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.tghu.swdl.app.LoggingManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlBaseDSIHandler;
import de.audi.tghu.swdl.app.Utilities;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdllogging.DSISwdlLogging;
import org.dsi.ifc.swdllogging.DSISwdlLoggingListener;

public class SwdlLoggingDSIHandler
extends SwdlBaseDSIHandler
implements DSISwdlLoggingListener {
    protected LoggingManager loggingManager = null;
    protected DSISwdlLogging dsi = null;
    private static final UnusualEvent[] UNUSUAL_EVENTS = new UnusualEvent[]{new UnusualEvent(65535, SwdlBaseDSIHandler.getI18nText(177100), SwdlBaseDSIHandler.getI18nText(177051)), new UnusualEvent(1, SwdlBaseDSIHandler.getI18nText(177052), SwdlBaseDSIHandler.getI18nText(177003)), new UnusualEvent(256, SwdlBaseDSIHandler.getI18nText(177053), SwdlBaseDSIHandler.getI18nText(177004)), new UnusualEvent(257, SwdlBaseDSIHandler.getI18nText(177054), SwdlBaseDSIHandler.getI18nText(177005)), new UnusualEvent(258, SwdlBaseDSIHandler.getI18nText(177055), SwdlBaseDSIHandler.getI18nText(177006)), new UnusualEvent(259, SwdlBaseDSIHandler.getI18nText(177056), SwdlBaseDSIHandler.getI18nText(177007)), new UnusualEvent(272, SwdlBaseDSIHandler.getI18nText(177057), SwdlBaseDSIHandler.getI18nText(177008)), new UnusualEvent(273, SwdlBaseDSIHandler.getI18nText(177058), SwdlBaseDSIHandler.getI18nText(177009)), new UnusualEvent(288, SwdlBaseDSIHandler.getI18nText(177059), SwdlBaseDSIHandler.getI18nText(177010)), new UnusualEvent(289, SwdlBaseDSIHandler.getI18nText(177060), SwdlBaseDSIHandler.getI18nText(177011)), new UnusualEvent(290, SwdlBaseDSIHandler.getI18nText(177061), SwdlBaseDSIHandler.getI18nText(177012)), new UnusualEvent(291, SwdlBaseDSIHandler.getI18nText(177062), SwdlBaseDSIHandler.getI18nText(177013)), new UnusualEvent(294, SwdlBaseDSIHandler.getI18nText(177063), SwdlBaseDSIHandler.getI18nText(177014)), new UnusualEvent(304, SwdlBaseDSIHandler.getI18nText(177064), SwdlBaseDSIHandler.getI18nText(177015)), new UnusualEvent(305, SwdlBaseDSIHandler.getI18nText(177065), SwdlBaseDSIHandler.getI18nText(177016)), new UnusualEvent(306, SwdlBaseDSIHandler.getI18nText(177066), SwdlBaseDSIHandler.getI18nText(177017)), new UnusualEvent(307, SwdlBaseDSIHandler.getI18nText(177067), SwdlBaseDSIHandler.getI18nText(177018)), new UnusualEvent(308, SwdlBaseDSIHandler.getI18nText(177068), SwdlBaseDSIHandler.getI18nText(177019)), new UnusualEvent(309, SwdlBaseDSIHandler.getI18nText(177069), SwdlBaseDSIHandler.getI18nText(177020)), new UnusualEvent(310, SwdlBaseDSIHandler.getI18nText(177070), SwdlBaseDSIHandler.getI18nText(177021)), new UnusualEvent(311, SwdlBaseDSIHandler.getI18nText(177071), SwdlBaseDSIHandler.getI18nText(177022)), new UnusualEvent(312, SwdlBaseDSIHandler.getI18nText(177072), SwdlBaseDSIHandler.getI18nText(177023)), new UnusualEvent(313, SwdlBaseDSIHandler.getI18nText(177073), SwdlBaseDSIHandler.getI18nText(177024)), new UnusualEvent(314, SwdlBaseDSIHandler.getI18nText(177074), SwdlBaseDSIHandler.getI18nText(177025)), new UnusualEvent(315, SwdlBaseDSIHandler.getI18nText(177075), SwdlBaseDSIHandler.getI18nText(177026)), new UnusualEvent(316, SwdlBaseDSIHandler.getI18nText(177076), SwdlBaseDSIHandler.getI18nText(177027)), new UnusualEvent(317, SwdlBaseDSIHandler.getI18nText(177077), SwdlBaseDSIHandler.getI18nText(177028)), new UnusualEvent(318, SwdlBaseDSIHandler.getI18nText(177078), SwdlBaseDSIHandler.getI18nText(177029)), new UnusualEvent(319, SwdlBaseDSIHandler.getI18nText(177079), SwdlBaseDSIHandler.getI18nText(177030)), new UnusualEvent(320, SwdlBaseDSIHandler.getI18nText(177080), SwdlBaseDSIHandler.getI18nText(177031)), new UnusualEvent(321, SwdlBaseDSIHandler.getI18nText(177081), SwdlBaseDSIHandler.getI18nText(177032)), new UnusualEvent(322, SwdlBaseDSIHandler.getI18nText(177082), SwdlBaseDSIHandler.getI18nText(177033)), new UnusualEvent(323, SwdlBaseDSIHandler.getI18nText(177083), SwdlBaseDSIHandler.getI18nText(177034)), new UnusualEvent(324, SwdlBaseDSIHandler.getI18nText(177084), SwdlBaseDSIHandler.getI18nText(177035)), new UnusualEvent(325, SwdlBaseDSIHandler.getI18nText(177085), SwdlBaseDSIHandler.getI18nText(177036)), new UnusualEvent(326, SwdlBaseDSIHandler.getI18nText(177086), SwdlBaseDSIHandler.getI18nText(177037)), new UnusualEvent(327, SwdlBaseDSIHandler.getI18nText(177087), SwdlBaseDSIHandler.getI18nText(177038)), new UnusualEvent(328, SwdlBaseDSIHandler.getI18nText(177088), SwdlBaseDSIHandler.getI18nText(177039)), new UnusualEvent(329, SwdlBaseDSIHandler.getI18nText(177089), SwdlBaseDSIHandler.getI18nText(177040)), new UnusualEvent(330, SwdlBaseDSIHandler.getI18nText(177090), SwdlBaseDSIHandler.getI18nText(177041)), new UnusualEvent(331, SwdlBaseDSIHandler.getI18nText(177091), SwdlBaseDSIHandler.getI18nText(177042)), new UnusualEvent(332, SwdlBaseDSIHandler.getI18nText(177092), SwdlBaseDSIHandler.getI18nText(177043)), new UnusualEvent(333, SwdlBaseDSIHandler.getI18nText(177093), SwdlBaseDSIHandler.getI18nText(177044)), new UnusualEvent(334, SwdlBaseDSIHandler.getI18nText(177094), SwdlBaseDSIHandler.getI18nText(177045)), new UnusualEvent(335, SwdlBaseDSIHandler.getI18nText(177095), SwdlBaseDSIHandler.getI18nText(177046)), new UnusualEvent(336, SwdlBaseDSIHandler.getI18nText(177096), SwdlBaseDSIHandler.getI18nText(177047)), new UnusualEvent(337, SwdlBaseDSIHandler.getI18nText(177097), SwdlBaseDSIHandler.getI18nText(177048)), new UnusualEvent(338, SwdlBaseDSIHandler.getI18nText(177098), SwdlBaseDSIHandler.getI18nText(177049)), new UnusualEvent(339, SwdlBaseDSIHandler.getI18nText(177099), SwdlBaseDSIHandler.getI18nText(177050))};

    private static UnusualEvent getUnusualEventData(int n) {
        for (int i = 0; i < UNUSUAL_EVENTS.length; ++i) {
            if (n < 256) {
                return UNUSUAL_EVENTS[1];
            }
            if (SwdlLoggingDSIHandler.UNUSUAL_EVENTS[i].id == n) {
                return UNUSUAL_EVENTS[i];
            }
        }
        return UNUSUAL_EVENTS[0];
    }

    SwdlLoggingDSIHandler() {
        super("LoggingDSIHandler");
    }

    DSIBase getDSI() {
        return this.dsi;
    }

    void deinit() {
        this.dsi = null;
    }

    void init(LoggingManager loggingManager) {
        this.loggingManager = loggingManager;
    }

    void reinit(DSISwdlLogging dSISwdlLogging, LoggingManager loggingManager) {
        this.init(loggingManager);
        this.dsi = dSISwdlLogging;
    }

    void doGetHistory() {
        if (this.checkDSI("doGetHistory")) {
            try {
                this.dsi.getHistory();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getHistory", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getHistory", dSIFatalException);
            }
        }
    }

    public void getHistory(String[] stringArray, int[] nArray) {
        try {
            SwdlApp.logDSI.log(1000000, 1114294, (Object)stringArray, (Object)nArray);
            this.loggingManager.updateHistory(stringArray, nArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getHistory", exception);
        }
    }

    void doSetUpdate(String string) {
        if (this.checkDSI("doSetUpdate", string)) {
            try {
                this.dsi.setUpdate(string);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("setUpdate", string, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("setUpdate", string, dSIFatalException);
            }
        }
    }

    public void setUpdate(int n) {
        try {
            SwdlApp.logDSI.log(1000000, 1114295, (long)n);
            this.loggingManager.setUpdate(n);
        }
        catch (Exception exception) {
            this.dsiCallbackError("setUpdate", exception);
        }
    }

    void doGetGeneralInformation() {
        if (this.checkDSI("doGetGeneralInformation")) {
            try {
                this.dsi.getGeneralInformation();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getGeneralInformation", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getGeneralInformation", dSIFatalException);
            }
        }
    }

    public void getGeneralInformation(boolean bl, String string, String string2, boolean bl2, String string3, int n, int[] nArray, boolean bl3, int n2) {
        try {
            SwdlApp.logDSI.log(1000000, 1114296, (Object)string3, (Object)string);
            SwdlApp.logDSI.log(1000000, 1114297, (Object)nArray);
            this.loggingManager.updateGeneralInformation(bl, string, string2, bl2, string3, n, nArray, bl3, n2);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getGeneralInformation", exception);
        }
    }

    public void getGeneralInformation(boolean bl, String string, String string2, boolean bl2, String string3, int n, int[] nArray, boolean bl3, int n2, int[] nArray2) {
        this.getGeneralInformation(bl, string, string2, bl2, string3, n, nArray, bl3, n2);
    }

    void doGetUnusualEvents() {
        if (this.checkDSI("doGetUnusualEvents")) {
            try {
                this.dsi.getUnusualEvents();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getUnusualEvents", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getUnusualEvents", dSIFatalException);
            }
        }
    }

    public void getUnusualEvents(int[] nArray, String[] stringArray) {
        try {
            SwdlApp.logDSI.log(1000000, 1114298, (Object)nArray, (Object)stringArray);
            String[] stringArray2 = new String[nArray.length];
            for (int i = 0; i < nArray.length; ++i) {
                stringArray2[i] = SwdlLoggingDSIHandler.getUnusualEventData((int)nArray[i]).description;
            }
            this.loggingManager.updateUnusualEvents(stringArray2, stringArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getUnusualEvents", exception);
        }
    }

    void doGetUnusualEvent(int n) {
        if (this.checkDSI("doGetUnusualEvents", n)) {
            try {
                this.dsi.getUnusualEvent(n);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getUnusualEvent", n, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getUnusualEvent", n, dSIFatalException);
            }
        }
    }

    public void getUnusualEvent(int n, String string, String string2, String string3, byte by, int n2) {
        try {
            SwdlApp.logDSI.log(1000000, 0x1100BB, (Object)string2, (Object)string3, (long)n);
            String string4 = SwdlLoggingDSIHandler.getUnusualEventData((int)n).template;
            String string5 = Utilities.formatMessage(string4, new String[]{string2, string3, Byte.toString(by), string, Integer.toString(n2)});
            this.loggingManager.updateUnusualEvent(string5, n, string, string2, string3, by, n2);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getUnusualEvent", exception);
        }
    }

    private static class UnusualEvent {
        int id;
        String description;
        String template;

        UnusualEvent(int n, String string, String string2) {
            this.id = n;
            this.description = string;
            this.template = string2;
        }
    }
}

