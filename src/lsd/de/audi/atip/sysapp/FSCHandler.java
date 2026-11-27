// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.sysapp;

import org.dsi.ifc.swdlselection.ConfigInfo;
import org.dsi.ifc.swdlselection.LameClient;
import de.audi.atip.msg.MessageDistributor;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;
import de.audi.atip.msg.MessageListener;

public class FSCHandler implements MessageListener, DSISwdlSelectionListener
{
    private SysApp sysapp;
    private DSISwdlSelection softwareEnabling;
    private int[] fsc;
    private LogChannel logFSC;
    
    FSCHandler(final SysApp sysapp, final DSISwdlSelection dsiSwdlSelection) {
        this.sysapp = null;
        this.softwareEnabling = null;
        this.fsc = null;
        this.logFSC = Framework.getLogChannel("Fw.SysApp.FSC");
        this.sysapp = sysapp;
        this.init(dsiSwdlSelection);
        this.setFSC(null);
    }
    
    public int[] getFSC() {
        return this.fsc;
    }
    
    private void triggerFSCReread() {
        this.logFSC.log(10000000, 2031859);
        if (this.softwareEnabling != null) {
            try {
                this.logFSC.log(1000000, 2031860);
                this.softwareEnabling.updateSoftwareEnabling();
            }
            catch (final DSINonFatalException ex) {
                this.logFSC.log(10000, 2031861, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logFSC.log(1000, 2031861, ex2);
            }
        }
        else {
            this.logFSC.log(100000, 2031862);
        }
    }
    
    void init(final DSISwdlSelection softwareEnabling) {
        this.logFSC.log(10000000, 2031863, softwareEnabling);
        this.shutdown();
        this.softwareEnabling = softwareEnabling;
        if (softwareEnabling != null) {
            try {
                this.logFSC.log(1000000, 2031864, 2L);
                softwareEnabling.setNotification((short)2, this);
            }
            catch (final DSINonFatalException ex) {
                this.logFSC.log(10000, 2031865, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logFSC.log(1000, 2031866, ex2);
            }
        }
    }
    
    void shutdown() {
        this.logFSC.log(10000000, 2031867);
        if (this.softwareEnabling != null) {
            try {
                this.logFSC.log(1000000, 2031868, 2L);
                this.softwareEnabling.clearNotification((short)2, this);
            }
            catch (final DSINonFatalException ex) {
                this.logFSC.log(100000, 2031869, ex);
            }
            catch (final DSIFatalException ex2) {
                this.logFSC.log(100000, 2031870, ex2);
            }
            this.softwareEnabling = null;
        }
    }
    
    private boolean includesFSC(final int[] array, final int n) {
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == n) {
                return true;
            }
        }
        return false;
    }
    
    private void setFSC(final int[] fsc) {
        this.logFSC.log(1000000, 2031871, fsc);
        this.fsc = fsc;
        if (fsc == null) {
            this.sysapp.enableFSC(0, true);
            this.sysapp.enableFSC(65536, true);
            this.sysapp.enableFSC(131072, true);
            this.sysapp.enableFSC(196608, true);
            this.sysapp.enableFSC(262144, true);
            this.sysapp.enableFSC(327680, true);
            this.sysapp.enableFSC(393216, true);
            this.sysapp.enableFSC(458752, true);
            this.sysapp.enableFSC(655360, true);
            this.sysapp.enableFSC(720896, true);
        }
        else {
            this.sysapp.enableFSC(0, true);
            this.sysapp.enableFSC(65536, true);
            this.sysapp.enableFSC(131072, true);
            this.sysapp.enableFSC(196608, true);
            this.sysapp.enableFSC(262144, this.includesFSC(fsc, 262144));
            this.sysapp.enableFSC(327680, true);
            this.sysapp.enableFSC(393216, true);
            this.sysapp.enableFSC(458752, true);
            this.sysapp.enableFSC(655360, true);
            this.sysapp.enableFSC(720896, true);
        }
    }
    
    public void addMessageDistributor(final MessageDistributor messageDistributor) {
    }
    
    public void processMessage(final int n) {
        this.logFSC.log(10000000, 2031872, n);
        if (20 == n) {
            this.triggerFSCReread();
        }
    }
    
    public void updateSoftwareEnabling(final int[] fsc, final int n) {
        this.logFSC.log(10000000, 2031873, fsc, n);
        if (n == 1) {
            this.setFSC(fsc);
        }
    }
    
    public void updateIllegalFSCs(final int[] array, final int n) {
    }
    
    public void checkConsistency(final int n) {
    }
    
    public void getIncompatibleDevices(final String[] array, final String[] array2) {
    }
    
    public void getMedia(final int[] array) {
    }
    
    public void getUserDefinedAllowed(final boolean b) {
    }
    
    public void setMedium(final int n, final String s, final String[] array) {
    }
    
    public void setRelease(final int n, final String s) {
    }
    
    public void setTargetLanguage(final short n) {
    }
    
    public void startVersionUpload(final boolean b) {
    }
    
    public void updateLameClients(final LameClient[] array, final int n) {
    }
    
    public void asyncException(final int n, final String s, final int n2) {
    }
    
    public void encryptFile(final String s, final int n) {
    }
    
    public void storeNfsIpAddress(final String s) {
    }
    
    public void updateLimitedLifetime(final boolean b, final int n) {
    }
    
    public void updateEngineering(final boolean b, final int n) {
    }
    
    public void updateUserSwdl(final boolean b, final int n) {
    }
    
    public void checkSignature(final boolean b, final String s) {
    }
    
    public void getPublicKey(final short[] array, final boolean b) {
    }
    
    public void updateAreFSCsSigned(final boolean b, final int n) {
    }
    
    public void updateRingNotOK(final boolean b, final int n) {
    }
    
    public void checkSingleFsc(final int n, final int n2) {
    }
    
    public void checkConsistencyEx(final int n, final boolean b, final String s, final int n2) {
    }
    
    public void decryptFile(final String s, final int n) {
    }
    
    public void updateEndDownload(final boolean b, final int n) {
    }
    
    public void abortSetMedium() {
    }
    
    public void abortSetRelease() {
    }
    
    public void updateConfigCheck(final ConfigInfo configInfo, final int n) {
    }
    
    public void updateConfigFinalize(final ConfigInfo configInfo, final int n) {
    }
    
    public void updateConfigPrepare(final String s, final int n) {
    }
    
    public void getFinalizeTargets(final int[] array) {
    }
    
    public void setFinalizeTarget(final int n, final long n2, final long n3, final long n4) {
    }
    
    public void updateInsertedSDCards(final byte b, final int n) {
    }
    
    public void updateUnitType(final int n, final int n2) {
    }
}
