/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.commandlist.CommandListManager;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public class TMCListener
implements DSITmcListener {
    private CommandListManager cmdListManagerOverview;
    private CommandListManager cmdListManagerInvisibleReadout;
    private CommandListManager cmdListManagerVisibleReadout;
    private LogChannel logCh;

    public TMCListener(CommandListManager commandListManager, CommandListManager commandListManager2, CommandListManager commandListManager3, LogChannelFactory logChannelFactory) {
        this.cmdListManagerOverview = commandListManager;
        this.cmdListManagerInvisibleReadout = commandListManager2;
        this.cmdListManagerVisibleReadout = commandListManager3;
        this.logCh = logChannelFactory.getLogChannel("App.TMC.DSI");
        this.logCh.log(10000000, 328382);
    }

    public void phonemesForTmcMsg(String string, String string2, String string3, String string4, String string5) {
        this.logCh.log(10000000, 328383);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).phonemesForTmcMsg(string, string2, string3, string4, string5);
    }

    public void tmcWindowOne(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328384);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).tmcWindowOne(tmcMessageExtArray, l, n);
    }

    public void tmcWindowTwo(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328385);
        ((DSITmcListener)this.cmdListManagerInvisibleReadout.getCurrentDSIListener()).tmcWindowTwo(tmcMessageExtArray, l, n);
    }

    public void tmcWindowThree(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.logCh.log(10000000, 328386);
        ((DSITmcListener)this.cmdListManagerVisibleReadout.getCurrentDSIListener()).tmcWindowThree(tmcMessageExtArray, l, n);
    }

    public void updateEventsOnRoute(long l, int n) {
        this.logCh.log(10000000, 328387);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateEventsOnRoute(l, n);
    }

    public void updateEventsTotal(long l, int n) {
        this.logCh.log(10000000, 328388);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateEventsTotal(l, n);
    }

    public void updateIsEngineeringMode(boolean bl, int n) {
        this.logCh.log(10000000, 328389);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateIsEngineeringMode(bl, n);
    }

    public void updateIsTmcProAvailable(boolean bl, int n) {
        this.logCh.log(10000000, 328390);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateIsTmcProAvailable(bl, n);
    }

    public void updateLocationTableAvailable(boolean bl, int n) {
        this.logCh.log(10000000, 328391);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateLocationTableAvailable(bl, n);
    }

    public void windowChange(long l) {
        this.logCh.log(10000000, 328392, l);
        switch ((int)l) {
            case 1: {
                this.logCh.log(10000000, 328393);
                ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).windowChange(l);
                break;
            }
            case 2: {
                this.logCh.log(10000000, 328394);
                ((DSITmcListener)this.cmdListManagerInvisibleReadout.getCurrentDSIListener()).windowChange(l);
                break;
            }
            case 3: {
                this.logCh.log(10000000, 328395);
                ((DSITmcListener)this.cmdListManagerVisibleReadout.getCurrentDSIListener()).windowChange(l);
                break;
            }
            default: {
                this.logCh.log(10000000, 328396);
                return;
            }
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.logCh.log(10000000, 328397, (Object)string, (long)n, (long)n2);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).asyncException(n, string, n2);
    }

    public void updateCurrentLanguage(String string, int n) {
        this.logCh.log(10000000, 328398);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateCurrentLanguage(string, n);
    }

    public void updateEtcLanguage(int n, int n2) {
        this.logCh.log(10000000, 328399);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).updateEtcLanguage(n, n2);
    }

    public void tmcState(int n, int n2) {
        this.logCh.log(10000000, 328400, (long)n);
        ((DSITmcListener)this.cmdListManagerOverview.getCurrentDSIListener()).tmcState(n, n2);
    }
}

