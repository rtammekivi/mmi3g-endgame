/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.settings.app;

import de.audi.tghu.settings.app.LanguageProcessor;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.sss.DSISSSListener;

public class SDSListener
implements DSISSSListener {
    LanguageProcessor languageProcessor;
    short[] attributes = new short[]{2};

    public void setDSIValue(int n) {
    }

    public SDSListener(LanguageProcessor languageProcessor) {
        this.languageProcessor = languageProcessor;
        this.createSDSListener();
    }

    void createSDSListener() {
        if (this.languageProcessor.dsiSDS != null) {
            try {
                this.languageProcessor.dsiSDS.setNotification(this.attributes, (DSIListener)this);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.languageProcessor.logMain.log(10000000, 721006);
                dSINonFatalException.printStackTrace();
            }
            catch (DSIFatalException dSIFatalException) {
                this.languageProcessor.logMain.log(10000000, 721007);
                dSIFatalException.printStackTrace();
            }
            this.languageProcessor.logMain.log(10000000, 721014);
        } else {
            this.languageProcessor.logMain.log(10000000, 721015);
        }
    }

    public void asyncException(int n, String string, int n2) {
    }

    public void updateGcfState(int n, int n2) {
    }

    public void updateAvailableLanguages(String[] stringArray, int n) {
        this.languageProcessor.logDSI.log(1000000, 721016, (Object)stringArray, (long)n);
        if (n != 1) {
            this.languageProcessor.logDSI.log(1000000, 721011);
            return;
        }
        for (int i = 0; i < stringArray.length; ++i) {
            this.languageProcessor.logDSI.log(1000000, 721017, (Object)stringArray[i]);
        }
        this.languageProcessor.availableSDSLanguages = stringArray;
    }

    public void gcfCommand(String string) {
    }

    public void setLanguage(int n) {
    }
}

