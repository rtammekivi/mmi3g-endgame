// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.media;

import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.media.AudioStream;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.Capabilities;
import org.dsi.ifc.media.MediaInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.PlaybackMode;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.media.DSIMediaListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.media.ActiveMediaImpl;
import com.harmanbecker.dsi.media.AudioStreamImpl;
import com.harmanbecker.dsi.media.CapabilitiesImpl;
import com.harmanbecker.dsi.media.DeviceInfoImpl;
import com.harmanbecker.dsi.media.EntryInfoImpl;
import com.harmanbecker.dsi.media.ListEntryImpl;
import com.harmanbecker.dsi.media.MediaInfoImpl;
import com.harmanbecker.dsi.media.PlaybackModeImpl;
import com.harmanbecker.dsi.media.PlaypositionImpl;

public class DSIMediaListenerImpl extends DSIListenerImpl
{
    public DSIMediaListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)55, 0);
    }
    
    public DSIMediaListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)55, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateSyncedFilesSinceActivation(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSyncedFilesSinceActivation(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateSyncedFilesSinceActivation(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSyncedFilesSinceActivation' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSyncedFilesSinceActivation' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSyncedFilesSinceActivation' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSyncedFilesSinceActivation!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateParentalML(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateParentalML(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateParentalML(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateParentalML' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateParentalML' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateParentalML' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateParentalML!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateVideoFormat(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateVideoFormat(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateVideoFormat(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateVideoFormat' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateVideoFormat' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVideoFormat' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateVideoFormat!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateVideoNorm(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateVideoNorm(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateVideoNorm(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateVideoNorm' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateVideoNorm' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVideoNorm' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateVideoNorm!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateCmdBlockingMask(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCmdBlockingMask(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateCmdBlockingMask(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCmdBlockingMask' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCmdBlockingMask' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCmdBlockingMask' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCmdBlockingMask!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updatePreferredLanguage(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePreferredLanguage(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updatePreferredLanguage(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePreferredLanguage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePreferredLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePreferredLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePreferredLanguage!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateNumVideoAngles(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateNumVideoAngles(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateNumVideoAngles(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateNumVideoAngles' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateNumVideoAngles' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateNumVideoAngles' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateNumVideoAngles!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updatePlaybackModeList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePlaybackModeList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final PlaybackModeImpl[] array = new PlaybackModeImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new PlaybackModeImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final PlaybackModeImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updatePlaybackModeList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePlaybackModeList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePlaybackModeList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePlaybackModeList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePlaybackModeList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updatePlaybackMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePlaybackMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updatePlaybackMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePlaybackMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePlaybackMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePlaybackMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePlaybackMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateBrowseMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowseMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateBrowseMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateBrowseMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateBrowseMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowseMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateBrowseMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateContentFilter(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateContentFilter(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateContentFilter(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateContentFilter' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateContentFilter' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateContentFilter' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateContentFilter!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateLoaderState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateLoaderState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateLoaderState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateLoaderState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateLoaderState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLoaderState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateLoaderState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updatePlaybackState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePlaybackState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updatePlaybackState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePlaybackState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePlaybackState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePlaybackState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePlaybackState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateActiveMedia(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveMedia(...)");
        }
        final ActiveMediaImpl activeMediaImpl = new ActiveMediaImpl();
        activeMediaImpl.decodePayload(dsiStream);
        final long deviceID = activeMediaImpl.deviceID;
        final long mediaID = activeMediaImpl.mediaID;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateActiveMedia(deviceID, mediaID, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveMedia' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveMedia' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveMedia' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveMedia!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updatePlaybackFolder(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePlaybackFolder(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updatePlaybackFolder(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePlaybackFolder' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePlaybackFolder' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePlaybackFolder' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePlaybackFolder!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateBrowseFolder(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateBrowseFolder(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ListEntryImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateBrowseFolder(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateBrowseFolder' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateBrowseFolder' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateBrowseFolder' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateBrowseFolder!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateMediaList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMediaList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final MediaInfoImpl[] array = new MediaInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new MediaInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final MediaInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateMediaList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMediaList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMediaList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMediaList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMediaList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateCapabilities(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateCapabilities(...)");
        }
        final CapabilitiesImpl capabilitiesImpl = new CapabilitiesImpl();
        capabilitiesImpl.decodePayload(dsiStream);
        final CapabilitiesImpl capabilitiesImpl2 = capabilitiesImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateCapabilities(capabilitiesImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateCapabilities' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateCapabilities' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateCapabilities' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateCapabilities!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateDeviceList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDeviceList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final DeviceInfoImpl[] array = new DeviceInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new DeviceInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final DeviceInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateDeviceList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDeviceList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDeviceList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDeviceList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDeviceList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updatePlayPosition(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePlayPosition(...)");
        }
        final PlaypositionImpl playpositionImpl = new PlaypositionImpl();
        playpositionImpl.decodePayload(dsiStream);
        final long entryID = playpositionImpl.entryID;
        final int timePosition = playpositionImpl.timePosition;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updatePlayPosition(entryID, timePosition, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePlayPosition' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePlayPosition' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePlayPosition' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePlayPosition!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateListSize(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateListSize(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateListSize(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateListSize' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateListSize' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateListSize' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateListSize!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateActiveVideoAngle(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveVideoAngle(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateActiveVideoAngle(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveVideoAngle' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveVideoAngle' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveVideoAngle' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveVideoAngle!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateAudioStreamList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAudioStreamList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final AudioStreamImpl[] array = new AudioStreamImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new AudioStreamImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final AudioStreamImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateAudioStreamList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAudioStreamList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAudioStreamList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAudioStreamList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAudioStreamList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateActiveAudioStream(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveAudioStream(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateActiveAudioStream(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveAudioStream' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveAudioStream' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveAudioStream' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveAudioStream!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateSubtitleList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSubtitleList(...)");
        }
        long[] elementLongArray_;
        long[] elementLongArray = elementLongArray_ = dsiStream.getElementLongArray();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateSubtitleList(elementLongArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSubtitleList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSubtitleList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSubtitleList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSubtitleList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void updateActiveSubtitle(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateActiveSubtitle(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaListener = (DSIMediaListener)iterator.next();
            try {
                if (null != dsiMediaListener && this.isSetNotification(dsiMediaListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.updateActiveSubtitle(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateActiveSubtitle' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateActiveSubtitle' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateActiveSubtitle' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateActiveSubtitle!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaListener dsiMediaListener2 = dsiMediaListener;
                if (null != dsiMediaListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseCmdBlocked(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseCmdBlocked(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseCmdBlocked(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseCmdBlocked' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseCmdBlocked' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseCmdBlocked' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseCmdBlocked!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseRating(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseRating(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final long elementLong2 = dsiStream.getElementLong();
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseRating(elementLong, elementLong2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseRating' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseRating' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseRating' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseRating!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseFullyQualifiedName(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseFullyQualifiedName(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        final String elementString = dsiStream.getElementString();
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseFullyQualifiedName(elementLong, elementString);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseFullyQualifiedName' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseFullyQualifiedName' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseFullyQualifiedName' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseFullyQualifiedName!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseTempPMLRequest(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseTempPMLRequest(...)");
        }
        final long elementLong = dsiStream.getElementLong();
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseTempPMLRequest(elementLong);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseTempPMLRequest' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseTempPMLRequest' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseTempPMLRequest' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseTempPMLRequest!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseList(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ListEntryImpl[] array = new ListEntryImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ListEntryImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final int elementInt2 = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(j);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseList(array, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseList!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(j);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseDetailInfo(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseDetailInfo(...)");
        }
        final EntryInfoImpl entryInfoImpl = new EntryInfoImpl();
        entryInfoImpl.decodePayload(dsiStream);
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseDetailInfo(entryInfoImpl);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseDetailInfo' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseDetailInfo' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseDetailInfo' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseDetailInfo!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseResetFactorySettings(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseResetFactorySettings(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseResetFactorySettings(elementInt, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseResetFactorySettings' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseResetFactorySettings' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseResetFactorySettings' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseResetFactorySettings!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
    
    public void responseDvdEvent(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseDvdEvent(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSIMediaListener dsiMediaListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaListener = (DSIMediaListener)super.listeners.get(i);
                if (null != dsiMediaListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaListener.responseDvdEvent(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'responseDvdEvent' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'responseDvdEvent' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'responseDvdEvent' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of responseDvdEvent!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaListener!", 0);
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
                    this.updateSyncedFilesSinceActivation(dsiStream);
                    break;
                }
                case 2: {
                    this.updateParentalML(dsiStream);
                    break;
                }
                case 3: {
                    this.updateVideoFormat(dsiStream);
                    break;
                }
                case 4: {
                    this.updateVideoNorm(dsiStream);
                    break;
                }
                case 5: {
                    this.updateCmdBlockingMask(dsiStream);
                    break;
                }
                case 6: {
                    this.updatePreferredLanguage(dsiStream);
                    break;
                }
                case 7: {
                    this.updateNumVideoAngles(dsiStream);
                    break;
                }
                case 8: {
                    this.updatePlaybackModeList(dsiStream);
                    break;
                }
                case 9: {
                    this.updatePlaybackMode(dsiStream);
                    break;
                }
                case 10: {
                    this.updateBrowseMode(dsiStream);
                    break;
                }
                case 11: {
                    this.updateContentFilter(dsiStream);
                    break;
                }
                case 12: {
                    this.updateLoaderState(dsiStream);
                    break;
                }
                case 13: {
                    this.updatePlaybackState(dsiStream);
                    break;
                }
                case 14: {
                    this.updateActiveMedia(dsiStream);
                    break;
                }
                case 15: {
                    this.updatePlaybackFolder(dsiStream);
                    break;
                }
                case 16: {
                    this.updateBrowseFolder(dsiStream);
                    break;
                }
                case 17: {
                    this.updateMediaList(dsiStream);
                    break;
                }
                case 18: {
                    this.updateCapabilities(dsiStream);
                    break;
                }
                case 19: {
                    this.updateDeviceList(dsiStream);
                    break;
                }
                case 20: {
                    this.updatePlayPosition(dsiStream);
                    break;
                }
                case 21: {
                    this.updateListSize(dsiStream);
                    break;
                }
                case 22: {
                    this.updateActiveVideoAngle(dsiStream);
                    break;
                }
                case 23: {
                    this.updateAudioStreamList(dsiStream);
                    break;
                }
                case 24: {
                    this.updateActiveAudioStream(dsiStream);
                    break;
                }
                case 25: {
                    this.updateSubtitleList(dsiStream);
                    break;
                }
                case 26: {
                    this.updateActiveSubtitle(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIMedia listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.responseCmdBlocked(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.responseRating(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.responseFullyQualifiedName(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.responseTempPMLRequest(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.responseList(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.responseDetailInfo(dsiStream);
                        break;
                    }
                    case 2006: {
                        this.responseResetFactorySettings(dsiStream);
                        break;
                    }
                    case 2007: {
                        this.responseDvdEvent(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIMedia listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
