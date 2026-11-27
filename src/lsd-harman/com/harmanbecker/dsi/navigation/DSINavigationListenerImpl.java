// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.navigation;

import org.dsi.ifc.navigation.TryBestMatchResultData;
import org.dsi.ifc.navigation.LIValuelist;
import org.dsi.ifc.navigation.LISpellerData;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.navigation.SegmentID;
import org.dsi.ifc.navigation.DistanceToNextManeuver;
import org.dsi.ifc.navigation.TurnListElement;
import org.dsi.ifc.navigation.NavRmRouteListArrayData;
import org.dsi.ifc.navigation.NavTraceListData;
import org.dsi.ifc.navigation.NavTraceMemoryUtilization;
import org.dsi.ifc.navigation.RgRouteCostChangeInformation;
import org.dsi.ifc.navigation.CalculatedRouteListElement;
import org.dsi.ifc.navigation.CPNavVersionInfo;
import org.dsi.ifc.navigation.Location;
import org.dsi.ifc.navigation.PosPosition;
import org.dsi.ifc.navigation.ManeuverElement;
import org.dsi.ifc.navigation.NavPoiInfo;
import org.dsi.ifc.navigation.NavRouteListData;
import org.dsi.ifc.navigation.NavLaneData;
import org.dsi.ifc.navigation.RouteOptions;
import org.dsi.ifc.navigation.Route;
import org.dsi.ifc.navigation.RRListElement;
import org.dsi.ifc.navigation.LDListElement;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.navigation.DSINavigationListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.navigation.CPNavVersionInfoImpl;
import com.harmanbecker.dsi.navigation.CalculatedRouteListElementImpl;
import com.harmanbecker.dsi.navigation.DistanceToNextManeuverImpl;
import com.harmanbecker.dsi.navigation.LDListElementImpl;
import com.harmanbecker.dsi.navigation.LISpellerDataImpl;
import com.harmanbecker.dsi.navigation.LIValuelistImpl;
import com.harmanbecker.dsi.navigation.LocationImpl;
import com.harmanbecker.dsi.navigation.ManeuverElementImpl;
import com.harmanbecker.dsi.navigation.NavLaneDataImpl;
import com.harmanbecker.dsi.navigation.NavPoiInfoImpl;
import com.harmanbecker.dsi.navigation.NavRmRouteListArrayDataImpl;
import com.harmanbecker.dsi.navigation.NavRouteListDataImpl;
import com.harmanbecker.dsi.navigation.NavTraceListDataImpl;
import com.harmanbecker.dsi.navigation.NavTraceMemoryUtilizationImpl;
import com.harmanbecker.dsi.navigation.PosPositionImpl;
import com.harmanbecker.dsi.navigation.RRListElementImpl;
import com.harmanbecker.dsi.navigation.RgRouteCostChangeInformationImpl;
import com.harmanbecker.dsi.navigation.RouteImpl;
import com.harmanbecker.dsi.navigation.RouteOptionsImpl;
import com.harmanbecker.dsi.navigation.SegmentIDImpl;
import com.harmanbecker.dsi.navigation.TryBestMatchResultDataImpl;
import com.harmanbecker.dsi.navigation.TurnListElementImpl;

