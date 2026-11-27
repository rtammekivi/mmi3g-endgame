/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc.commands;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.commandlist.Command;
import de.audi.tghu.info.app.tmc.AppTMC;
import org.dsi.ifc.tmc.DSITmcListener;
import org.dsi.ifc.tmc.TmcMessageExt;

public abstract class TMCCommand
extends Command
implements DSITmcListener {
    protected AppTMC tmcApp;
    protected DSITmcListener defaultListener;

    public TMCCommand(AppTMC appTMC, LogChannel logChannel) {
        super(logChannel);
        this.tmcApp = appTMC;
        this.defaultListener = (DSITmcListener)this.tmcApp.getCmdListManagerOverview().getDefaultHandler();
    }

    public abstract String toString();

    public abstract void execute();

    public void phonemesForTmcMsg(String string, String string2, String string3, String string4, String string5) {
        this.defaultListener.phonemesForTmcMsg(string, string2, string3, string4, string5);
    }

    public void updateEtcLanguage(int n, int n2) {
        this.defaultListener.updateEtcLanguage(n, n2);
    }

    public void updateEventsOnRoute(long l, int n) {
        this.defaultListener.updateEventsOnRoute(l, n);
    }

    public void updateEventsTotal(long l, int n) {
        this.defaultListener.updateEventsTotal(l, n);
    }

    public void updateIsEngineeringMode(boolean bl, int n) {
        this.defaultListener.updateIsEngineeringMode(bl, n);
    }

    public void updateIsTmcProAvailable(boolean bl, int n) {
        this.defaultListener.updateIsTmcProAvailable(bl, n);
    }

    public void updateLocationTableAvailable(boolean bl, int n) {
        this.defaultListener.updateLocationTableAvailable(bl, n);
    }

    public void windowChange(long l) {
        this.defaultListener.windowChange(l);
    }

    public void updateCurrentLanguage(String string, int n) {
        this.defaultListener.updateCurrentLanguage(string, n);
    }

    public void tmcState(int n, int n2) {
        this.defaultListener.tmcState(n, n2);
    }

    public void tmcWindowOne(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.defaultListener.tmcWindowOne(tmcMessageExtArray, l, n);
    }

    public void tmcWindowThree(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.defaultListener.tmcWindowThree(tmcMessageExtArray, l, n);
    }

    public void tmcWindowTwo(TmcMessageExt[] tmcMessageExtArray, long l, int n) {
        this.defaultListener.tmcWindowTwo(tmcMessageExtArray, l, n);
    }
}

