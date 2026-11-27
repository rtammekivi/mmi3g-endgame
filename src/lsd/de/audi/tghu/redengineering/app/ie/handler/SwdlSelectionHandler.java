/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie.handler;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.redengineering.app.ie.IEApp;
import java.io.File;
import org.dsi.ifc.swdlselection.ConfigInfo;
import org.dsi.ifc.swdlselection.DSISwdlSelection;
import org.dsi.ifc.swdlselection.DSISwdlSelectionListener;
import org.dsi.ifc.swdlselection.LameClient;

public class SwdlSelectionHandler
implements DSISwdlSelectionListener {
    private static final int DSI_IDLE = 0;
    private static final int DSI_ENCRYPTION_RUNNING = 1;
    private static final int DSI_DECRYPTION_RUNNING = 2;
    private static final String ALGORITHM = "AES";
    private static final int KEY_LENGTH = 32;
    private final IEApp ieApp;
    private final LogChannel lc;
    private DSISwdlSelection dsiSwdlSelection;
    private int dsiState = 0;

    public SwdlSelectionHandler(IEApp iEApp) {
        this.ieApp = iEApp;
        this.lc = iEApp.getLogChannel();
    }

    public String toString() {
        return "SwdlSelectionHandler";
    }

    public void registerDSI(DSISwdlSelection dSISwdlSelection) {
        this.dsiSwdlSelection = dSISwdlSelection;
    }

    public void unregisterDSI() {
        this.dsiSwdlSelection = null;
    }

    public void encrypt(File file, String string) {
        this.lc.log(10000000, 0x110070, (Object)file, (Object)string);
        try {
            byte[] byArray = this.createKey(string);
            String string2 = file.getAbsolutePath();
            this.lc.log(10000000, 0x110071, (Object)ALGORITHM, (Object)string2, (Object)byArray);
            this.dsiSwdlSelection.encryptFile(ALGORITHM, string2, byArray);
            this.dsiState = 1;
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114226, (Object)file, (Object)string, (Throwable)nullPointerException);
            this.ieApp.encryptionFinished(false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 1114227, (Object)file, (Object)string, (Throwable)exception);
            this.ieApp.encryptionFinished(false);
        }
    }

    public void decrypt(File file, String string) {
        this.lc.log(10000000, 1114228, (Object)file, (Object)string);
        try {
            byte[] byArray = this.createKey(string);
            String string2 = file.getAbsolutePath();
            this.lc.log(10000000, 1114229, (Object)ALGORITHM, (Object)string2, (Object)byArray);
            this.dsiSwdlSelection.decryptFile(ALGORITHM, string2, byArray);
            this.dsiState = 2;
        }
        catch (NullPointerException nullPointerException) {
            this.lc.log(10000, 1114230, (Object)file, (Object)string, (Throwable)nullPointerException);
            this.ieApp.decryptionFinished(false);
        }
        catch (Exception exception) {
            this.lc.log(10000, 0x110077, (Object)file, (Object)string, (Throwable)exception);
            this.ieApp.decryptionFinished(false);
        }
    }

    private byte[] createKey(String string) {
        byte[] byArray;
        byte[] byArray2 = string.getBytes();
        if (byArray2.length > 32) {
            byArray = new byte[32];
            System.arraycopy((Object)byArray2, 0, (Object)byArray, 0, 32);
        } else if (byArray2.length < 32) {
            byArray = new byte[32];
            System.arraycopy((Object)byArray2, 0, (Object)byArray, 0, byArray2.length);
        } else {
            byArray = byArray2;
        }
        return byArray;
    }

    public void decryptFile(String string, int n) {
        this.lc.log(10000000, 1114232, (Object)string, (long)n);
        boolean bl = n == 1;
        this.ieApp.decryptionFinished(bl);
        this.dsiState = 0;
    }

    public void encryptFile(String string, int n) {
        this.lc.log(10000000, 1114233, (Object)string, (long)n);
        boolean bl = n == 1;
        this.ieApp.encryptionFinished(bl);
        this.dsiState = 0;
    }

    public void asyncException(int n, String string, int n2) {
        this.lc.log(10000, 1114234, (Object)string, (long)n, (long)n2);
        switch (this.dsiState) {
            case 2: {
                this.ieApp.decryptionFinished(false);
                this.dsiState = 0;
                break;
            }
            case 1: {
                this.ieApp.encryptionFinished(false);
                this.dsiState = 0;
                break;
            }
            default:
        }
    }

    public void checkConsistencyEx(int n, boolean bl, String string, int n2) {
    }

    public void getFinalizeTargets(int[] nArray) {
    }

    public void setFinalizeTarget(int n, long l, long l2, long l3) {
    }

    public void updateInsertedSDCards(byte by, int n) {
    }

    public void updateConfigCheck(ConfigInfo configInfo, int n) {
    }

    public void updateConfigFinalize(ConfigInfo configInfo, int n) {
    }

    public void updateConfigPrepare(String string, int n) {
    }

    public void updateEndDownload(boolean bl, int n) {
    }

    public void checkConsistency(int n) {
    }

    public void checkSignature(boolean bl, String string) {
    }

    public void checkSingleFsc(int n, int n2) {
    }

    public void getIncompatibleDevices(String[] stringArray, String[] stringArray2) {
    }

    public void getMedia(int[] nArray) {
    }

    public void getPublicKey(short[] sArray, boolean bl) {
    }

    public void getUserDefinedAllowed(boolean bl) {
    }

    public void setMedium(int n, String string, String[] stringArray) {
    }

    public void setRelease(int n, String string) {
    }

    public void setTargetLanguage(short s) {
    }

    public void startVersionUpload(boolean bl) {
    }

    public void storeNfsIpAddress(String string) {
    }

    public void updateAreFSCsSigned(boolean bl, int n) {
    }

    public void updateEngineering(boolean bl, int n) {
    }

    public void updateIllegalFSCs(int[] nArray, int n) {
    }

    public void updateLameClients(LameClient[] lameClientArray, int n) {
    }

    public void updateLimitedLifetime(boolean bl, int n) {
    }

    public void updateRingNotOK(boolean bl, int n) {
    }

    public void updateSoftwareEnabling(int[] nArray, int n) {
    }

    public void updateUserSwdl(boolean bl, int n) {
    }

    public void abortSetMedium() {
    }

    public void abortSetRelease() {
    }

    public void updateUnitType(int n, int n2) {
    }
}

