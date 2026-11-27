/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.tts;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.tts.TTSInfo;

public interface DSITTSListener
extends DSIListener {
    public void updateAudioRequest(TTSInfo var1, int var2);

    public void updateLanguage(String var1, int var2);

    public void updateVoice(String var1, int var2);

    public void updateVolume(long var1, int var3);

    public void updateSpeed(long var1, int var3);

    public void updatePitch(long var1, int var3);

    public void updateAvailableLanguages(String[] var1, int var2);

    public void updateVoiceList(String[] var1, int var2);

    public void updateMinVolume(long var1, int var3);

    public void updateMaxVolume(long var1, int var3);

    public void updateMinSpeed(long var1, int var3);

    public void updateMaxSpeed(long var1, int var3);

    public void updateMinPitch(long var1, int var3);

    public void updateMaxPitch(long var1, int var3);

    public void responseSetRole(int var1);

    public void responseAudioTrigger(short var1, int var2);

    public void responseSetLanguage(int var1);

    public void responseSetVoice(int var1);

    public void responseSetVolume(int var1);

    public void responseSetSpeed(int var1);

    public void responseSetPitch(int var1);
}

