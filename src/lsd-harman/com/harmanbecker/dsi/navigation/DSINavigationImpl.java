/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.addressbook.ADBEntryImpl;
import com.harmanbecker.dsi.base.DSIBaseImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.navigation.LISpellerDataImpl;
import com.harmanbecker.dsi.navigation.LIValuelistImpl;
import com.harmanbecker.dsi.navigation.LocationImpl;
import com.harmanbecker.dsi.navigation.RouteImpl;
import com.harmanbecker.dsi.navigation.RouteOptionsImpl;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.navigation.DSINavigationListener;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteOptions;

public class DSINavigationImpl
extends DSIBaseImpl
implements DSINavigation {
    public static final short COMPONENTTYPE = 11;
    public static final short ET_RRLISTELEMENT = 4;
    public static final short ET_SEGMENTID = 6;
    public static final short ET_CALCULATEDROUTELISTELEMENT = 8;
    public static final short ET_NAVRECTANGLE = 9;
    public static final short ET_RGROUTECOSTCHANGEINFORMATION = 10;
    public static final short ET_LDLISTELEMENT = 12;
    public static final short ET_MANEUVERELEMENT = 14;
    public static final short ET_ROUTEOPTIONS = 15;
    public static final short ET_POSPOSITION = 16;
    public static final short ET_NAVLANEDATA = 18;
    public static final short ET_LISPELLERDATA = 20;
    public static final short ET_VICINITYDESCRIPTION = 21;
    public static final short ET_LOCATION = 23;
    public static final short ET_LOCATIONDESCRIPTOR = 25;
    public static final short ET_ROUTE = 26;
    public static final short ET_ROUTEDESTINATION = 28;
    public static final short ET_LIVALUELIST = 29;
    public static final short ET_LIVALUELISTELEMENT = 31;
    public static final short ET_CPNAVVERSIONINFO = 32;
    public static final short ET_NAVROUTELISTDATA = 34;
    public static final short ET_NAVPOIINFO = 36;
    public static final short ET_TRYBESTMATCHRESULTDATA = 39;
    public static final short ET_NAVTRACEMEMORYUTILIZATION = 40;
    public static final short ET_NAVTRACELISTDATA = 41;
    public static final short ET_NAVRMROUTELISTDATA = 43;
    public static final short ET_NAVRMROUTELISTARRAYDATA = 45;
    public static final short ET_TURNLISTELEMENT = 48;
    public static final short ET_DISTANCETONEXTMANEUVER = 49;

    public DSINavigationImpl(DSIManager dSIManager) {
        super((short)11, 0, dSIManager);
    }

    public DSINavigationImpl(DSIManager dSIManager, int n) {
        super((short)11, n, dSIManager);
    }

    public DSINavigationImpl(DSIManager dSIManager, int n, int n2) {
        super((short)11, n, n2, dSIManager);
    }

    public void afaAbort() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1000, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void afaRepeat(boolean bl, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1001, n2);
        dSIStream.addElement(bl);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgSetRouteGuidanceMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1002, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void afaSetMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1003, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void etcSetDemoMode(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1004, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void etcSetMetricSystem(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1005, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void etcSetDemoModeSpeed(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1006, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmLastDestinationsAdd(Location location, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1007, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'destination' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmLastDestinationsDeleteAll() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1008, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmLastDestinationsDelete(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1009, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmLastDestinationsGet(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1010, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmLastDestinationsReplace(long l, Location location, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1011, n);
        dSIStream.addElement(l);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'destination' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmRecentRoutesAdd(Route route, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1012, n);
        if (null == route) {
            throw new DSINonFatalException("failed calling request - parameter 'route' is null!");
        }
        RouteImpl routeImpl = new RouteImpl(route);
        dSIStream.addElement(routeImpl);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmRecentRoutesDeleteAll() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1013, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmRecentRoutesDelete(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1014, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmRecentRoutesGet(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1015, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void dmRecentRoutesReplace(long l, Route route, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1016, n);
        dSIStream.addElement(l);
        if (null == route) {
            throw new DSINonFatalException("failed calling request - parameter 'route' is null!");
        }
        RouteImpl routeImpl = new RouteImpl(route);
        dSIStream.addElement(routeImpl);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liGetState() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1017, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liRestoreState(LISpellerData lISpellerData) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1018, n);
        if (null == lISpellerData) {
            throw new DSINonFatalException("failed calling request - parameter 'spellerState' is null!");
        }
        LISpellerDataImpl lISpellerDataImpl = new LISpellerDataImpl(lISpellerData);
        dSIStream.addElement(lISpellerDataImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liSetCurrentLD(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1019, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'locDescID' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispAddCharacter(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1020, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispCancelSpeller() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1021, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispDeleteAllCharacters() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1022, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispRequestValueList(String string, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1023, n);
        dSIStream.addElement(string);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispSelectInput() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1024, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispSelectListItem(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1025, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispSetInput(String string, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1026, n);
        dSIStream.addElement(string);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void lispUndoCharacter() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1027, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liStartMultiCriteriaSpeller(int n, int n2, boolean bl, boolean bl2, boolean bl3) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1028, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(bl);
        dSIStream.addElement(bl2);
        dSIStream.addElement(bl3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liStartSpeller(int n, boolean bl, boolean bl2, boolean bl3) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1029, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(bl);
        dSIStream.addElement(bl2);
        dSIStream.addElement(bl3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgSetDefaultRouteOptions(RouteOptions routeOptions) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1030, n);
        if (null == routeOptions) {
            throw new DSINonFatalException("failed calling request - parameter 'routeOptions' is null!");
        }
        RouteOptionsImpl routeOptionsImpl = new RouteOptionsImpl(routeOptions);
        dSIStream.addElement(routeOptionsImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgSetRouteOptions(RouteOptions routeOptions) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1031, n);
        if (null == routeOptions) {
            throw new DSINonFatalException("failed calling request - parameter 'routeOptions' is null!");
        }
        RouteOptionsImpl routeOptionsImpl = new RouteOptionsImpl(routeOptions);
        dSIStream.addElement(routeOptionsImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgStartGuidanceRoute(Route route) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1032, n);
        if (null == route) {
            throw new DSINonFatalException("failed calling request - parameter 'route' is null!");
        }
        RouteImpl routeImpl = new RouteImpl(route);
        dSIStream.addElement(routeImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgStopGuidance() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1033, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgRestartGuidance() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1034, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgSetPosition(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1035, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'position' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liGetCurrentState() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1036, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void poiSetContext(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1037, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'poiLocation' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void poiStartSpellerAlongRoute(int n, long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1038, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(l2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void poiGetDetails(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1039, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void poiSelectSelectionCriteria(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1040, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void getDetailsForLD(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1041, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'location' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsFileFromDBIDGet(int n, String[] stringArray, String string, String string2, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1042, n3);
        dSIStream.addElement(n);
        if (null == stringArray) {
            stringArray = new String[]{};
        }
        dSIStream.addElement(stringArray);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsFileGet(int n, int n2, int n3, String string, String string2) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1043, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        dSIStream.addElement(n3);
        dSIStream.addElement(string);
        dSIStream.addElement(string2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsFileInfo(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1044, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsFileStatus() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1045, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsFileWait() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1046, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsSetPoiMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1047, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsSetDestination(int n, String string, int n2, String string2, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1048, n4);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        dSIStream.addElement(n2);
        dSIStream.addElement(string2);
        dSIStream.addElement(n3);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsSetPoiAttribute(int n, String string, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1049, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        dSIStream.addElement(s);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rrdStartCalculation(String string, long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1050, n);
        dSIStream.addElement(string);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rrdStopCalculation() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1051, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgDetourSet(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1052, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgDetourRemove() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1053, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liGetLocationDescriptionTransform(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1054, n);
        if (null == location) {
            throw new DSINonFatalException("failed calling request - parameter 'location' is null!");
        }
        LocationImpl locationImpl = new LocationImpl(location);
        dSIStream.addElement(locationImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rmMakeRoutePersistent(Route route) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1055, n);
        if (null == route) {
            throw new DSINonFatalException("failed calling request - parameter 'route' is null!");
        }
        RouteImpl routeImpl = new RouteImpl(route);
        dSIStream.addElement(routeImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsNaviInfo() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1056, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void poiSetSortOrder(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1057, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void poiSetSortOrder2(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1058, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rrdStartCalculationForValueList(LIValuelist lIValuelist) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1059, n);
        if (null == lIValuelist) {
            throw new DSINonFatalException("failed calling request - parameter 'liValueList' is null!");
        }
        LIValuelistImpl lIValuelistImpl = new LIValuelistImpl(lIValuelist);
        dSIStream.addElement(lIValuelistImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void audioTrigger() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1060, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgCalculateRoute(Route route, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1061, n2);
        if (null == route) {
            throw new DSINonFatalException("failed calling request - parameter 'route' is null!");
        }
        RouteImpl routeImpl = new RouteImpl(route);
        dSIStream.addElement(routeImpl);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rgStartGuidanceCalculatedRoute(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1062, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void liTryBestMatch(short s, ADBEntry aDBEntry, short s2) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1063, n);
        dSIStream.addElement(s);
        if (null == aDBEntry) {
            throw new DSINonFatalException("failed calling request - parameter 'adbEntry' is null!");
        }
        ADBEntryImpl aDBEntryImpl = new ADBEntryImpl(aDBEntry);
        dSIStream.addElement(aDBEntryImpl);
        dSIStream.addElement(s2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void etcGetCountryAbbreviation(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1064, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsPoiShortcutSet(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1065, n3);
        dSIStream.addElement(n);
        dSIStream.addElement(n2);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rrdStartCalculationForPosition(String[] stringArray) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1066, n);
        if (null == stringArray) {
            stringArray = new String[]{};
        }
        dSIStream.addElement(stringArray);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsAbort() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1067, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trStartTraceRecording(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1068, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trStopTraceRecording() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1069, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trStoreTrace(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1070, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trRenameTrace(long l, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1071, n);
        dSIStream.addElement(l);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trDeleteTrace(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1072, n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trDeleteAllTraces() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1073, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trStartGuidance(long l, RouteOptions routeOptions) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1074, n);
        dSIStream.addElement(l);
        if (null == routeOptions) {
            throw new DSINonFatalException("failed calling request - parameter 'routeOptions' is null!");
        }
        RouteOptionsImpl routeOptionsImpl = new RouteOptionsImpl(routeOptions);
        dSIStream.addElement(routeOptionsImpl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void trRestartGuidanceAfterReboot() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1075, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rmRouteAdd(int n, Route route, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1076, n2);
        dSIStream.addElement(n);
        if (null == route) {
            throw new DSINonFatalException("failed calling request - parameter 'route' is null!");
        }
        RouteImpl routeImpl = new RouteImpl(route);
        dSIStream.addElement(routeImpl);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rmRouteDelete(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1077, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rmRouteDeleteAll(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1078, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rmRouteGet(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1079, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void rmRouteRename(int n, long l, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1080, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(l);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsNaviDestinationDataTypeGet() throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1081, n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1082, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void createExportFile(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1083, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void importFile(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1084, n2);
        dSIStream.addElement(string);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void languageSpellableCharacters(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1085, n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableRgStreetList(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1086, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableRgDetailedStreetList(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1087, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void enableRgPoiInfo(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1088, n);
        dSIStream.addElement(bl);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsScriptFileGet(int n, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1089, n2);
        dSIStream.addElement(n);
        dSIStream.addElement(string);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public void sdsDestinationGet(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.generateHandle();
        DSIStream dSIStream = this.getStreamSend();
        dSIStream.init((short)11, this.getInstanceNumber(), (short)3, (short)1090, n2);
        dSIStream.addElement(n);
        this.sendStream(dSIStream, this.getChannelNumber());
    }

    public String getServiceAdapterVersion() {
        return "72.0G1.138.3";
    }

    public Class getServiceAdapterInterfaceClass() {
        return DSINavigation.class;
    }

    public void setNotification(DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, this.getAllAttributes(), DSINavigationListener.class.getName());
    }

    public void setNotification(short[] sArray, DSIListener dSIListener) throws DSIFatalException, DSINonFatalException {
        this.setNotification(dSIListener, sArray, DSINavigationListener.class.getName());
    }

    public short[] getAllAttributes() {
        if (null == this.attributes) {
            short[] sArray = new short[]{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59};
            this.attributes = sArray;
        }
        return this.attributes;
    }
}

