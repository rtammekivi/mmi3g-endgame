/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.modelaccess.HMIModelGUI;

public interface HMIModel
extends HMIModelGUI,
HMIModelApp {
    public static final int STATUS_WAITING = 0;
    public static final int STATUS_OK = 1;
    public static final int STATUS_ERROR = 2;
    public static final int STATUS_VALUE_NOT_APPLICABLE = 3;
    public static final int HINT_CURSOR_MUST_JOIN = 1;
    public static final int HINT_CURSOR_SHOULD_JOIN = 2;
    public static final int HINT_KEEP_TOOLTIP_SHOWN = 4;
    public static final int HINT_DATA_REFRESH = 8;
    public static final int HINT_SLIDINGLIST_FILLED_FROM_START = 16;

    public boolean isEmpty();

    public void deferredConnected();
}