public class DSINavigationListenerImpl extends DSIListenerImpl
{
    public DSINavigationListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)11, 0);
    }
    
    public DSINavigationListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)11, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateAfaMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAfaMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateAfaMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAfaMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAfaMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAfaMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAfaMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateAfaSpeaking(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAfaSpeaking(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateAfaSpeaking(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAfaSpeaking' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAfaSpeaking' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAfaSpeaking' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAfaSpeaking!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateDiskDatabaseAccess(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDiskDatabaseAccess(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateDiskDatabaseAccess(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDiskDatabaseAccess' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDiskDatabaseAccess' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDiskDatabaseAccess' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDiskDatabaseAccess!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcDemoModeState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcDemoModeState(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcDemoModeState(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcDemoModeState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcDemoModeState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcDemoModeState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcDemoModeState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcLanguage_LoadProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcLanguage_LoadProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcLanguage_LoadProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcLanguage_LoadProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcLanguage_LoadProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcLanguage_LoadProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcLanguage_LoadProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcLanguage_LoadStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcLanguage_LoadStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcLanguage_LoadStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcLanguage_LoadStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcLanguage_LoadStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcLanguage_LoadStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcLanguage_LoadStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcMetricSystem(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcMetricSystem(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcMetricSystem(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcMetricSystem' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcMetricSystem' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcMetricSystem' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcMetricSystem!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateDmLastDestinationsList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDmLastDestinationsList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final LDListElementImpl[] array = new LDListElementImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new LDListElementImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final LDListElementImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateDmLastDestinationsList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDmLastDestinationsList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDmLastDestinationsList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDmLastDestinationsList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDmLastDestinationsList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateDmRecentRoutesList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDmRecentRoutesList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final RRListElementImpl[] array = new RRListElementImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new RRListElementImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final RRListElementImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateDmRecentRoutesList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDmRecentRoutesList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDmRecentRoutesList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDmRecentRoutesList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDmRecentRoutesList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateLispIsSpellerActive(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLispIsSpellerActive(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateLispIsSpellerActive(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLispIsSpellerActive' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLispIsSpellerActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLispIsSpellerActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLispIsSpellerActive!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgActive(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgActive(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgActive(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgActive' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgActive!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgAirDistanceToNextDestination(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgAirDistanceToNextDestination(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgAirDistanceToNextDestination(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgAirDistanceToNextDestination' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgAirDistanceToNextDestination' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgAirDistanceToNextDestination' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgAirDistanceToNextDestination!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgCurrentRoute(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgCurrentRoute(...)");
        }
        final RouteImpl routeImpl = new RouteImpl();
        routeImpl.decodePayload(dsiStream);
        final RouteImpl routeImpl2 = routeImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgCurrentRoute(routeImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgCurrentRoute' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgCurrentRoute' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgCurrentRoute' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgCurrentRoute!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgCurrentRouteOptions(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgCurrentRouteOptions(...)");
        }
        final RouteOptionsImpl routeOptionsImpl = new RouteOptionsImpl();
        routeOptionsImpl.decodePayload(dsiStream);
        final RouteOptionsImpl routeOptionsImpl2 = routeOptionsImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgCurrentRouteOptions(routeOptionsImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgCurrentRouteOptions' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgCurrentRouteOptions' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgCurrentRouteOptions' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgCurrentRouteOptions!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgCurrentStreet(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgCurrentStreet(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgCurrentStreet(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgCurrentStreet' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgCurrentStreet' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgCurrentStreet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgCurrentStreet!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgDirectionToNextDestination(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgDirectionToNextDestination(...)");
        }
        short elementShort_;
        short elementShort = elementShort_ = dsiStream.getElementShort();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgDirectionToNextDestination(elementShort, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgDirectionToNextDestination' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgDirectionToNextDestination' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgDirectionToNextDestination' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgDirectionToNextDestination!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgDistanceToNextDestination(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgDistanceToNextDestination(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgDistanceToNextDestination(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgDistanceToNextDestination' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgDistanceToNextDestination' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgDistanceToNextDestination' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgDistanceToNextDestination!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgLaneRecommendation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgLaneRecommendation(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavLaneDataImpl[] array = new NavLaneDataImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavLaneDataImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavLaneDataImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgLaneRecommendation(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgLaneRecommendation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgLaneRecommendation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgLaneRecommendation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgLaneRecommendation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgStopped(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgStopped(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgStopped(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgStopped' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgStopped' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgStopped' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgStopped!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgTimeToNextDestination(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgTimeToNextDestination(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgTimeToNextDestination(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgTimeToNextDestination' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgTimeToNextDestination' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgTimeToNextDestination' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgTimeToNextDestination!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgTurnToStreet(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgTurnToStreet(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgTurnToStreet(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgTurnToStreet' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgTurnToStreet' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgTurnToStreet' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgTurnToStreet!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgUnfulfilledRouteOptions(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgUnfulfilledRouteOptions(...)");
        }
        final RouteOptionsImpl routeOptionsImpl = new RouteOptionsImpl();
        routeOptionsImpl.decodePayload(dsiStream);
        final RouteOptionsImpl routeOptionsImpl2 = routeOptionsImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgUnfulfilledRouteOptions(routeOptionsImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgUnfulfilledRouteOptions' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgUnfulfilledRouteOptions' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgUnfulfilledRouteOptions' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgUnfulfilledRouteOptions!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgDestinationInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgDestinationInfo(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavRouteListDataImpl[] array = new NavRouteListDataImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavRouteListDataImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavRouteListDataImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgDestinationInfo(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgDestinationInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgDestinationInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgDestinationInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgDestinationInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgStreetList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgStreetList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavRouteListDataImpl[] array = new NavRouteListDataImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavRouteListDataImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavRouteListDataImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgStreetList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgStreetList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgStreetList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgStreetList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgStreetList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgPoiInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgPoiInfo(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavPoiInfoImpl[] array = new NavPoiInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavPoiInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavPoiInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgPoiInfo(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgPoiInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgPoiInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgPoiInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgPoiInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgNextManeuver(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgNextManeuver(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ManeuverElementImpl[] array = new ManeuverElementImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ManeuverElementImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ManeuverElementImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgNextManeuver(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgNextManeuver' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgNextManeuver' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgNextManeuver' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgNextManeuver!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgBlockActive(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgBlockActive(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgBlockActive(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgBlockActive' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgBlockActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgBlockActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgBlockActive!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSoPosPosition(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoPosPosition(...)");
        }
        final PosPositionImpl posPositionImpl = new PosPositionImpl();
        posPositionImpl.decodePayload(dsiStream);
        final PosPositionImpl posPositionImpl2 = posPositionImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateSoPosPosition(posPositionImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSoPosPosition' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSoPosPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoPosPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSoPosPosition!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSoPosPositionDescription(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoPosPositionDescription(...)");
        }
        final LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dsiStream);
        final LocationImpl locationImpl2 = locationImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateSoPosPositionDescription(locationImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSoPosPositionDescription' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSoPosPositionDescription' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoPosPositionDescription' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSoPosPositionDescription!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSdsCallStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSdsCallStatus(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateSdsCallStatus(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSdsCallStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSdsCallStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSdsCallStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSdsCallStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRrdActive(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRrdActive(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRrdActive(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRrdActive' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRrdActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRrdActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRrdActive!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRrdCalculationInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRrdCalculationInfo(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRrdCalculationInfo(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRrdCalculationInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRrdCalculationInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRrdCalculationInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRrdCalculationInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSoHeight(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoHeight(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateSoHeight(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSoHeight' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSoHeight' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoHeight' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSoHeight!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcVersionInfo(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcVersionInfo(...)");
        }
        final CPNavVersionInfoImpl cpNavVersionInfoImpl = new CPNavVersionInfoImpl();
        cpNavVersionInfoImpl.decodePayload(dsiStream);
        final CPNavVersionInfoImpl cpNavVersionInfoImpl2 = cpNavVersionInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcVersionInfo(cpNavVersionInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcVersionInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcVersionInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcVersionInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcVersionInfo!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgiString(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgiString(...)");
        }
        short[] elementShortArray_;
        short[] elementShortArray = elementShortArray_ = dsiStream.getElementShortArray();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgiString(elementShortArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgiString' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgiString' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgiString' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgiString!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateAfaRequestAudio(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAfaRequestAudio(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateAfaRequestAudio(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAfaRequestAudio' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAfaRequestAudio' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAfaRequestAudio' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAfaRequestAudio!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgDetailedStreetList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgDetailedStreetList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavRouteListDataImpl[] array = new NavRouteListDataImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavRouteListDataImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavRouteListDataImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgDetailedStreetList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgDetailedStreetList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgDetailedStreetList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgDetailedStreetList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgDetailedStreetList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRmPersistentRoute(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRmPersistentRoute(...)");
        }
        final RouteImpl routeImpl = new RouteImpl();
        routeImpl.decodePayload(dsiStream);
        final RouteImpl routeImpl2 = routeImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRmPersistentRoute(routeImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRmPersistentRoute' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRmPersistentRoute' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRmPersistentRoute' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRmPersistentRoute!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgTimeAfaToDestination(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgTimeAfaToDestination(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgTimeAfaToDestination(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgTimeAfaToDestination' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgTimeAfaToDestination' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgTimeAfaToDestination' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgTimeAfaToDestination!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcSensorDataReplayRoute(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcSensorDataReplayRoute(...)");
        }
        final RouteImpl routeImpl = new RouteImpl();
        routeImpl.decodePayload(dsiStream);
        final RouteImpl routeImpl2 = routeImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcSensorDataReplayRoute(routeImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcSensorDataReplayRoute' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcSensorDataReplayRoute' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcSensorDataReplayRoute' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcSensorDataReplayRoute!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcSensorDataReplayGuidance(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcSensorDataReplayGuidance(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcSensorDataReplayGuidance(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcSensorDataReplayGuidance' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcSensorDataReplayGuidance' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcSensorDataReplayGuidance' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcSensorDataReplayGuidance!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgCalculatedRoutes(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgCalculatedRoutes(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CalculatedRouteListElementImpl[] array = new CalculatedRouteListElementImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CalculatedRouteListElementImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final CalculatedRouteListElementImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgCalculatedRoutes(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgCalculatedRoutes' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgCalculatedRoutes' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgCalculatedRoutes' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgCalculatedRoutes!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgRouteCostChangeInformation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgRouteCostChangeInformation(...)");
        }
        final RgRouteCostChangeInformationImpl rgRouteCostChangeInformationImpl = new RgRouteCostChangeInformationImpl();
        rgRouteCostChangeInformationImpl.decodePayload(dsiStream);
        final RgRouteCostChangeInformationImpl rgRouteCostChangeInformationImpl2 = rgRouteCostChangeInformationImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgRouteCostChangeInformation(rgRouteCostChangeInformationImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgRouteCostChangeInformation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgRouteCostChangeInformation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgRouteCostChangeInformation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgRouteCostChangeInformation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateSoPosPositionCountryAbbreviation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSoPosPositionCountryAbbreviation(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateSoPosPositionCountryAbbreviation(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSoPosPositionCountryAbbreviation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSoPosPositionCountryAbbreviation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSoPosPositionCountryAbbreviation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSoPosPositionCountryAbbreviation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateTrMemoryUtilization(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrMemoryUtilization(...)");
        }
        final NavTraceMemoryUtilizationImpl navTraceMemoryUtilizationImpl = new NavTraceMemoryUtilizationImpl();
        navTraceMemoryUtilizationImpl.decodePayload(dsiStream);
        final NavTraceMemoryUtilizationImpl navTraceMemoryUtilizationImpl2 = navTraceMemoryUtilizationImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateTrMemoryUtilization(navTraceMemoryUtilizationImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTrMemoryUtilization' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTrMemoryUtilization' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrMemoryUtilization' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTrMemoryUtilization!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateTrOperatingMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrOperatingMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateTrOperatingMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTrOperatingMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTrOperatingMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrOperatingMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTrOperatingMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateTrTraceList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTrTraceList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavTraceListDataImpl[] array = new NavTraceListDataImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavTraceListDataImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavTraceListDataImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateTrTraceList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTrTraceList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTrTraceList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTrTraceList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTrTraceList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRmRouteList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRmRouteList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final NavRmRouteListArrayDataImpl[] array = new NavRmRouteListArrayDataImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new NavRmRouteListArrayDataImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final NavRmRouteListArrayDataImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRmRouteList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRmRouteList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRmRouteList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRmRouteList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRmRouteList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgRouteCalculationState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgRouteCalculationState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgRouteCalculationState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgRouteCalculationState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgRouteCalculationState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgRouteCalculationState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgRouteCalculationState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateLiIsStreetNameFirstAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLiIsStreetNameFirstAvailable(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateLiIsStreetNameFirstAvailable(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLiIsStreetNameFirstAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLiIsStreetNameFirstAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLiIsStreetNameFirstAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLiIsStreetNameFirstAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateLiIsStreetNameInCityAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLiIsStreetNameInCityAvailable(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateLiIsStreetNameInCityAvailable(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLiIsStreetNameInCityAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLiIsStreetNameInCityAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLiIsStreetNameInCityAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLiIsStreetNameInCityAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateNavstateOfOperation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNavstateOfOperation(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateNavstateOfOperation(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNavstateOfOperation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNavstateOfOperation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNavstateOfOperation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNavstateOfOperation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateNavMedia(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNavMedia(...)");
        }
        String[] elementStringArray_;
        String[] elementStringArray = elementStringArray_ = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateNavMedia(elementStringArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNavMedia' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNavMedia' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNavMedia' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNavMedia!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateRgTurnList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRgTurnList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TurnListElementImpl[] array = new TurnListElementImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TurnListElementImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TurnListElementImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateRgTurnList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRgTurnList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRgTurnList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRgTurnList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRgTurnList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateAvailableLanguages(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailableLanguages(...)");
        }
        String[] elementStringArray_;
        String[] elementStringArray = elementStringArray_ = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateAvailableLanguages(elementStringArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAvailableLanguages' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAvailableLanguages' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailableLanguages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAvailableLanguages!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateLanguage(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLanguage(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateLanguage(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLanguage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLanguage!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateDistanceToNextManeuver(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDistanceToNextManeuver(...)");
        }
        final DistanceToNextManeuverImpl distanceToNextManeuverImpl = new DistanceToNextManeuverImpl();
        distanceToNextManeuverImpl.decodePayload(dsiStream);
        final DistanceToNextManeuverImpl distanceToNextManeuverImpl2 = distanceToNextManeuverImpl;
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateDistanceToNextManeuver(distanceToNextManeuverImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDistanceToNextManeuver' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDistanceToNextManeuver' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDistanceToNextManeuver' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDistanceToNextManeuver!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateEtcConfigBase(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEtcConfigBase(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateEtcConfigBase(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEtcConfigBase' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEtcConfigBase' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEtcConfigBase' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEtcConfigBase!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateCurrentSegmentIdList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrentSegmentIdList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final SegmentIDImpl[] array = new SegmentIDImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new SegmentIDImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final SegmentIDImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiNavigationListener = (DSINavigationListener)iterator.next();
            try {
                if (null != dsiNavigationListener && this.isSetNotification(dsiNavigationListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateCurrentSegmentIdList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCurrentSegmentIdList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCurrentSegmentIdList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrentSegmentIdList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCurrentSegmentIdList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSINavigationListener dsiNavigationListener2 = dsiNavigationListener;
                if (null != dsiNavigationListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener2.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " ms");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rgSetRouteGuidanceModeResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rgSetRouteGuidanceModeResult(...)");
        }
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rgSetRouteGuidanceModeResult();
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rgSetRouteGuidanceModeResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rgSetRouteGuidanceModeResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rgSetRouteGuidanceModeResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rgSetRouteGuidanceModeResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void dmLastDestinationsGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling dmLastDestinationsGetResult(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.dmLastDestinationsGetResult(elementLong, locationImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'dmLastDestinationsGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'dmLastDestinationsGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'dmLastDestinationsGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of dmLastDestinationsGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void dmRecentRoutesGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling dmRecentRoutesGetResult(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final RouteImpl routeImpl = new RouteImpl();
        routeImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.dmRecentRoutesGetResult(elementLong, routeImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'dmRecentRoutesGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'dmRecentRoutesGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'dmRecentRoutesGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of dmRecentRoutesGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void dmResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling dmResult(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.dmResult(elementLong, elementLong2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'dmResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'dmResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'dmResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of dmResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void liGetStateResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling liGetStateResult(...)");
        }
        final LISpellerDataImpl liSpellerDataImpl = new LISpellerDataImpl();
        liSpellerDataImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.liGetStateResult(liSpellerDataImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'liGetStateResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'liGetStateResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'liGetStateResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of liGetStateResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void liResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling liResult(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.liResult(elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'liResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'liResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'liResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of liResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void lispUpdateSpellerResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling lispUpdateSpellerResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        final boolean elementBoolean2 = dsiStream.getElementBoolean();
        final String elementString2 = dsiStream.getElementString();
        final int elementInt2 = dsiStream.getElementInt();
        final int elementInt3 = dsiStream.getElementInt();
        final boolean elementBoolean3 = dsiStream.getElementBoolean();
        final boolean elementBoolean4 = dsiStream.getElementBoolean();
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.lispUpdateSpellerResult(elementString, elementInt, elementBoolean, elementBoolean2, elementString2, elementInt2, elementInt3, elementBoolean3, elementBoolean4, elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'lispUpdateSpellerResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'lispUpdateSpellerResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'lispUpdateSpellerResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of lispUpdateSpellerResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void liCurrentState(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling liCurrentState(...)");
        }
        final boolean elementBoolean = dsiStream.getElementBoolean();
        final LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dsiStream);
        final boolean elementBoolean2 = dsiStream.getElementBoolean();
        final boolean elementBoolean3 = dsiStream.getElementBoolean();
        final boolean elementBoolean4 = dsiStream.getElementBoolean();
        final int[] elementIntArray = dsiStream.getElementIntArray();
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.liCurrentState(elementBoolean, locationImpl, elementBoolean2, elementBoolean3, elementBoolean4, elementIntArray, elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'liCurrentState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'liCurrentState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'liCurrentState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of liCurrentState!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void liValueList(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling liValueList(...)");
        }
        final LIValuelistImpl liValuelistImpl = new LIValuelistImpl();
        liValuelistImpl.decodePayload(dsiStream);
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.liValueList(liValuelistImpl, elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'liValueList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'liValueList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'liValueList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of liValueList!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void poiGetDetailsResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling poiGetDetailsResult(...)");
        }
        final LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.poiGetDetailsResult(locationImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'poiGetDetailsResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'poiGetDetailsResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'poiGetDetailsResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of poiGetDetailsResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void poiValueList(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling poiValueList(...)");
        }
        final LIValuelistImpl liValuelistImpl = new LIValuelistImpl();
        liValuelistImpl.decodePayload(dsiStream);
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.poiValueList(liValuelistImpl, elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'poiValueList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'poiValueList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'poiValueList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of poiValueList!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsFileFromDBIDGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsFileFromDBIDGetResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsFileFromDBIDGetResult(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsFileFromDBIDGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsFileFromDBIDGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsFileFromDBIDGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsFileFromDBIDGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsFileInfoResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsFileInfoResult(...)");
        }
        final String[] elementStringArray = dsiStream.getElementStringArray();
        final String[] elementStringArray2 = dsiStream.getElementStringArray();
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsFileInfoResult(elementStringArray, elementStringArray2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsFileInfoResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsFileInfoResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsFileInfoResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsFileInfoResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsFileStatusResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsFileStatusResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final int elementInt3 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsFileStatusResult(elementString, elementInt, elementInt2, elementInt3);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsFileStatusResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsFileStatusResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsFileStatusResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsFileStatusResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsSetPoiModeResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsSetPoiModeResult(...)");
        }
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsSetPoiModeResult();
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsSetPoiModeResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsSetPoiModeResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsSetPoiModeResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsSetPoiModeResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsSetDestinationResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsSetDestinationResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsSetDestinationResult(elementString, elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsSetDestinationResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsSetDestinationResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsSetDestinationResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsSetDestinationResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsSetPoiAttributeResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsSetPoiAttributeResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsSetPoiAttributeResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsSetPoiAttributeResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsSetPoiAttributeResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsSetPoiAttributeResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsSetPoiAttributeResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void soSatellites(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling soSatellites(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.soSatellites(elementLong, elementLong2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'soSatellites' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'soSatellites' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'soSatellites' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of soSatellites!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void liGetLocationDescriptionTransformResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling liGetLocationDescriptionTransformResult(...)");
        }
        final LocationImpl locationImpl = new LocationImpl();
        locationImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.liGetLocationDescriptionTransformResult(locationImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'liGetLocationDescriptionTransformResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'liGetLocationDescriptionTransformResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'liGetLocationDescriptionTransformResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of liGetLocationDescriptionTransformResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rmMakeRoutePersistentResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rmMakeRoutePersistentResult(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rmMakeRoutePersistentResult(elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rmMakeRoutePersistentResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rmMakeRoutePersistentResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rmMakeRoutePersistentResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rmMakeRoutePersistentResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void liTryBestMatchResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling liTryBestMatchResult(...)");
        }
        final short elementShort = dsiStream.getElementShort();
        final TryBestMatchResultDataImpl tryBestMatchResultDataImpl = new TryBestMatchResultDataImpl();
        tryBestMatchResultDataImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.liTryBestMatchResult(elementShort, tryBestMatchResultDataImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'liTryBestMatchResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'liTryBestMatchResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'liTryBestMatchResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of liTryBestMatchResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void etcGetCountryAbbreviationResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling etcGetCountryAbbreviationResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.etcGetCountryAbbreviationResult(elementString, elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'etcGetCountryAbbreviationResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'etcGetCountryAbbreviationResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'etcGetCountryAbbreviationResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of etcGetCountryAbbreviationResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsPoiShortcutSetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsPoiShortcutSetResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsPoiShortcutSetResult(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsPoiShortcutSetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsPoiShortcutSetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsPoiShortcutSetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsPoiShortcutSetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trStartTraceRecordingResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trStartTraceRecordingResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trStartTraceRecordingResult(elementInt, elementLong, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trStartTraceRecordingResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trStartTraceRecordingResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trStartTraceRecordingResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trStartTraceRecordingResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trStopTraceRecordingResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trStopTraceRecordingResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trStopTraceRecordingResult(elementInt, elementLong, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trStopTraceRecordingResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trStopTraceRecordingResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trStopTraceRecordingResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trStopTraceRecordingResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trStoreTraceResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trStoreTraceResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trStoreTraceResult(elementInt, elementLong, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trStoreTraceResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trStoreTraceResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trStoreTraceResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trStoreTraceResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trRenameTraceResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trRenameTraceResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trRenameTraceResult(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trRenameTraceResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trRenameTraceResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trRenameTraceResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trRenameTraceResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trDeleteTraceResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trDeleteTraceResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trDeleteTraceResult(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trDeleteTraceResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trDeleteTraceResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trDeleteTraceResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trDeleteTraceResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trDeleteAllTracesResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trDeleteAllTracesResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trDeleteAllTracesResult(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trDeleteAllTracesResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trDeleteAllTracesResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trDeleteAllTracesResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trDeleteAllTracesResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void trRestartGuidanceAfterRebootResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling trRestartGuidanceAfterRebootResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.trRestartGuidanceAfterRebootResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'trRestartGuidanceAfterRebootResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'trRestartGuidanceAfterRebootResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'trRestartGuidanceAfterRebootResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of trRestartGuidanceAfterRebootResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rmRouteAddResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rmRouteAddResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rmRouteAddResult(elementInt, elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rmRouteAddResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rmRouteAddResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rmRouteAddResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rmRouteAddResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rmRouteDeleteResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rmRouteDeleteResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rmRouteDeleteResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rmRouteDeleteResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rmRouteDeleteResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rmRouteDeleteResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rmRouteDeleteResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rmRouteDeleteAllResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rmRouteDeleteAllResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rmRouteDeleteAllResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rmRouteDeleteAllResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rmRouteDeleteAllResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rmRouteDeleteAllResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rmRouteDeleteAllResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rmRouteGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rmRouteGetResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final RouteImpl routeImpl = new RouteImpl();
        routeImpl.decodePayload(dsiStream);
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rmRouteGetResult(elementInt, routeImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rmRouteGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rmRouteGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rmRouteGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rmRouteGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rmRouteRenameResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rmRouteRenameResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rmRouteRenameResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rmRouteRenameResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rmRouteRenameResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rmRouteRenameResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rmRouteRenameResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsNaviDestinationDataTypeGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsNaviDestinationDataTypeGetResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsNaviDestinationDataTypeGetResult(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsNaviDestinationDataTypeGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsNaviDestinationDataTypeGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsNaviDestinationDataTypeGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsNaviDestinationDataTypeGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateCreateExportFile(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCreateExportFile(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateCreateExportFile(elementInt, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCreateExportFile' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCreateExportFile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCreateExportFile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCreateExportFile!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void updateImportFile(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImportFile(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.updateImportFile(elementInt, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateImportFile' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateImportFile' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateImportFile' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of updateImportFile!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void languageSpellableCharactersResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling languageSpellableCharactersResult(...)");
        }
        final String elementString = dsiStream.getElementString();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.languageSpellableCharactersResult(elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'languageSpellableCharactersResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'languageSpellableCharactersResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'languageSpellableCharactersResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of languageSpellableCharactersResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void rgNotPossible(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling rgNotPossible(...)");
        }
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.rgNotPossible();
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'rgNotPossible' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'rgNotPossible' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'rgNotPossible' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of rgNotPossible!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsScriptFileGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsScriptFileGetResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsScriptFileGetResult(elementInt, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsScriptFileGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsScriptFileGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsScriptFileGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsScriptFileGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void sdsDestinationGetResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling sdsDestinationGetResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        final String elementString = dsiStream.getElementString();
        final String elementString2 = dsiStream.getElementString();
        DSINavigationListener dsiNavigationListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiNavigationListener = (DSINavigationListener)super.listeners.get(i);
                if (null != dsiNavigationListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiNavigationListener.sdsDestinationGetResult(elementInt, elementInt2, elementString, elementString2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'sdsDestinationGetResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'sdsDestinationGetResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'sdsDestinationGetResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of sdsDestinationGetResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSINavigationListener!", 0);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t2) {
                        this.ERR("error in HMI listener implementation of asyncException!", t2);
                    }
                }
            }
        }
    }
    
    public void processNotification(final DSIStream dsiStream) throws IOException {
        if (null != dsiStream) {
            switch (dsiStream.getSubType()) {
                case 1: {
                    this.updateAfaMode(dsiStream);
                    break;
                }
                case 2: {
                    this.updateAfaSpeaking(dsiStream);
                    break;
                }
                case 3: {
                    this.updateDiskDatabaseAccess(dsiStream);
                    break;
                }
                case 4: {
                    this.updateEtcDemoModeState(dsiStream);
                    break;
                }
                case 5: {
                    this.updateEtcLanguage_LoadProgress(dsiStream);
                    break;
                }
                case 6: {
                    this.updateEtcLanguage_LoadStatus(dsiStream);
                    break;
                }
                case 7: {
                    this.updateEtcMetricSystem(dsiStream);
                    break;
                }
                case 8: {
                    this.updateDmLastDestinationsList(dsiStream);
                    break;
                }
                case 9: {
                    this.updateDmRecentRoutesList(dsiStream);
                    break;
                }
                case 10: {
                    this.updateLispIsSpellerActive(dsiStream);
                    break;
                }
                case 11: {
                    this.updateRgActive(dsiStream);
                    break;
                }
                case 12: {
                    this.updateRgAirDistanceToNextDestination(dsiStream);
                    break;
                }
                case 13: {
                    this.updateRgCurrentRoute(dsiStream);
                    break;
                }
                case 14: {
                    this.updateRgCurrentRouteOptions(dsiStream);
                    break;
                }
                case 15: {
                    this.updateRgCurrentStreet(dsiStream);
                    break;
                }
                case 16: {
                    this.updateRgDirectionToNextDestination(dsiStream);
                    break;
                }
                case 17: {
                    this.updateRgDistanceToNextDestination(dsiStream);
                    break;
                }
                case 18: {
                    this.updateRgLaneRecommendation(dsiStream);
                    break;
                }
                case 19: {
                    this.updateRgStopped(dsiStream);
                    break;
                }
                case 20: {
                    this.updateRgTimeToNextDestination(dsiStream);
                    break;
                }
                case 21: {
                    this.updateRgTurnToStreet(dsiStream);
                    break;
                }
                case 22: {
                    this.updateRgUnfulfilledRouteOptions(dsiStream);
                    break;
                }
                case 23: {
                    this.updateRgDestinationInfo(dsiStream);
                    break;
                }
                case 24: {
                    this.updateRgStreetList(dsiStream);
                    break;
                }
                case 25: {
                    this.updateRgPoiInfo(dsiStream);
                    break;
                }
                case 26: {
                    this.updateRgNextManeuver(dsiStream);
                    break;
                }
                case 27: {
                    this.updateRgBlockActive(dsiStream);
                    break;
                }
                case 28: {
                    this.updateSoPosPosition(dsiStream);
                    break;
                }
                case 29: {
                    this.updateSoPosPositionDescription(dsiStream);
                    break;
                }
                case 30: {
                    this.updateSdsCallStatus(dsiStream);
                    break;
                }
                case 31: {
                    this.updateRrdActive(dsiStream);
                    break;
                }
                case 32: {
                    this.updateRrdCalculationInfo(dsiStream);
                    break;
                }
                case 33: {
                    this.updateSoHeight(dsiStream);
                    break;
                }
                case 34: {
                    this.updateEtcVersionInfo(dsiStream);
                    break;
                }
                case 35: {
                    this.updateRgiString(dsiStream);
                    break;
                }
                case 36: {
                    this.updateAfaRequestAudio(dsiStream);
                    break;
                }
                case 37: {
                    this.updateRgDetailedStreetList(dsiStream);
                    break;
                }
                case 38: {
                    this.updateRmPersistentRoute(dsiStream);
                    break;
                }
                case 39: {
                    this.updateRgTimeAfaToDestination(dsiStream);
                    break;
                }
                case 40: {
                    this.updateEtcSensorDataReplayRoute(dsiStream);
                    break;
                }
                case 41: {
                    this.updateEtcSensorDataReplayGuidance(dsiStream);
                    break;
                }
                case 42: {
                    this.updateRgCalculatedRoutes(dsiStream);
                    break;
                }
                case 43: {
                    this.updateRgRouteCostChangeInformation(dsiStream);
                    break;
                }
                case 44: {
                    this.updateSoPosPositionCountryAbbreviation(dsiStream);
                    break;
                }
                case 45: {
                    this.updateTrMemoryUtilization(dsiStream);
                    break;
                }
                case 46: {
                    this.updateTrOperatingMode(dsiStream);
                    break;
                }
                case 47: {
                    this.updateTrTraceList(dsiStream);
                    break;
                }
                case 48: {
                    this.updateRmRouteList(dsiStream);
                    break;
                }
                case 49: {
                    this.updateRgRouteCalculationState(dsiStream);
                    break;
                }
                case 50: {
                    this.updateLiIsStreetNameFirstAvailable(dsiStream);
                    break;
                }
                case 51: {
                    this.updateLiIsStreetNameInCityAvailable(dsiStream);
                    break;
                }
                case 52: {
                    this.updateNavstateOfOperation(dsiStream);
                    break;
                }
                case 53: {
                    this.updateNavMedia(dsiStream);
                    break;
                }
                case 54: {
                    this.updateRgTurnList(dsiStream);
                    break;
                }
                case 55: {
                    this.updateAvailableLanguages(dsiStream);
                    break;
                }
                case 56: {
                    this.updateLanguage(dsiStream);
                    break;
                }
                case 57: {
                    this.updateDistanceToNextManeuver(dsiStream);
                    break;
                }
                case 58: {
                    this.updateEtcConfigBase(dsiStream);
                    break;
                }
                case 59: {
                    this.updateCurrentSegmentIdList(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSINavigation listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
                    break;
                }
            }
        }
    }
    
    public void processResponse(final DSIStream dsiStream) {
        if (null != dsiStream) {
            try {
                switch (dsiStream.getSubType()) {
                    case 2000: {
                        this.rgSetRouteGuidanceModeResult(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.dmLastDestinationsGetResult(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.dmRecentRoutesGetResult(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.dmResult(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.liGetStateResult(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.liResult(dsiStream);
                        break;
                    }
                    case 2006: {
                        this.lispUpdateSpellerResult(dsiStream);
                        break;
                    }
                    case 2007: {
                        this.liCurrentState(dsiStream);
                        break;
                    }
                    case 2008: {
                        this.liValueList(dsiStream);
                        break;
                    }
                    case 2009: {
                        this.poiGetDetailsResult(dsiStream);
                        break;
                    }
                    case 2010: {
                        this.poiValueList(dsiStream);
                        break;
                    }
                    case 2011: {
                        this.sdsFileFromDBIDGetResult(dsiStream);
                        break;
                    }
                    case 2012: {
                        this.sdsFileInfoResult(dsiStream);
                        break;
                    }
                    case 2013: {
                        this.sdsFileStatusResult(dsiStream);
                        break;
                    }
                    case 2014: {
                        this.sdsSetPoiModeResult(dsiStream);
                        break;
                    }
                    case 2015: {
                        this.sdsSetDestinationResult(dsiStream);
                        break;
                    }
                    case 2016: {
                        this.sdsSetPoiAttributeResult(dsiStream);
                        break;
                    }
                    case 2017: {
                        this.soSatellites(dsiStream);
                        break;
                    }
                    case 2018: {
                        this.liGetLocationDescriptionTransformResult(dsiStream);
                        break;
                    }
                    case 2019: {
                        this.rmMakeRoutePersistentResult(dsiStream);
                        break;
                    }
                    case 2020: {
                        this.liTryBestMatchResult(dsiStream);
                        break;
                    }
                    case 2021: {
                        this.etcGetCountryAbbreviationResult(dsiStream);
                        break;
                    }
                    case 2022: {
                        this.sdsPoiShortcutSetResult(dsiStream);
                        break;
                    }
                    case 2023: {
                        this.trStartTraceRecordingResult(dsiStream);
                        break;
                    }
                    case 2024: {
                        this.trStopTraceRecordingResult(dsiStream);
                        break;
                    }
                    case 2025: {
                        this.trStoreTraceResult(dsiStream);
                        break;
                    }
                    case 2026: {
                        this.trRenameTraceResult(dsiStream);
                        break;
                    }
                    case 2027: {
                        this.trDeleteTraceResult(dsiStream);
                        break;
                    }
                    case 2028: {
                        this.trDeleteAllTracesResult(dsiStream);
                        break;
                    }
                    case 2029: {
                        this.trRestartGuidanceAfterRebootResult(dsiStream);
                        break;
                    }
                    case 2030: {
                        this.rmRouteAddResult(dsiStream);
                        break;
                    }
                    case 2031: {
                        this.rmRouteDeleteResult(dsiStream);
                        break;
                    }
                    case 2032: {
                        this.rmRouteDeleteAllResult(dsiStream);
                        break;
                    }
                    case 2033: {
                        this.rmRouteGetResult(dsiStream);
                        break;
                    }
                    case 2034: {
                        this.rmRouteRenameResult(dsiStream);
                        break;
                    }
                    case 2035: {
                        this.sdsNaviDestinationDataTypeGetResult(dsiStream);
                        break;
                    }
                    case 2036: {
                        this.updateCreateExportFile(dsiStream);
                        break;
                    }
                    case 2037: {
                        this.updateImportFile(dsiStream);
                        break;
                    }
                    case 2038: {
                        this.languageSpellableCharactersResult(dsiStream);
                        break;
                    }
                    case 2039: {
                        this.rgNotPossible(dsiStream);
                        break;
                    }
                    case 2040: {
                        this.sdsScriptFileGetResult(dsiStream);
                        break;
                    }
                    case 2041: {
                        this.sdsDestinationGetResult(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSINavigation listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
                        break;
                    }
                }
            }
            catch (final DSINonFatalException ex) {
                this.ERR(8011, ex.getMessage());
            }
            catch (final DSIFatalException ex2) {
                this.ERR(8012, ex2.getMessage());
            }
            catch (final IOException ex3) {
                this.ERR(8013, ex3.getMessage());
            }
        }
    }
    
    public boolean processStream(DSIStream dSIStream) throws IOException {
        if (this.componentType != dSIStream.getComponentType()) {
            return false;
        }
        if (this.instance != dSIStream.getInstanceNumber()) {
            return false;
        }
        return super.processStream(dSIStream);
    }
}
