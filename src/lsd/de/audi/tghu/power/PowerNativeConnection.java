// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.power;

import de.audi.atip.util.CommandLineExecuter;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.powermanagement.DSIPowerManagement;
import org.dsi.ifc.powermanagement.DSIPowerManagementListener;

public final class PowerNativeConnection implements DSIPowerManagementListener
{
    private static PowerNativeConnection instance;
    private DSIPowerManagement dsiPwr;
    private Object syncDSI;
    private boolean dsiAvailable;
    private LogChannel log;
    private boolean slayJ9;
    
    private PowerNativeConnection() {
        this.syncDSI = new Object();
        this.dsiAvailable = false;
        this.log = Framework.getLogChannel("Fw.Power.DSI");
        this.slayJ9 = false;
    }
    
    void powerDSIIsAvailable() {
        synchronized (this.syncDSI) {
            this.dsiAvailable = true;
            this.syncDSI.notifyAll();
        }
    }
    
    void commitDisplayClose() {
        if (this.dsiAvailable) {
            try {
                this.log.log(1000000, 2032650);
                this.dsiPwr.DisplayReady();
            }
            catch (final DSINonFatalException ex) {
                this.log.log(1000000, 2032651, ex);
            }
            catch (final DSIFatalException ex2) {
                this.log.log(1000000, 2032652, ex2);
            }
        }
    }
    
    void waitForDSIPower() {
        this.log.log(1000000, 2031819);
        synchronized (this.syncDSI) {
            if (!this.dsiAvailable) {
                this.log.log(1000000, 2032653);
                try {
                    this.syncDSI.wait(5000L);
                }
                catch (final InterruptedException ex) {
                    Thread.interrupted();
                }
            }
        }
        if (this.dsiAvailable) {
            this.log.log(1000000, 2032654);
        }
        else {
            this.log.log(1000, 2032655);
        }
    }
    
    public static PowerNativeConnection getInstance() {
        if (PowerNativeConnection.instance == null) {
            PowerNativeConnection.instance = new PowerNativeConnection();
        }
        return PowerNativeConnection.instance;
    }
    
    public void asyncException(final int n, final String s, final int n2) {
        PowerManagerImpl.getInstance().pwrLogDsi.log(100000, 2032656, s, n2, n);
    }
    
    public void updatePowerManagementState(final int currentPowerState, final int n) {
        if (n == 1) {
            final PowerManagerImpl instance = PowerManagerImpl.getInstance();
            instance.pwrLogDsi.log(1000000, 2032657, PowerManagerImpl.getInstance().getPowerStateNameById(currentPowerState));
            instance.setCurrentPowerState(currentPowerState);
            if (currentPowerState == 3 && this.slayJ9) {
                this.slayJ9 = false;
                this.slayJ9();
            }
        }
        else {
            PowerManagerImpl.getInstance().pwrLogDsi.log(100000, 2032658, currentPowerState);
        }
    }
    
    void setPwrMgmtDsi(final DSIPowerManagement dsiPwr) {
        if (dsiPwr != null) {
            PowerManagerImpl.getInstance().pwrLogDsi.log(10000000, 2032659);
            this.dsiPwr = dsiPwr;
            try {
                dsiPwr.setNotification((short)1, this);
            }
            catch (final DSIFatalException ex) {
                PowerManagerImpl.getInstance().pwrLogDsi.log(10000, 2032660, ex);
            }
            catch (final DSINonFatalException ex2) {
                PowerManagerImpl.getInstance().pwrLogDsi.log(100000, 2032660, ex2);
            }
        }
    }
    
    void setHMIReady() {
        this.log.log(10000000, 2032661);
        try {
            this.waitForDSIPower();
            this.dsiPwr.setHMIReady();
        }
        catch (final DSINonFatalException ex) {
            PowerManagerImpl.getInstance().pwrLogDsi.log(10000, 2032662, ex);
        }
        catch (final DSIFatalException ex2) {
            PowerManagerImpl.getInstance().pwrLogDsi.log(10000, 2032662, ex2);
        }
        catch (final NullPointerException ex3) {
            PowerManagerImpl.getInstance().pwrLogDsi.log(10000, 2032662, ex3);
        }
    }
    
    public void rebootSystem() {
        this.rebootSystem(false);
    }
    
    public void rebootSystem(final boolean b) {
        this.log.log(10000000, "Rebooting System via DSI");
        try {
            if (this.dsiPwr != null) {
                if (b) {
                    this.slayJ9 = true;
                }
                this.dsiPwr.RebootSystem();
            }
        }
        catch (final DSINonFatalException ex) {
            PowerManagerImpl.getInstance().pwrLogDsi.log(10000, "DSINonFatalException during reboot.");
        }
        catch (final DSIFatalException ex2) {
            PowerManagerImpl.getInstance().pwrLogDsi.log(10000, "DSIFatalException during reboot.");
        }
    }
    
    private void slayJ9() {
        System.out.println("Slaying the J9 with SIGNAL 11");
        CommandLineExecuter.executeCommand("slay", new String[] { "-s11", "j9" });
    }
}
