// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.mapviewer;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.mapviewer.ViewPort;
import org.dsi.ifc.mapviewer.CPAvailableRoute;
import org.dsi.ifc.mapviewer.CPPosInfo;
import org.dsi.ifc.mapviewer.RouteBrowserInfo;
import org.dsi.ifc.mapviewer.PoiTypeVisibility;
import org.dsi.ifc.mapviewer.CPPoint;
import org.dsi.ifc.mapviewer.CPNavLocationWgs84;
import org.dsi.ifc.mapviewer.CPRect;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.mapviewer.DSIMapViewerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.mapviewer.CPAvailableRouteImpl;
import com.harmanbecker.dsi.mapviewer.CPNavLocationWgs84Impl;
import com.harmanbecker.dsi.mapviewer.CPPointImpl;
import com.harmanbecker.dsi.mapviewer.CPPosInfoImpl;
import com.harmanbecker.dsi.mapviewer.CPRectImpl;
import com.harmanbecker.dsi.mapviewer.PoiTypeVisibilityImpl;
import com.harmanbecker.dsi.mapviewer.RouteBrowserInfoImpl;
import com.harmanbecker.dsi.mapviewer.ViewPortImpl;

public class DSIMapViewerListenerImpl extends DSIListenerImpl
{
    public DSIMapViewerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)17, 0);
    }
    
    public DSIMapViewerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)17, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateReady(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateReady(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateReady(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateReady' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateReady' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateReady' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateReady!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateCurrentViewIndex(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrentViewIndex(...)");
        }
        short elementShort_;
        short elementShort = elementShort_ = dsiStream.getElementShort();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateCurrentViewIndex(elementShort, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCurrentViewIndex' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCurrentViewIndex' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrentViewIndex' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCurrentViewIndex!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateCurrentViewType(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCurrentViewType(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateCurrentViewType(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCurrentViewType' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCurrentViewType' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCurrentViewType' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCurrentViewType!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateDayNightView(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDayNightView(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateDayNightView(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDayNightView' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDayNightView' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDayNightView' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDayNightView!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateViewConfiguredList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewConfiguredList(...)");
        }
        short[] elementShortArray_;
        short[] elementShortArray = elementShortArray_ = dsiStream.getElementShortArray();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateViewConfiguredList(elementShortArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewConfiguredList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewConfiguredList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewConfiguredList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewConfiguredList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateViewScreenViewPort(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewScreenViewPort(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CPRectImpl[] array = new CPRectImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CPRectImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final CPRectImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateViewScreenViewPort(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewScreenViewPort' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewScreenViewPort' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewScreenViewPort' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewScreenViewPort!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateViewVisible(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewVisible(...)");
        }
        boolean[] elementBooleanArray_;
        boolean[] elementBooleanArray = elementBooleanArray_ = dsiStream.getElementBooleanArray();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateViewVisible(elementBooleanArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewVisible' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewVisible' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewVisible' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewVisible!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateViewFreeze(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewFreeze(...)");
        }
        boolean[] elementBooleanArray_;
        boolean[] elementBooleanArray = elementBooleanArray_ = dsiStream.getElementBooleanArray();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateViewFreeze(elementBooleanArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewFreeze' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewFreeze' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewFreeze' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewFreeze!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateZoomLevel(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateZoomLevel(...)");
        }
        float elementFloat_;
        float elementFloat = elementFloat_ = dsiStream.getElementFloat();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateZoomLevel(elementFloat, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateZoomLevel' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateZoomLevel' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateZoomLevel' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateZoomLevel!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateZoomList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateZoomList(...)");
        }
        float[] elementFloatArray_;
        float[] elementFloatArray = elementFloatArray_ = dsiStream.getElementFloatArray();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateZoomList(elementFloatArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateZoomList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateZoomList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateZoomList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateZoomList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateZoomListIndex(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateZoomListIndex(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateZoomListIndex(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateZoomListIndex' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateZoomListIndex' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateZoomListIndex' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateZoomListIndex!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateMapRotation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMapRotation(...)");
        }
        short elementShort_;
        short elementShort = elementShort_ = dsiStream.getElementShort();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateMapRotation(elementShort, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMapRotation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMapRotation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMapRotation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMapRotation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateMapPosition(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMapPosition(...)");
        }
        final CPNavLocationWgs84Impl cpNavLocationWgs84Impl = new CPNavLocationWgs84Impl();
        cpNavLocationWgs84Impl.decodePayload(dsiStream);
        final CPNavLocationWgs84Impl cpNavLocationWgs84Impl2 = cpNavLocationWgs84Impl;
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateMapPosition(cpNavLocationWgs84Impl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMapPosition' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMapPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMapPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMapPosition!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateMapOrientation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMapOrientation(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateMapOrientation(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMapOrientation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMapOrientation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMapOrientation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMapOrientation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateCarPosition(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCarPosition(...)");
        }
        final CPPointImpl cpPointImpl = new CPPointImpl();
        cpPointImpl.decodePayload(dsiStream);
        final CPPointImpl cpPointImpl2 = cpPointImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateCarPosition(cpPointImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCarPosition' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCarPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCarPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCarPosition!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateTmcVisible(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTmcVisible(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateTmcVisible(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTmcVisible' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTmcVisible' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTmcVisible' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTmcVisible!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updatePoiVisible(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePoiVisible(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final PoiTypeVisibilityImpl[] array = new PoiTypeVisibilityImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new PoiTypeVisibilityImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final PoiTypeVisibilityImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updatePoiVisible(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePoiVisible' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePoiVisible' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePoiVisible' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePoiVisible!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateAutoZoomEnabled(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAutoZoomEnabled(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateAutoZoomEnabled(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAutoZoomEnabled' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAutoZoomEnabled' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAutoZoomEnabled' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAutoZoomEnabled!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateManoeuvreZoomEnabled(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateManoeuvreZoomEnabled(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateManoeuvreZoomEnabled(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateManoeuvreZoomEnabled' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateManoeuvreZoomEnabled' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateManoeuvreZoomEnabled' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateManoeuvreZoomEnabled!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateZoomEngineState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateZoomEngineState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateZoomEngineState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateZoomEngineState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateZoomEngineState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateZoomEngineState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateZoomEngineState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateRecommendedZoom(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRecommendedZoom(...)");
        }
        float elementFloat_;
        float elementFloat = elementFloat_ = dsiStream.getElementFloat();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateRecommendedZoom(elementFloat, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRecommendedZoom' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRecommendedZoom' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRecommendedZoom' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRecommendedZoom!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateManoeuvreViewsAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateManoeuvreViewsAvailable(...)");
        }
        short[] elementShortArray_;
        short[] elementShortArray = elementShortArray_ = dsiStream.getElementShortArray();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateManoeuvreViewsAvailable(elementShortArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateManoeuvreViewsAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateManoeuvreViewsAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateManoeuvreViewsAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateManoeuvreViewsAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateManoeuvreViewActive(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateManoeuvreViewActive(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateManoeuvreViewActive(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateManoeuvreViewActive' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateManoeuvreViewActive' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateManoeuvreViewActive' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateManoeuvreViewActive!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateType3D(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateType3D(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateType3D(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateType3D' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateType3D' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateType3D' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateType3D!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateRBInfoOfSelectedSegments(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRBInfoOfSelectedSegments(...)");
        }
        final RouteBrowserInfoImpl routeBrowserInfoImpl = new RouteBrowserInfoImpl();
        routeBrowserInfoImpl.decodePayload(dsiStream);
        final RouteBrowserInfoImpl routeBrowserInfoImpl2 = routeBrowserInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateRBInfoOfSelectedSegments(routeBrowserInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRBInfoOfSelectedSegments' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRBInfoOfSelectedSegments' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRBInfoOfSelectedSegments' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRBInfoOfSelectedSegments!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateMapMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMapMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateMapMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMapMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMapMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMapMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMapMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateSelectedPoi(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedPoi(...)");
        }
        final CPPosInfoImpl cpPosInfoImpl = new CPPosInfoImpl();
        cpPosInfoImpl.decodePayload(dsiStream);
        final CPPosInfoImpl cpPosInfoImpl2 = cpPosInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateSelectedPoi(cpPosInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedPoi' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedPoi' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedPoi' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedPoi!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateSpeedAndFlowVisible(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSpeedAndFlowVisible(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateSpeedAndFlowVisible(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSpeedAndFlowVisible' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSpeedAndFlowVisible' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSpeedAndFlowVisible' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSpeedAndFlowVisible!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateAvailableRoutes(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailableRoutes(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CPAvailableRouteImpl[] array = new CPAvailableRouteImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CPAvailableRouteImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final CPAvailableRouteImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateAvailableRoutes(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAvailableRoutes' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAvailableRoutes' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailableRoutes' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAvailableRoutes!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void updateViewPort(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateViewPort(...)");
        }
        final ViewPortImpl viewPortImpl = new ViewPortImpl();
        viewPortImpl.decodePayload(dsiStream);
        final ViewPortImpl viewPortImpl2 = viewPortImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMapViewerListener dsiMapViewerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMapViewerListener = (DSIMapViewerListener)iterator.next();
            try {
                if (null != dsiMapViewerListener && this.isSetNotification(dsiMapViewerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.updateViewPort(viewPortImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateViewPort' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateViewPort' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateViewPort' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateViewPort!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMapViewerListener dsiMapViewerListener2 = dsiMapViewerListener;
                if (null != dsiMapViewerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener2.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void getNumberOfPOIs(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getNumberOfPOIs(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        DSIMapViewerListener dsiMapViewerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMapViewerListener = (DSIMapViewerListener)super.listeners.get(i);
                if (null != dsiMapViewerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.getNumberOfPOIs(elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getNumberOfPOIs' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getNumberOfPOIs' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getNumberOfPOIs' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getNumberOfPOIs!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void unpackPOIContainerResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling unpackPOIContainerResult(...)");
        }
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIMapViewerListener dsiMapViewerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMapViewerListener = (DSIMapViewerListener)super.listeners.get(i);
                if (null != dsiMapViewerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.unpackPOIContainerResult(elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'unpackPOIContainerResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'unpackPOIContainerResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'unpackPOIContainerResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of unpackPOIContainerResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void configureFlags(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling configureFlags(...)");
        }
        final long[] elementLongArray = dsiStream.getElementLongArray();
        DSIMapViewerListener dsiMapViewerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMapViewerListener = (DSIMapViewerListener)super.listeners.get(i);
                if (null != dsiMapViewerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.configureFlags(elementLongArray);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'configureFlags' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'configureFlags' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'configureFlags' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of configureFlags!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void showLandmark(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling showLandmark(...)");
        }
        final float elementFloat = dsiStream.getElementFloat();
        DSIMapViewerListener dsiMapViewerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMapViewerListener = (DSIMapViewerListener)super.listeners.get(i);
                if (null != dsiMapViewerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.showLandmark(elementFloat);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'showLandmark' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'showLandmark' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'showLandmark' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of showLandmark!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
    
    public void getInfoForPosition(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getInfoForPosition(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final CPPosInfoImpl[] array = new CPPosInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new CPPosInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        DSIMapViewerListener dsiMapViewerListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiMapViewerListener = (DSIMapViewerListener)super.listeners.get(j);
                if (null != dsiMapViewerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMapViewerListener.getInfoForPosition(array);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getInfoForPosition' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getInfoForPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getInfoForPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getInfoForPosition!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMapViewerListener!", 0);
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
                    this.updateReady(dsiStream);
                    break;
                }
                case 2: {
                    this.updateCurrentViewIndex(dsiStream);
                    break;
                }
                case 3: {
                    this.updateCurrentViewType(dsiStream);
                    break;
                }
                case 4: {
                    this.updateDayNightView(dsiStream);
                    break;
                }
                case 5: {
                    this.updateViewConfiguredList(dsiStream);
                    break;
                }
                case 6: {
                    this.updateViewScreenViewPort(dsiStream);
                    break;
                }
                case 7: {
                    this.updateViewVisible(dsiStream);
                    break;
                }
                case 8: {
                    this.updateViewFreeze(dsiStream);
                    break;
                }
                case 9: {
                    this.updateZoomLevel(dsiStream);
                    break;
                }
                case 10: {
                    this.updateZoomList(dsiStream);
                    break;
                }
                case 11: {
                    this.updateZoomListIndex(dsiStream);
                    break;
                }
                case 12: {
                    this.updateMapRotation(dsiStream);
                    break;
                }
                case 13: {
                    this.updateMapPosition(dsiStream);
                    break;
                }
                case 14: {
                    this.updateMapOrientation(dsiStream);
                    break;
                }
                case 15: {
                    this.updateCarPosition(dsiStream);
                    break;
                }
                case 16: {
                    this.updateTmcVisible(dsiStream);
                    break;
                }
                case 17: {
                    this.updatePoiVisible(dsiStream);
                    break;
                }
                case 18: {
                    this.updateAutoZoomEnabled(dsiStream);
                    break;
                }
                case 19: {
                    this.updateManoeuvreZoomEnabled(dsiStream);
                    break;
                }
                case 20: {
                    this.updateZoomEngineState(dsiStream);
                    break;
                }
                case 21: {
                    this.updateRecommendedZoom(dsiStream);
                    break;
                }
                case 22: {
                    this.updateManoeuvreViewsAvailable(dsiStream);
                    break;
                }
                case 23: {
                    this.updateManoeuvreViewActive(dsiStream);
                    break;
                }
                case 24: {
                    this.updateType3D(dsiStream);
                    break;
                }
                case 25: {
                    this.updateRBInfoOfSelectedSegments(dsiStream);
                    break;
                }
                case 26: {
                    this.updateMapMode(dsiStream);
                    break;
                }
                case 27: {
                    this.updateSelectedPoi(dsiStream);
                    break;
                }
                case 28: {
                    this.updateSpeedAndFlowVisible(dsiStream);
                    break;
                }
                case 29: {
                    this.updateAvailableRoutes(dsiStream);
                    break;
                }
                case 30: {
                    this.updateViewPort(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIMapViewer listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.getNumberOfPOIs(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.unpackPOIContainerResult(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.configureFlags(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.showLandmark(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.getInfoForPosition(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIMapViewer listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
