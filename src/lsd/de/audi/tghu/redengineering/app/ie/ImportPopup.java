/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app.ie;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.sysapp.ClampStateListener;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.redengineering.app.ie.IEApplication;
import de.audi.tghu.redengineering.app.ie.IEClient;
import java.io.File;
import org.dsi.ifc.powermanagement.DSIPowerManagement;

public class ImportPopup
implements ButtonListener,
SpellerListener,
ClampStateListener,
TimerListener {
    private static final int PASSWORD_OK = 0;
    private static final int REBOOT_DELAY_SECS = 3;
    private final IEApplication app;
    private final File importFile = new File(IEClient.EXCHANGE_DIR, "ie.zip.aes");
    private DSIPowerManagement dsiPM;

    ImportPopup(IEApplication iEApplication) {
        this.app = iEApplication;
        this.app.mb.decryptPwNowButton.setButtonListener(this);
        this.app.mb.decryptPwLaterButton.setButtonListener(this);
        this.app.mb.decryptPwNeverButton.setButtonListener(this);
        this.app.mb.decryptPwSpeller.setSpellerListener(this);
        this.app.mb.decryptProgressChoice.setStatus(0);
        Framework.getSysApp().registerClampStateListener(this);
    }

    public void registerDSI(DSIPowerManagement dSIPowerManagement) {
        this.dsiPM = dSIPowerManagement;
    }

    void importFinished(boolean bl) {
        this.app.lc.log(10000000, 0x110051, bl, (Object)this.importFile);
        this.importFile.delete();
        if (bl) {
            this.app.lc.log(10000000, 0x110050, bl, 3L);
            new Timer(3000L, true, this).start();
        }
    }

    public void keyTyped(int n) {
        switch (n) {
            case 170041: {
                this.app.lc.log(10000000, 1114194, (long)n);
                this.app.mb.decryptPwNowButton.fireEvent(0);
                break;
            }
            case 170039: {
                this.app.lc.log(10000000, 1114195, (long)n);
                Framework.getHMIService().removePopup(170012);
                break;
            }
            case 170040: {
                this.app.lc.log(10000000, 1114196, (Object)this.importFile, (long)n);
                this.importFile.delete();
                Framework.getHMIService().removePopup(170012);
                break;
            }
            case 170038: {
                break;
            }
            default: {
                this.app.lc.log(10000, 0x110055, (long)n);
            }
        }
    }

    public void textChanged(int n, String string) {
        this.app.lc.log(10000000, 1114198, (Object)string);
        this.app.mb.decryptSpellerExitChoice.setValue(0);
        this.app.mb.swdlSettingsResultChoice.setStatus(0);
        this.app.mb.decryptPwSpeller.fireEvent(0);
        this.app.runUserImport(string);
        this.app.mb.decryptPwSpeller.clear();
    }

    public void updateClamp15State(boolean bl) {
        this.app.lc.log(10000000, 1114200, bl);
        if (bl) {
            if (this.importFile.exists()) {
                Framework.getHMIService().showPopup(170012);
            } else {
                this.app.lc.log(10000000, 1114201, bl, (Object)this.importFile);
            }
        }
    }

    public void fireTimer(Timer timer) {
        this.app.lc.log(10000000, 1114202);
        try {
            this.dsiPM.RebootSystem();
        }
        catch (Exception exception) {
            this.app.lc.log(10000, 1114203, (Throwable)exception);
        }
    }

    public void updateClampSState(boolean bl) {
    }

    public void updateClampXState(boolean bl) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void commandPressed(int n, int n2) {
    }

    public void cancelTimer(Timer timer) {
    }
}

