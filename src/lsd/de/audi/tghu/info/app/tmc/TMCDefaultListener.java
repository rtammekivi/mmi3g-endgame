/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SystemModelBank;
import de.audi.tghu.info.app.InfoModelBank;
import de.audi.tghu.info.app.ModelAccess;
import de.audi.tghu.info.app.tmc.AppTMC;
import de.audi.tghu.info.app.tmc.Phoneme;
import de.audi.tghu.info.app.tmc.TMCConst;
import de.audi.tghu.info.app.tmc.TMCTitleLineManager;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCDefaultListener
implements DSITmcListener {
    private AppTMC tmcApp;
    private LogChannel logCh;
    private TMCTitleLineManager titleLineManager;

    TMCDefaultListener(AppTMC appTMC, LogChannelFactory logChannelFactory) {
        this.tmcApp = appTMC;
        this.titleLineManager = new TMCTitleLineManager(logChannelFactory.getLogChannel("App.TMC.Main"));
        this.logCh = logChannelFactory.getLogChannel("App.TMC.DSI");
    }

    public void stop() {
        this.tmcApp = null;
        this.titleLineManager = null;
    }

    TMCTitleLineManager getTitleLineManager() {
        return this.titleLineManager;
    }

    public void tmcWindowOne(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328020, l);
        this.tmcApp.updateTmcWindow(tmcMessageExtArray, l, n, 1L);
    }

    public void tmcWindowTwo(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328021, l);
        this.tmcApp.updateTmcWindow(tmcMessageExtArray, l, n, 2L);
    }

    public void tmcWindowThree(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328022, l);
        this.tmcApp.updateTmcWindow(tmcMessageExtArray, l, n, 3L);
    }

    public void windowChange(long l) {
        this.logCh.log(10000000, 328023, l);
        this.tmcApp.tmcWindowChanged(l);
    }

    public void updateIsTmcProAvailable(boolean bl, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 328024, bl);
        } else {
            this.logCh.log(10000000, 328025);
        }
    }

    public void updateEventsOnRoute(long l, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 328026, l);
        } else {
            this.logCh.log(10000000, 328027);
        }
    }

    public void updateEventsTotal(long l, int n) {
        this.logCh.log(10000000, 328028);
        if (n == 1) {
            this.tmcApp.setTotalEvents(l);
            this.tmcApp.setTitleOfDetailView(this.tmcApp.getOverviewList().getMessageOfDetailView());
            this.tmcApp.getOverviewList().checkThreshold();
            this.logCh.log(10000000, 328029, l);
        } else {
            this.logCh.log(10000000, 328030);
        }
    }

    public void updateLocationTableAvailable(boolean bl, int n) {
        if (n == 1) {
            this.logCh.log(10000000, 328031, bl);
        } else {
            this.logCh.log(10000000, 328032);
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.logCh.log(10000, 328033, (Object)string, (long)n);
    }

    public void updateEtcLanguage(int n, int n2) {
        if (n2 == 1) {
            this.logCh.log(10000000, 328034, (long)n);
        } else {
            this.logCh.log(10000000, 328035);
        }
    }

    public void updateIsEngineeringMode(boolean bl, int n) {
        this.logCh.log(10000000, 328036);
        if (n == 1) {
            this.logCh.log(10000000, 328037, bl);
            this.tmcApp.updateIsEngineeringMode(bl);
        } else {
            this.logCh.log(10000000, 328038);
        }
    }

    public void phonemesForTmcMsg(String string, String string2, String string3, String string4, String string5) {
        Phoneme phoneme = new Phoneme(string, string2, string3, string4, string5);
        this.logCh.log(10000000, 328039, (Object)phoneme);
        this.tmcApp.getSpeechHelper().phonemesReceived(phoneme);
    }

    public void updateCurrentLanguage(String string, int n) {
        this.logCh.log(10000000, 328040);
        if (n == 1) {
            this.logCh.log(10000000, 328041, (Object)string);
        } else {
            this.logCh.log(10000000, 328042);
        }
    }

    public void tmcState(int n, int n2) {
        if (n2 == 1) {
            this.logCh.log(10000000, 328043, (long)n);
            this.titleLineManager.tmcAvailabilityChanged(n);
            SystemModelBank systemModelBank = SysApp.getInstance().getModelBank();
            if (TMCConst.isNarVariant() && n == 6) {
                InfoModelBank infoModelBank = ModelAccess.getModels();
                this.logCh.log(10000000, "[TMCDefaultListener#tmcState] NAR variant is active and TMC not available.");
                ((ChoiceModelApp)((Object)infoModelBank.getModel(50015))).setValue(-1);
            } else if (n == 5) {
                if (systemModelBank.sdarsAvailableChoice.getValue() == 1) {
                    this.logCh.log(10000000, "[TMCDefaultListener#tmcState] NAR is locked, show NO_SDARS screen.");
                    systemModelBank.infoTmcSiriusAvailableChoice.setValue(1);
                } else {
                    systemModelBank.infoTmcSiriusAvailableChoice.setValue(0);
                }
            } else {
                this.logCh.log(10000000, "[TMCDefaultListener#tmcState] NAR is unlocked.");
                systemModelBank.infoTmcSiriusAvailableChoice.setValue(0);
            }
        } else {
            this.logCh.log(10000000, 328044);
        }
    }
}

