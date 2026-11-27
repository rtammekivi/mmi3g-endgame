/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.util.ModelStatistics;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.fwhmi.FwHMI;
import java.io.ByteArrayOutputStream;
import java.io.PrintStream;

public class HMIDiagGateway
implements SwDiagnosisGateway {
    private static final String[] cmds = new String[]{"HMI_MAP", "HMI_MAP_INTER", "HMI_MAP_JUNC", "HMI_MAP_RG", "EventStatistic Start", "EventStatistic Stop", "EventStatistic Reset"};
    private static final String[] keys = new String[]{"currentScreenID", "currentPopupId", "currentLocale", "currentSkin", "eventQueueSize", "dump EventStatistic"};

    HMIDiagGateway() {
    }

    public String[] getCommands() {
        return cmds;
    }

    public int getId() {
        return 102;
    }

    public String[] getKeys() {
        return keys;
    }

    public String getName() {
        return "FwHMI";
    }

    public Object getValue(String string) {
        if (string.equals("currentScreenID")) {
            return new Integer(FwHMI.thisHMIServiceImpl.getCurrentScreen());
        }
        if (string.equals("currentPopupId")) {
            return new Integer(FwHMI.thisHMIServiceImpl.getCurrentPopup());
        }
        if (string.equals("currentLocale")) {
            return new Integer(FwHMI.thisHMIServiceImpl.currentLanguage);
        }
        if (string.equals("currentSkin")) {
            return FwHMI.thisHMIServiceImpl.currentSkin;
        }
        if (string.equals("eventQueueSize")) {
            return new Integer(EventQueue.getInstance().queue.size());
        }
        if (string.equals("dump EventStatistic")) {
            if (AbstractModel.statistics != null) {
                ByteArrayOutputStream byteArrayOutputStream = new ByteArrayOutputStream();
                PrintStream printStream = new PrintStream(byteArrayOutputStream);
                AbstractModel.statistics.dump(printStream);
                printStream.flush();
                return byteArrayOutputStream.toString();
            }
            return "EventStatistic not active!";
        }
        return null;
    }

    public int processCommand(String string, Object object) {
        if (string.equals("HMI_MAP")) {
            FwHMI.getHMIServiceImpl().switchToDisplayContext(1, 0, 100, 0);
        } else if (string.equals("HMI_MAP_INTER")) {
            FwHMI.getHMIServiceImpl().switchToDisplayContext(7, 0, 100, 0);
        } else if (string.equals("HMI_MAP_JUNC")) {
            FwHMI.getHMIServiceImpl().switchToDisplayContext(9, 0, 100, 0);
        } else if (string.equals("HMI_MAP_RG")) {
            FwHMI.getHMIServiceImpl().switchToDisplayContext(10, 0, 100, 0);
        } else if (string.equals("EventStatistic Start")) {
            AbstractModel.statistics = new ModelStatistics();
        } else if (string.equals("EventStatistic Stop")) {
            AbstractModel.statistics = null;
        } else if (string.equals("EventStatistic Reset") && AbstractModel.statistics != null) {
            AbstractModel.statistics.reset();
        }
        return 0;
    }
}

