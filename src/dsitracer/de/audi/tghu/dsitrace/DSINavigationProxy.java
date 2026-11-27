/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.addressbook.ADBEntry
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.navigation.DSINavigation
 *  org.dsi.ifc.navigation.LISpellerData
 *  org.dsi.ifc.navigation.LIValuelist
 *  org.dsi.ifc.navigation.Location
 *  org.dsi.ifc.navigation.Route
 *  org.dsi.ifc.navigation.RouteOptions
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.DSINavigationListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_addressbook;
import de.audi.tghu.dsitrace.Transport_navigation;
import java.util.Dictionary;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.navigation.DSINavigation;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RouteOptions;

public final class DSINavigationProxy
extends AbstractBaseTraceProxy
implements DSINavigation {

    public DSINavigationProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.navigation.DSINavigation.class.getName());
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.navigation.DSINavigationListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSINavigationListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

    public void afaAbort() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "afaAbort");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).afaAbort();
    }

    public void afaRepeat(boolean bl, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "afaRepeat");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).afaRepeat(bl, n);
    }

    public void rgSetRouteGuidanceMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgSetRouteGuidanceMode");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgSetRouteGuidanceMode(n);
    }

    public void afaSetMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "afaSetMode");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).afaSetMode(n);
    }

    public void etcSetDemoMode(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "etcSetDemoMode");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).etcSetDemoMode(bl);
    }

    public void etcSetMetricSystem(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "etcSetMetricSystem");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).etcSetMetricSystem(n);
    }

    public void etcSetDemoModeSpeed(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "etcSetDemoModeSpeed");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).etcSetDemoModeSpeed(l);
    }

    public void dmLastDestinationsAdd(Location location, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmLastDestinationsAdd");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmLastDestinationsAdd(location, string);
    }

    public void dmLastDestinationsDeleteAll() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmLastDestinationsDeleteAll");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmLastDestinationsDeleteAll();
    }

    public void dmLastDestinationsDelete(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmLastDestinationsDelete");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmLastDestinationsDelete(l);
    }

    public void dmLastDestinationsGet(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmLastDestinationsGet");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmLastDestinationsGet(l);
    }

    public void dmLastDestinationsReplace(long l, Location location, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmLastDestinationsReplace");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmLastDestinationsReplace(l, location, string);
    }

    public void dmRecentRoutesAdd(Route route, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmRecentRoutesAdd");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmRecentRoutesAdd(route, string);
    }

    public void dmRecentRoutesDeleteAll() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmRecentRoutesDeleteAll");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmRecentRoutesDeleteAll();
    }

    public void dmRecentRoutesDelete(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmRecentRoutesDelete");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmRecentRoutesDelete(l);
    }

    public void dmRecentRoutesGet(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmRecentRoutesGet");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmRecentRoutesGet(l);
    }

    public void dmRecentRoutesReplace(long l, Route route, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "dmRecentRoutesReplace");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).dmRecentRoutesReplace(l, route, string);
    }

    public void liGetState() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liGetState");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liGetState();
    }

    public void liRestoreState(LISpellerData lISpellerData) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liRestoreState");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLISpellerData(buffer, lISpellerData);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liRestoreState(lISpellerData);
    }

    public void liSetCurrentLD(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liSetCurrentLD");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liSetCurrentLD(location);
    }

    public void lispAddCharacter(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispAddCharacter");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispAddCharacter(string);
    }

    public void lispCancelSpeller() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispCancelSpeller");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispCancelSpeller();
    }

    public void lispDeleteAllCharacters() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispDeleteAllCharacters");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispDeleteAllCharacters();
    }

    public void lispRequestValueList(String string, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispRequestValueList");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispRequestValueList(string, bl);
    }

    public void lispSelectInput() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispSelectInput");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispSelectInput();
    }

    public void lispSelectListItem(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispSelectListItem");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispSelectListItem(l);
    }

    public void lispSetInput(String string, boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispSetInput");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispSetInput(string, bl);
    }

    public void lispUndoCharacter() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "lispUndoCharacter");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).lispUndoCharacter();
    }

    public void liStartMultiCriteriaSpeller(int n, int n2, boolean bl, boolean bl2, boolean bl3) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liStartMultiCriteriaSpeller");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liStartMultiCriteriaSpeller(n, n2, bl, bl2, bl3);
    }

    public void liStartSpeller(int n, boolean bl, boolean bl2, boolean bl3) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liStartSpeller");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl2);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liStartSpeller(n, bl, bl2, bl3);
    }

    public void rgSetDefaultRouteOptions(RouteOptions routeOptions) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgSetDefaultRouteOptions");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packRouteOptions(buffer, routeOptions);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgSetDefaultRouteOptions(routeOptions);
    }

    public void rgSetRouteOptions(RouteOptions routeOptions) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgSetRouteOptions");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packRouteOptions(buffer, routeOptions);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgSetRouteOptions(routeOptions);
    }

    public void rgStartGuidanceRoute(Route route) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgStartGuidanceRoute");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgStartGuidanceRoute(route);
    }

    public void rgStopGuidance() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgStopGuidance");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgStopGuidance();
    }

    public void rgRestartGuidance() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgRestartGuidance");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgRestartGuidance();
    }

    public void rgSetPosition(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgSetPosition");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgSetPosition(location);
    }

    public void liGetCurrentState() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liGetCurrentState");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liGetCurrentState();
    }

    public void poiSetContext(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiSetContext");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).poiSetContext(location);
    }

    public void poiStartSpellerAlongRoute(int n, long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiStartSpellerAlongRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).poiStartSpellerAlongRoute(n, l, l2);
    }

    public void poiGetDetails(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiGetDetails");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).poiGetDetails(l);
    }

    public void poiSelectSelectionCriteria(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiSelectSelectionCriteria");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).poiSelectSelectionCriteria(l);
    }

    public void getDetailsForLD(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "getDetailsForLD");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).getDetailsForLD(location);
    }

    public void sdsFileFromDBIDGet(int n, String[] stringArray, String string, String string2, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileFromDBIDGet");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsFileFromDBIDGet(n, stringArray, string, string2, n2);
    }

    public void sdsFileGet(int n, int n2, int n3, String string, String string2) throws DSINonFatalException, DSIFatalException {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileGet");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsFileGet(n, n2, n3, string, string2);
    }

    public void sdsFileInfo(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileInfo");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsFileInfo(n, n2);
    }

    public void sdsFileStatus() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileStatus");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsFileStatus();
    }

    public void sdsFileWait() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsFileWait");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsFileWait();
    }

    public void sdsSetPoiMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsSetPoiMode");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsSetPoiMode(n);
    }

    public void sdsSetDestination(int n, String string, int n2, String string2, int n3) throws DSINonFatalException, DSIFatalException {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsSetDestination");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsSetDestination(n, string, n2, string2, n3);
    }

    public void sdsSetPoiAttribute(int n, String string, short s) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsSetPoiAttribute");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsSetPoiAttribute(n, string, s);
    }

    public void rrdStartCalculation(String string, long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rrdStartCalculation");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rrdStartCalculation(string, l);
    }

    public void rrdStopCalculation() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rrdStopCalculation");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rrdStopCalculation();
    }

    public void rgDetourSet(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgDetourSet");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgDetourSet(l);
    }

    public void rgDetourRemove() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgDetourRemove");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgDetourRemove();
    }

    public void liGetLocationDescriptionTransform(Location location) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liGetLocationDescriptionTransform");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLocation(buffer, location);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liGetLocationDescriptionTransform(location);
    }

    public void rmMakeRoutePersistent(Route route) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmMakeRoutePersistent");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rmMakeRoutePersistent(route);
    }

    public void sdsNaviInfo() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsNaviInfo");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsNaviInfo();
    }

    public void poiSetSortOrder(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiSetSortOrder");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).poiSetSortOrder(bl);
    }

    public void poiSetSortOrder2(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "poiSetSortOrder2");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).poiSetSortOrder2(n);
    }

    public void rrdStartCalculationForValueList(LIValuelist lIValuelist) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rrdStartCalculationForValueList");
                if (n == 2) {
                    buffer.append("|");
                    Transport_navigation.packLIValuelist(buffer, lIValuelist);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rrdStartCalculationForValueList(lIValuelist);
    }

    public void audioTrigger() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "audioTrigger");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).audioTrigger();
    }

    public void rgCalculateRoute(Route route, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgCalculateRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgCalculateRoute(route, n);
    }

    public void rgStartGuidanceCalculatedRoute(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rgStartGuidanceCalculatedRoute");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rgStartGuidanceCalculatedRoute(n);
    }

    public void liTryBestMatch(short s, ADBEntry aDBEntry, short s2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "liTryBestMatch");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    Transport_addressbook.packADBEntry(buffer, aDBEntry);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).liTryBestMatch(s, aDBEntry, s2);
    }

    public void etcGetCountryAbbreviation(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "etcGetCountryAbbreviation");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).etcGetCountryAbbreviation(string);
    }

    public void sdsPoiShortcutSet(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsPoiShortcutSet");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsPoiShortcutSet(n, n2);
    }

    public void rrdStartCalculationForPosition(String[] stringArray) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rrdStartCalculationForPosition");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packStringArray(buffer, stringArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rrdStartCalculationForPosition(stringArray);
    }

    public void sdsAbort() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsAbort");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsAbort();
    }

    public void trStartTraceRecording(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStartTraceRecording");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trStartTraceRecording(n);
    }

    public void trStopTraceRecording() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStopTraceRecording");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trStopTraceRecording();
    }

    public void trStoreTrace(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStoreTrace");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trStoreTrace(string);
    }

    public void trRenameTrace(long l, String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trRenameTrace");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trRenameTrace(l, string);
    }

    public void trDeleteTrace(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trDeleteTrace");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trDeleteTrace(l);
    }

    public void trDeleteAllTraces() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trDeleteAllTraces");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trDeleteAllTraces();
    }

    public void trStartGuidance(long l, RouteOptions routeOptions) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trStartGuidance");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    Transport_navigation.packRouteOptions(buffer, routeOptions);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trStartGuidance(l, routeOptions);
    }

    public void trRestartGuidanceAfterReboot() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "trRestartGuidanceAfterReboot");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).trRestartGuidanceAfterReboot();
    }

    public void rmRouteAdd(int n, Route route, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteAdd");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_navigation.packRoute(buffer, route);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rmRouteAdd(n, route, string);
    }

    public void rmRouteDelete(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteDelete");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rmRouteDelete(n, l);
    }

    public void rmRouteDeleteAll(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteDeleteAll");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rmRouteDeleteAll(n);
    }

    public void rmRouteGet(int n, long l) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteGet");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rmRouteGet(n, l);
    }

    public void rmRouteRename(int n, long l, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "rmRouteRename");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).rmRouteRename(n, l, string);
    }

    public void sdsNaviDestinationDataTypeGet() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsNaviDestinationDataTypeGet");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsNaviDestinationDataTypeGet();
    }

    public void setLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setLanguage");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).setLanguage(string);
    }

    public void createExportFile(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "createExportFile");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).createExportFile(string, n);
    }

    public void importFile(String string, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "importFile");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).importFile(string, n);
    }

    public void languageSpellableCharacters(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "languageSpellableCharacters");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).languageSpellableCharacters(string);
    }

    public void enableRgStreetList(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "enableRgStreetList");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).enableRgStreetList(bl);
    }

    public void enableRgDetailedStreetList(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "enableRgDetailedStreetList");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).enableRgDetailedStreetList(bl);
    }

    public void enableRgPoiInfo(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "enableRgPoiInfo");
                if (n == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).enableRgPoiInfo(bl);
    }

    public void sdsScriptFileGet(int n, String string) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsScriptFileGet");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packString(buffer, string);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsScriptFileGet(n, string);
    }

    public void sdsDestinationGet(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "sdsDestinationGet");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSINavigation)this.yyDestService).sdsDestinationGet(n);
    }

}

