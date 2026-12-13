/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwkbd;

import de.audi.atip.hmi.KbdService;
import de.audi.atip.power.PowerEventListener;
import de.audi.tghu.fwkbd.KbdActivator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.keypanel.DSIKeyPanel;

public class FwKbdDSI
implements KbdService,
PowerEventListener {
    private static FwKbdDSI instance;
    private DSIKeyPanel dsiKeyPanel;
    private static final int OFF = 0;
    private static final int ON = 1;
    private static final int[][] hardkeyTableDSI;
    private int hardkeyIndex;
    private static final int[][] softkeyTableDSI;
    private int softkeyIndex;

    private int hardkeycode2DSIEvent(int n) {
        int n2;
        int n3 = 0;
        for (n2 = 0; n2 < hardkeyTableDSI.length; ++n2) {
            if (hardkeyTableDSI[n2][1] == n) {
                n3 = hardkeyTableDSI[n2][0];
                this.hardkeyIndex = n2;
                break;
            }
        }
        if (n2 == hardkeyTableDSI.length) {
            return 0;
        }
        return n3;
    }

    private void clearHardkeys() {
        this.clearKeys(hardkeyTableDSI);
    }

    private int softkeycode2DSIEvent(int n) {
        int n2;
        int n3 = 0;
        for (n2 = 0; n2 < softkeyTableDSI.length; ++n2) {
            if (softkeyTableDSI[n2][1] == n) {
                n3 = softkeyTableDSI[n2][0];
                this.softkeyIndex = n2;
                break;
            }
        }
        if (n2 == softkeyTableDSI.length) {
            return 0;
        }
        return n3;
    }

    private void clearSoftkeys() {
        this.clearKeys(softkeyTableDSI);
    }

    private void clearKeys(int[][] nArray) {
        for (int i = 0; i < nArray.length; ++i) {
            if (nArray[i][2] == 1) {
                this.setlighting(nArray[i][0], false);
                nArray[i][2] = 0;
            }
        }
    }

    public synchronized void setHKIllumination(int n, boolean bl) {
        KbdActivator.logFwKbdHmi.log(10000000, 2032506, bl, (long)n);
        n = this.hardkeycode2DSIEvent(n);
        if (n == 0) {
            throw new IllegalArgumentException();
        }
        if (bl) {
            if (hardkeyTableDSI[this.hardkeyIndex][2] == 0) {
                this.setlighting(n, true);
                FwKbdDSI.hardkeyTableDSI[this.hardkeyIndex][2] = 1;
            }
        } else if (hardkeyTableDSI[this.hardkeyIndex][2] == 1) {
            this.setlighting(n, false);
            FwKbdDSI.hardkeyTableDSI[this.hardkeyIndex][2] = 0;
        }
    }

    public synchronized void setHKIlluminationExclusive(int n, boolean bl) {
        KbdActivator.logFwKbdHmi.log(10000000, 2032507, bl, (long)n);
        this.clearHardkeys();
        this.setHKIllumination(n, bl);
    }

    public synchronized void setSKIllumination(int n, boolean bl) {
        KbdActivator.logFwKbdHmi.log(10000000, 2032508, bl, (long)n);
        n = this.softkeycode2DSIEvent(n);
        if (n == 0) {
            throw new IllegalArgumentException();
        }
        if (bl) {
            if (softkeyTableDSI[this.softkeyIndex][2] == 0) {
                this.setlighting(n, true);
                FwKbdDSI.softkeyTableDSI[this.softkeyIndex][2] = 1;
            }
        } else if (softkeyTableDSI[this.softkeyIndex][2] == 1) {
            this.setlighting(n, false);
            FwKbdDSI.softkeyTableDSI[this.softkeyIndex][2] = 0;
        }
    }

    public synchronized void setSKIlluminationExclusive(int n, boolean bl) {
        KbdActivator.logFwKbdHmi.log(10000000, 2032509, bl, (long)n);
        this.clearSoftkeys();
        this.setSKIllumination(n, bl);
    }

    private void setlighting(int n, boolean bl) {
        KbdActivator.logFwKbdHmi.log(10000000, 2032510, bl, (long)n);
        if (this.dsiKeyPanel == null) {
            KbdActivator.logFwKbdHmi.log(10000000, 2032511);
            return;
        }
        try {
            this.dsiKeyPanel.setIllumination(1, n, bl);
        }
        catch (DSINonFatalException dSINonFatalException) {
            KbdActivator.logFwKbdHmi.log(10000000, 2032512);
            dSINonFatalException.printStackTrace();
        }
        catch (DSIFatalException dSIFatalException) {
            KbdActivator.logFwKbdHmi.log(10000000, 2032513);
            dSIFatalException.printStackTrace();
        }
    }

    public void setKbdServiceHandler(KbdService kbdService) {
        KbdServiceHandler kbdServiceHandler = (KbdServiceHandler)kbdService;
        KbdActivator.logFwKbdHmi.log(10000000, 2032514);
        int n;
        for (n = 0; n < kbdServiceHandler.softkeys.length; ++n) {
            this.setSKIllumination(softkeyTableDSI[n][1], kbdServiceHandler.softkeys[n]);
            KbdActivator.logFwKbdHmi.log(10000000, 2032515, kbdServiceHandler.softkeys[n]);
        }
        KbdActivator.logFwKbdHmi.log(10000000, 2032516);
        for (n = 0; n < kbdServiceHandler.hardkeys.length; ++n) {
            this.setHKIllumination(hardkeyTableDSI[n][1], kbdServiceHandler.hardkeys[n]);
            KbdActivator.logFwKbdHmi.log(10000000, 2032517, kbdServiceHandler.hardkeys[n]);
        }
    }

    public KbdService getKbdServiceHandler() {
        KbdService kbdServiceHandler = new KbdServiceHandler();
        int n;
        for (n = 0; n < ((KbdServiceHandler)kbdServiceHandler).softkeys.length; ++n) {
            if (softkeyTableDSI[n][2] == 1) {
                ((KbdServiceHandler)kbdServiceHandler).softkeys[n] = true;
            }
        }
        for (n = 0; n < ((KbdServiceHandler)kbdServiceHandler).hardkeys.length; ++n) {
            if (hardkeyTableDSI[n][2] == 1) {
                ((KbdServiceHandler)kbdServiceHandler).hardkeys[n] = true;
            }
        }
        return kbdServiceHandler;
    }

    void setDSIKeyPanel(DSIKeyPanel dSIKeyPanel) {
        this.dsiKeyPanel = dSIKeyPanel;
    }

    public static FwKbdDSI getInstance() {
        if (instance == null) {
            instance = new FwKbdDSI();
        }
        return instance;
    }

    public synchronized void processPowerEvent(int n) {
        KbdActivator.logFwKbdHmi.log(10000000, 2032518);
    }

    public void pause(long l) {
        try {
            Thread.sleep(l);
        }
        catch (InterruptedException interruptedException) {
            Thread.interrupted();
        }
    }

    public void blink() {
        this.setlighting(softkeyTableDSI[1][0], true);
        this.setlighting(softkeyTableDSI[0][0], true);
        this.setlighting(softkeyTableDSI[3][0], true);
        this.setlighting(softkeyTableDSI[2][0], true);
        this.pause(500L);
        this.setlighting(softkeyTableDSI[1][0], false);
        this.setlighting(softkeyTableDSI[0][0], false);
        this.setlighting(softkeyTableDSI[3][0], false);
        this.setlighting(softkeyTableDSI[2][0], false);
        this.pause(500L);
        this.setlighting(softkeyTableDSI[1][0], true);
        this.setlighting(softkeyTableDSI[0][0], true);
        this.setlighting(softkeyTableDSI[3][0], true);
        this.setlighting(softkeyTableDSI[2][0], true);
        this.pause(500L);
        this.setlighting(softkeyTableDSI[1][0], false);
        this.setlighting(softkeyTableDSI[0][0], false);
        this.setlighting(softkeyTableDSI[3][0], false);
        this.setlighting(softkeyTableDSI[2][0], false);
        this.pause(500L);
        this.setlighting(softkeyTableDSI[1][0], true);
        this.setlighting(softkeyTableDSI[0][0], true);
        this.setlighting(softkeyTableDSI[3][0], true);
        this.setlighting(softkeyTableDSI[2][0], true);
        this.pause(500L);
        this.setlighting(softkeyTableDSI[1][0], softkeyTableDSI[1][2] == 1);
        this.setlighting(softkeyTableDSI[0][0], softkeyTableDSI[0][2] == 1);
        this.setlighting(softkeyTableDSI[3][0], softkeyTableDSI[3][2] == 1);
        this.setlighting(softkeyTableDSI[2][0], softkeyTableDSI[2][2] == 1);
    }

    public void setHKIlluminationOff() {
        this.clearHardkeys();
    }

    public static synchronized int litHardkey() {
        for (int i = 0; i < hardkeyTableDSI.length; ++i) {
            if (hardkeyTableDSI[i][2] == 1) {
                return hardkeyTableDSI[i][1];
            }
        }
        return 0;
    }

    public void setSKIlluminationOff() {
        this.clearSoftkeys();
    }

    static {
        hardkeyTableDSI = new int[][]{{15, 1, 0}, {1, 2, 0}, {2, 3, 0}, {3, 4, 0}, {4, 5, 0}, {5, 6, 0}, {6, 7, 0}, {7, 8, 0}};
        softkeyTableDSI = new int[][]{{8, 9, 0}, {9, 10, 0}, {11, 11, 0}, {12, 12, 0}};
    }

    private static class KbdServiceHandler
    implements KbdService,
    Cloneable {
        private boolean[] hardkeys = new boolean[8];
        private boolean[] softkeys = new boolean[4];

        private KbdServiceHandler() {
        }

        public void setHKIllumination(int n, boolean bl) {
            int n2 = this.hkKeycode2Index(n);
            if (n2 != -1) {
                this.hardkeys[n2] = bl;
            }
        }

        public void setHKIlluminationExclusive(int n, boolean bl) {
            int n2 = this.hkKeycode2Index(n);
            if (n2 != -1) {
                this.clearHKs();
                this.hardkeys[n2] = bl;
            }
        }

        public void setSKIllumination(int n, boolean bl) {
            int n2 = this.skKeycode2Index(n);
            if (n2 != -1) {
                this.softkeys[n2] = bl;
            }
        }

        public void setSKIlluminationExclusive(int n, boolean bl) {
            int n2 = this.skKeycode2Index(n);
            if (n2 != -1) {
                this.clearSKs();
                this.softkeys[n2] = bl;
            }
        }

        private int skKeycode2Index(int n) {
            switch (n) {
                case 9: {
                    return 0;
                }
                case 10: {
                    return 1;
                }
                case 11: {
                    return 2;
                }
                case 12: {
                    return 3;
                }
            }
            return -1;
        }

        private int hkKeycode2Index(int n) {
            switch (n) {
                case 1: {
                    return 0;
                }
                case 2: {
                    return 1;
                }
                case 3: {
                    return 2;
                }
                case 4: {
                    return 3;
                }
                case 5: {
                    return 4;
                }
                case 6: {
                    return 5;
                }
                case 7: {
                    return 6;
                }
                case 8: {
                    return 7;
                }
            }
            return -1;
        }

        private void clearSKs() {
            this.clearArray(this.softkeys);
        }

        private void clearHKs() {
            this.clearArray(this.hardkeys);
        }

        private void clearArray(boolean[] blArray) {
            for (int i = 0; i < blArray.length; ++i) {
                blArray[i] = false;
            }
        }

        public void setKbdServiceHandler(KbdService kbdService) {
            int n;
            for (n = 0; n < this.hardkeys.length; ++n) {
                this.hardkeys[n] = ((KbdServiceHandler)kbdService).hardkeys[n];
            }
            for (n = 0; n < this.softkeys.length; ++n) {
                this.softkeys[n] = ((KbdServiceHandler)kbdService).softkeys[n];
            }
        }

        public KbdService getKbdServiceHandler() {
            KbdService kbdService;
            try {
                kbdService = (KbdService)this.clone();
            }
            catch (Exception exception) {
                System.err.println("KbdServiceHandler: exception in clone:" + exception);
                kbdService = new KbdServiceHandler();
            }
            return kbdService;
        }

        protected Object clone() throws CloneNotSupportedException {
            KbdService kbdServiceHandler = new KbdServiceHandler();
            kbdServiceHandler.setKbdServiceHandler(this);
            return kbdServiceHandler;
        }

        public void setHKIlluminationOff() {
            this.clearHKs();
        }

        public void setSKIlluminationOff() {
            this.clearSKs();
        }
    }
}

