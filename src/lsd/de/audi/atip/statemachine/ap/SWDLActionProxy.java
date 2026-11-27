/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface SWDLActionProxy
extends ActionProxy {
    public void swdlEntered();

    public void swdlExit();

    public void swdlProgressEntered();

    public void swdlProgressExit();

    public void swdlProgressDetailEntered();

    public void swdlProgressDetailExit();

    public void swdlRebootEntered();

    public void swdlSummaryEntered();

    public void swdlSummaryExit();

    public void swdlStartWaitLostDevices();

    public void swdlStopWaitLostDevices();

    public void swdlTriggerEntered();

    public void swdlTriggerExit();

    public void swdlDeviceSelectEntered();

    public void swdlModuleSelectEntered();

    public void swdlInterruptDownload();

    public void swdlAbortReadingReleases();

    public void swdlAbortReadingMetainfo();

    public void swdlLeaveSummaryChanged();

    public void swdlLeavePopupByHKReturn();

    public void swdlLoggingEntered();
}

