/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.base.Framework;
import de.audi.atip.i18n.I18NTarget;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.MediaPlayer;
import org.dsi.ifc.media.DSIMedia;

public class MediaLanguageController
implements I18NTarget {
    private final MediaPlayer mp;
    private DSIMedia dsi;

    MediaLanguageController(MediaPlayer mediaPlayer) {
        this.mp = mediaPlayer;
    }

    void register(DSIMedia dSIMedia) {
        this.dsi = dSIMedia;
        this.setCurrentHMILanguage();
    }

    public void setLanguage(int n) {
        this.mp.logger.main.log(1000000, 131136, (long)n);
        this.setLanguage(n, I18NTarget.LANGUAGES[n].getCode());
    }

    public void setCurrentHMILanguage() {
        this.setLanguage(Framework.getLanguageManager().getHMILanguageIndex(), Framework.getLanguageManager().getHMILanguage());
    }

    private void setLanguage(int n, String string) {
        this.mp.logger.dsi.log(1000000, 131137, (Object)string);
        try {
            this.dsi.setPreferredLanguage(string);
        }
        catch (NullPointerException nullPointerException) {
            this.mp.logger.dsi.log(10000, 131138, (Object)string);
        }
        catch (Exception exception) {
            this.mp.logger.dsi.log(10000, 131139, (Object)string, (Throwable)exception);
        }
        this.mp.sourceCtrl.updateActiveSourceInfo();
        MediaContent mediaContent = this.mp.contentMgr.getActiveContent();
        if (mediaContent != null) {
            mediaContent.languageChanged(n, string);
        }
    }
}

