/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.statemachine.ap;

import de.audi.atip.statemachine.ActionProxy;

public interface NaviActionProxy
extends ActionProxy {
    public static final int POI_NAME_LIST_DEFAULT = 0;
    public static final int POI_NAME_LIST_SEARCH = 1;
    public static final int POI_NAME_LIST_TOP = 2;
    public static final int POI_NAME_LIST_PETROL_STATIONS = 3;
    public static final int POI_NAME_LIST_SDS = 4;
    public static final int POI_NAME_LIST_GOOGLE = 5;
    public static final int POI_HK_RETURN_FROM_ANY = 0;
    public static final int POI_HK_RETURN_FROM_CLASS_LIST = 16;
    public static final int POI_HK_RETURN_FROM_CAT_LIST = 256;
    public static final int POI_HK_RETURN_FROM_NAME_LIST = 4096;
    public static final int POI_HK_RETURN_FROM_PARENT_CHILD_NAME_LIST = 8192;
    public static final int BROWSER_INVISIBLE = 0;
    public static final int BROWSER_VISIBLE = 1;
    public static final int STREETLIST_INVISIBLE = 0;
    public static final int STREETLIST_VISIBLE = 1;
    public static final int NEWNAVDBFOUND_INVISIBLE = 0;
    public static final int NEWNAVDBFOUND_VISIBLE = 1;

    public void exitRgScreenWithReturn();

    public void enterMapScreen();

    public void exitMapScreen();

    public void abortAltRouteSelection();

    public void startCalculatedRoute();

    public void enterMapBlockInRoute();

    public void exitMapBlockInRoute();

    public void enterNavDestFormScreen();

    public void leaveNavRpRouteOpt();

    public void navEditHKReturn();

    public void navInfoEntered();

    public void navMemoryEntered();

    public void navInfoExited();

    public void navPOIHKReturn(int var1);

    public void enterNavSetup();

    public void exitNavSetup();

    public void navPOIStartRRD(int var1);

    public void navPOIStopRRD(int var1);

    public void leaveNavRpStageMoveWithHKReturn();

    public void navigationEntered();

    public void navigationLeft();

    public void navFuelFeatureActive(int var1);

    public void navOffrWPRecordingLeftWithHKReturn();

    public void navPositionInMapEntered();

    public void navPositionInMapConfirmTimer();

    public void navBrowser(int var1);

    public void navStreetList(int var1);

    public void abortAddressInput();

    public void startupFinished(int var1);

    public void newNavDBFound(int var1);

    public void startNavDbActivation();
}

