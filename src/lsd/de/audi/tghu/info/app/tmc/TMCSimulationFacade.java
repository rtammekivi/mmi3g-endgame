/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.info.app.tmc;

import de.audi.atip.log.LogChannel;
import de.audi.atip.log.LogChannelFactory;
import de.audi.tghu.info.app.tmc.TMCSimulation;
import java.util.HashMap;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tmc.DSITmc;
import org.dsi.ifc.tmc.DSITmcListener;

public class TMCSimulationFacade
implements DSITmc {
    private DSITmcListener tmcListener;
    private LogChannel logCh;
    private HashMap map;

    public TMCSimulationFacade(DSITmcListener dSITmcListener, LogChannelFactory logChannelFactory) {
        this.tmcListener = dSITmcListener;
        this.map = new HashMap(5);
        this.logCh = logChannelFactory.getLogChannel("App.Info.SimFacade");
    }

    public void setTmcWindowOne(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328045);
        this.getSimulation(1L).setTmcWindowOne(l, n, nArray);
        this.logCh.log(10000000, 328046);
    }

    public void setTmcWindowTwo(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328047);
        this.getSimulation(2L).setTmcWindowTwo(l, n, nArray);
        this.logCh.log(10000000, 328048);
    }

    public void setTmcWindowThree(long l, int n, int[] nArray) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328049);
        this.getSimulation(3L).setTmcWindowThree(l, n, nArray);
        this.logCh.log(10000000, 328050);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private TMCSimulation getSimulation(long l) {
        TMCSimulation tMCSimulation = null;
        synchronized (this.map) {
            Long l2 = new Long(l);
            tMCSimulation = (TMCSimulation)this.map.get(l2);
            if (tMCSimulation == null) {
                tMCSimulation = new TMCSimulation(this.tmcListener, l);
                this.map.put(l2, tMCSimulation);
            }
            return tMCSimulation;
        }
    }

    public void clearNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.logCh.log(10000000, 328051);
    }

    public void clearNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.logCh.log(10000000, 328051);
    }

    public void clearNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.logCh.log(10000000, 328051);
    }

    public String getName() {
        return "TMC-Simulation-Facade";
    }

    public String getServiceAdapterVersion() {
        return null;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.logCh.log(10000000, 328052);
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.logCh.log(10000000, 328052);
    }

    public void setNotification(short s, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.logCh.log(10000000, 328052);
    }

    public void phonemesForTmcMsg(int n) throws DSINonFatalException, DSIFatalException {
        this.logCh.log(10000000, 328053);
        this.getSimulation(1L).phonemesForTmcMsg(n);
    }
}

