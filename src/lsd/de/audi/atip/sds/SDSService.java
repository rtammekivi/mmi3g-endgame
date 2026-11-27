/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sds;

public interface SDSService {
    public static final int EVENT_CATEGORY_NONE = 0;
    public static final int EVENT_CATEGORY_TONE_SETTING = -1;
    public static final String KEEP_ENTERTAINMENT_OFF = "@@@KeepEntertainmentOff@@@";

    public void sendResult(int var1, int var2);

    public void sendResult(int var1, String var2, int var3);

    public void sendResult(int var1, String var2);

    public void sendResult(int var1, String var2, String var3);

    public void abortSDSSession();

    public void abortSDSSession(boolean var1);

    public void sendSDSEvent(int var1);

    public void sendSDSEvent(int var1, int var2);

    public void sendSDSResumeEvent(int var1, boolean var2);

    public void addVideoContext(int var1);

    public void removeVideoContext(int var1);

    public boolean startDDSPress();

    public void endDDSPress();

    public int getActiveCommandID();

    public boolean isSDSInactive();
}

