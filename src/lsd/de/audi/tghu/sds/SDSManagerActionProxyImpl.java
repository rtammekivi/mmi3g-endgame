/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sds;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.atip.sysapp.SysApp;
import java.util.ArrayList;

public final class SDSManagerActionProxyImpl
implements SDSManagerActionProxy {
    private static final int MAX_NUM_LEVELS = 5;
    private static SDSManagerActionProxyImpl instance = null;
    private LogChannel lc;
    private ArrayList states;

    static SDSManagerActionProxyImpl getInstance(LogChannel logChannel) {
        if (instance == null) {
            instance = new SDSManagerActionProxyImpl((LogChannel)logChannel);
        }
        return instance;
    }

    static SDSManagerActionProxyImpl getInstance() {
        return instance;
    }

    private SDSManagerActionProxyImpl(LogChannel logChannel) {
        this.lc = logChannel;
        this.lc.log((int)10000000, (int)2032738);
        this.resetVideoContext();
        this.lc.log((int)10000000, (int)2032739);
    }

    public void stop() {
        instance = null;
    }

    public void resetVideoContext() {
        this.states = new ArrayList((int)5);
        this.enterState((int)-1);
    }

    private void enterState(int n) {
        this.lc.log((int)10000000, (int)2032740, (long)((long)n));
        this.states.add((Object)new Integer((int)n));
        this.lc.log((int)10000000, (int)2032742, (Object)this.states);
        this.setColorScheme((int)n);
    }

    private void exitState(int n) {
        this.lc.log((int)10000000, (int)2032743, (long)((long)n));
        int n3 = this.states.size();
        if (n3 < 2) {
            this.lc.log((int)100000, (int)2032744);
            return;
        }
        int n4 = ((Integer)this.states.get((int)(n3 - 1))).intValue();
        if (n != n4) {
            this.lc.log((int)100000, (int)2032745, (long)((long)n), (long)((long)n4));
        }
        int n2;
        if ((n2 = this.states.lastIndexOf((Object)new Integer((int)n))) == -1) {
            this.lc.log((int)100000, (int)2032746, (long)((long)n));
            return;
        }
        this.states.remove((int)n2);
        this.lc.log((int)10000000, (int)2032747, (Object)this.states);
    }

    public void enterVideoContext(int n) {
        this.enterState((int)n);
    }

    public void exitVideoContext(int n) {
        this.exitState((int)n);
    }

    public void enterActiveContextAddb() {
        this.enterState((int)0);
    }

    public void exitActiveContextAddb() {
        this.exitState((int)0);
    }

    public void enterActiveContextMedia() {
        this.enterState((int)2);
    }

    public void exitActiveContextMedia() {
        this.exitState((int)2);
    }

    public void enterActiveContextNavi() {
        this.enterState((int)15);
    }

    public void exitActiveContextNavi() {
        this.exitState((int)15);
    }

    public void enterActiveContextPhone() {
        this.enterState((int)20);
    }

    public void exitActiveContextPhone() {
        this.exitState((int)20);
    }

    public void enterActiveContextTuner() {
        this.enterState((int)26);
    }

    public void exitActiveContextTuner() {
        this.exitState((int)26);
    }

    public void enterActiveContextTunerAM() {
        this.enterState((int)27);
    }

    public void exitActiveContextTunerAM() {
        this.exitState((int)27);
    }

    public void enterActiveContextTunerDAB() {
        this.enterState((int)28);
    }

    public void exitActiveContextTunerDAB() {
        this.exitState((int)28);
    }

    public void enterActiveContextTunerFM() {
        this.enterState((int)29);
    }

    public void exitActiveContextTunerFM() {
        this.exitState((int)29);
    }

    public void enterActiveContextTunerSAT() {
        this.enterState((int)31);
    }

    public void exitActiveContextTunerSAT() {
        this.exitState((int)31);
    }

    public void enterActiveContextTunerStationlist() {
        this.enterState((int)32);
    }

    public void exitActiveContextTunerStationlist() {
        this.exitState((int)32);
    }

    public void enterActiveContextTunerStationlistAM() {
        this.enterState((int)32);
    }

    public void exitActiveContextTunerStationlistAM() {
        this.exitState((int)32);
    }

    public void enterActiveContextTunerStationlistDAB() {
        this.enterState((int)32);
    }

    public void exitActiveContextTunerStationlistDAB() {
        this.exitState((int)32);
    }

    public void enterActiveContextTunerStationlistFM() {
        this.enterState((int)32);
    }

    public void exitActiveContextTunerStationlistFM() {
        this.exitState((int)32);
    }

    public void enterActiveContextTunerStationlistSAT() {
        this.enterState((int)32);
    }

    public void exitActiveContextTunerStationlistSAT() {
        this.exitState((int)32);
    }

    public void enterActiveContextNaviTMC() {
        this.enterState((int)19);
    }

    public void exitActiveContextNaviTMC() {
        this.exitState((int)19);
    }

    public void enterActiveContextPhoneAnsweredCalls() {
        this.enterState((int)21);
    }

    public void exitActiveContextPhoneAnsweredCalls() {
        this.exitState((int)21);
    }

    public void enterActiveContextPhoneLastCalls() {
        this.enterState((int)22);
    }

    public void exitActiveContextPhoneLastCalls() {
        this.exitState((int)22);
    }

    public void enterActiveContextPhoneMissedCalls() {
        this.enterState((int)23);
    }

    public void exitActiveContextPhoneMissedCalls() {
        this.exitState((int)23);
    }

    public void enterActiveContextPhoneNumberSpeller() {
        this.enterState((int)24);
    }

    public void exitActiveContextPhoneNumberSpeller() {
        this.exitState((int)24);
    }

    public void enterActiveContextPhonePINSpeller() {
        this.enterState((int)25);
    }

    public void exitActiveContextPhonePINSpeller() {
        this.exitState((int)25);
    }

    public void enterActiveContextMediaTV() {
        this.enterState((int)33);
    }

    public void exitActiveContextMediaTV() {
        this.exitState((int)33);
    }

    public void enterActiveContextNaviMap() {
        this.enterState((int)1);
    }

    public void exitActiveContextNaviMap() {
        this.exitState((int)1);
    }

    public int retrieveVideoContext() {
        if (this.states == null || this.states.isEmpty()) {
            this.resetVideoContext();
        }
        return ((Integer)this.states.get((int)(this.states.size() - 1))).intValue();
    }

    private void setColorScheme(int n) {
        this.lc.log((int)10000000, (int)2032749, (long)((long)n));
        int n2 = 0;
        if (this.isADBContext((int)n) || this.isPhoneContext((int)n)) {
            this.lc.log((int)10000000, (int)2032750);
            n2 = 0;
        } else if (this.isMapContext((int)n) || this.isNaviContext((int)n) || this.isTMCContext((int)n)) {
            this.lc.log((int)10000000, (int)2032751);
            n2 = 1;
        } else if (this.isMediaContext((int)n) || this.isTVContext((int)n) || this.isTunerContext((int)n)) {
            this.lc.log((int)10000000, (int)2032752);
            n2 = 2;
        } else {
            this.lc.log((int)10000000, (int)2032753);
        }
        SysApp.getInstance().getModelBank().sdsColorSchemeChoice.setValue((int)n2);
        this.lc.log((int)10000000, (int)2032754, (long)((long)n2));
    }

    public boolean isADBContext(int n) {
        return n == 0 || n == 34 || n == 35 || n == 36;
    }

    public boolean isMediaContext(int n) {
        return n == 2 || n == 3 || n == 4 || n == 5 || n == 6 || n == 7 || n == 8 || n == 9 || n == 37 || n == 10 || n == 11 || n == 12 || n == 13 || n == 14;
    }

    public boolean isMapContext(int n) {
        return n == 1 || n == 42 || n == 43 || n == 44;
    }

    public boolean isNaviContext(int n) {
        return n == 15 || n == 38 || n == 41 || n == 45 || n == 16 || n == 39 || n == 46 || n == 17 || n == 18 || n == 40 || n == 47 || n == 54 || n == 55;
    }

    public boolean isPhoneContext(int n) {
        return n == 20 || n == 21 || n == 22 || n == 23 || n == 24 || n == 25;
    }

    public boolean isTunerContext(int n) {
        return n == 26 || n == 27 || n == 28 || n == 56 || n == 57 || n == 29 || n == 30 || n == 58 || n == 31 || n == 32;
    }

    public boolean isTMCContext(int n) {
        return n == 19;
    }

    public boolean isTVContext(int n) {
        return n == 33;
    }

    public void flushStorage() {
        this.lc.log((int)10000000, (int)2032755);
        Framework.getStorageManager().flush();
    }

    LogChannel getLogChannel() {
        return this.lc;
    }

    ArrayList getStates() {
        return this.states;
    }
}

