/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.interapp.ToneService;
import de.audi.atip.util.SimpleIntObjectMap;
import de.audi.tghu.tone.app.ToneAppFull;
import java.util.ArrayList;
import java.util.List;

public class ToneServiceHandler {
    private final List toneServices = new ArrayList();
    private final SimpleIntObjectMap rotarySettingsMap = new SimpleIntObjectMap();
    private final ToneAppFull tone;

    ToneServiceHandler(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void add(final ToneService toneService) {
        this.toneServices.add(toneService);
        synchronized (this.rotarySettingsMap) {
            final int[] keys = this.rotarySettingsMap.getKeys();
            if (keys.length > 0) {
                for (int i = 0; i < keys.length; ++i) {
                    final RotarySettings rotarySettings = (RotarySettings)this.rotarySettingsMap.get(keys[i]);
                    this.tone.logger.app.log(10000000, "ToneServiceHandler.add(%1) %2", toneService, rotarySettings);
                    if (rotarySettings.min != Integer.MIN_VALUE && rotarySettings.max != Integer.MIN_VALUE) {
                        toneService.setRangeLimits(rotarySettings.id, rotarySettings.min, rotarySettings.max);
                    }
                    if (rotarySettings.value != Integer.MIN_VALUE) {
                        toneService.setRangeValue(rotarySettings.id, rotarySettings.value);
                    }
                }
            }
            else {
                this.tone.logger.app.log(10000000, "ToneServiceHandler.add(%1)", toneService);
            }
        }
    }

    public void naviInUse(boolean bl) {
        this.tone.logger.app.log(10000000, "ToneServiceHandler.naviInUse(%1)", bl);
        for (int i = 0, n = this.toneServices.size(); i < n; ++i) {
            ToneService toneService = (ToneService)this.toneServices.get(i);
            toneService.naviInUse(bl);
        }
    }

    public void activeVolumeSetting(int n) {
        this.tone.logger.app.log(10000000, "ToneServiceHandler.activeVolumeSetting(%1)", (long)n);
        for (int i = 0, n2 = this.toneServices.size(); i < n2; ++i) {
            ToneService toneService = (ToneService)this.toneServices.get(i);
            toneService.activeVolumeSetting(n);
        }
    }

    public void setRangeLimits(int n, int n2, int n3) {
        this.tone.logger.app.log(10000000, "ToneServiceHandler.setRangeLimits(%1, %2, %3)", (long)n, (long)n2, (long)n3);
        RotarySettings rotarySettings = this.getRotarySettings(n);
        rotarySettings.min = n2;
        rotarySettings.max = n3;
        for (int i = 0, n4 = this.toneServices.size(); i < n4; ++i) {
            ToneService toneService = (ToneService)this.toneServices.get(i);
            toneService.setRangeLimits(n, n2, n3);
        }
    }

    public void setRangeValue(int n, int n2) {
        this.tone.logger.app.log(10000000, "ToneServiceHandler.setRangeValue(%1, %2)", (long)n, (long)n2);
        this.getRotarySettings((int)n).value = n2;
        for (int i = 0, n3 = this.toneServices.size(); i < n3; ++i) {
            ToneService toneService = (ToneService)this.toneServices.get(i);
            toneService.setRangeValue(n, n2);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private RotarySettings getRotarySettings(int n) {
        synchronized (this.rotarySettingsMap) {
            RotarySettings rotarySettings = (RotarySettings)this.rotarySettingsMap.get(n);
            if (rotarySettings == null) {
                rotarySettings = new RotarySettings(n);
                this.rotarySettingsMap.add(n, rotarySettings);
            }
            return rotarySettings;
        }
    }

    private static class RotarySettings {
        static final int UNDEF = Integer.MIN_VALUE;
        final int id;
        int min = Integer.MIN_VALUE;
        int max = Integer.MIN_VALUE;
        int value = Integer.MIN_VALUE;

        RotarySettings(int n) {
            this.id = n;
        }

        public String toString() {
            StringBuffer stringBuffer = new StringBuffer(50);
            stringBuffer.append("id:");
            stringBuffer.append(this.id);
            stringBuffer.append(", min:");
            stringBuffer.append(this.min);
            stringBuffer.append(", max:");
            stringBuffer.append(this.max);
            stringBuffer.append(", value:");
            stringBuffer.append(this.value);
            return stringBuffer.toString();
        }
    }
}

