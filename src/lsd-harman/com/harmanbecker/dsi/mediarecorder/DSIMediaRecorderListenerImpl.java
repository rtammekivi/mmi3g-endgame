// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.mediarecorder;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.mediarecorder.FormatStatus;
import org.dsi.ifc.mediarecorder.DeletionStatus;
import org.dsi.ifc.mediarecorder.ImportStatus;
import org.dsi.ifc.mediarecorder.RecordingLength;
import org.dsi.ifc.mediarecorder.DatabaseSpace;
import org.dsi.ifc.mediarecorder.ListEntry;
import org.dsi.ifc.mediarecorder.MediaInfo;
import org.dsi.ifc.mediarecorder.DeviceInfo;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.mediarecorder.DSIMediaRecorderListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.mediarecorder.ACTIVE_MEDIAImpl;
import com.harmanbecker.dsi.mediarecorder.DatabaseSpaceImpl;
import com.harmanbecker.dsi.mediarecorder.DeletionStatusImpl;
import com.harmanbecker.dsi.mediarecorder.DeviceInfoImpl;
import com.harmanbecker.dsi.mediarecorder.FormatStatusImpl;
import com.harmanbecker.dsi.mediarecorder.ImportStatusImpl;
import com.harmanbecker.dsi.mediarecorder.ListEntryImpl;
import com.harmanbecker.dsi.mediarecorder.MediaInfoImpl;
import com.harmanbecker.dsi.mediarecorder.RecordingLengthImpl;

public class DSIMediaRecorderListenerImpl extends DSIListenerImpl
{
    public DSIMediaRecorderListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)28, 0);
    }
    
    public DSIMediaRecorderListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)28, n);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateSyncedFilesSinceActivation(elementLong, elementInt);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateBrowseMode(elementInt, elementInt2);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateDeviceList(array2, elementInt2);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateMediaList(array2, elementInt2);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateContentFilter(elementBoolean, elementInt);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        final ACTIVE_MEDIAImpl active_MEDIAImpl = new ACTIVE_MEDIAImpl();
        active_MEDIAImpl.decodePayload(dsiStream);
        final long deviceID = active_MEDIAImpl.deviceID;
        final long mediaID = active_MEDIAImpl.mediaID;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateActiveMedia(deviceID, mediaID, elementInt);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateBrowseFolder(array2, elementInt2);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateListSize(elementLong, elementInt);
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
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateImportProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImportProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateImportProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateImportProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateImportProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateImportProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateImportProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateDeletionProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDeletionProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateDeletionProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDeletionProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDeletionProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDeletionProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDeletionProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateFormatProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFormatProgress(...)");
        }
        long elementLong_;
        long elementLong = elementLong_ = dsiStream.getElementLong();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateFormatProgress(elementLong, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateFormatProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateFormatProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFormatProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateFormatProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateDatabaseSpace(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDatabaseSpace(...)");
        }
        final DatabaseSpaceImpl databaseSpaceImpl = new DatabaseSpaceImpl();
        databaseSpaceImpl.decodePayload(dsiStream);
        final DatabaseSpaceImpl databaseSpaceImpl2 = databaseSpaceImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateDatabaseSpace(databaseSpaceImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDatabaseSpace' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDatabaseSpace' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDatabaseSpace' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDatabaseSpace!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateImplicitCallName(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImplicitCallName(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateImplicitCallName(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateImplicitCallName' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateImplicitCallName' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateImplicitCallName' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateImplicitCallName!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateImplicitVMName(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImplicitVMName(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateImplicitVMName(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateImplicitVMName' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateImplicitVMName' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateImplicitVMName' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateImplicitVMName!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateRecordingLength(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateRecordingLength(...)");
        }
        final RecordingLengthImpl recordingLengthImpl = new RecordingLengthImpl();
        recordingLengthImpl.decodePayload(dsiStream);
        final RecordingLengthImpl recordingLengthImpl2 = recordingLengthImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateRecordingLength(recordingLengthImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateRecordingLength' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateRecordingLength' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateRecordingLength' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateRecordingLength!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateImportStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateImportStatus(...)");
        }
        final ImportStatusImpl importStatusImpl = new ImportStatusImpl();
        importStatusImpl.decodePayload(dsiStream);
        final ImportStatusImpl importStatusImpl2 = importStatusImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateImportStatus(importStatusImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateImportStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateImportStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateImportStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateImportStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateDeletionStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDeletionStatus(...)");
        }
        final DeletionStatusImpl deletionStatusImpl = new DeletionStatusImpl();
        deletionStatusImpl.decodePayload(dsiStream);
        final DeletionStatusImpl deletionStatusImpl2 = deletionStatusImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateDeletionStatus(deletionStatusImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDeletionStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDeletionStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDeletionStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDeletionStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void updateFormatStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFormatStatus(...)");
        }
        final FormatStatusImpl formatStatusImpl = new FormatStatusImpl();
        formatStatusImpl.decodePayload(dsiStream);
        final FormatStatusImpl formatStatusImpl2 = formatStatusImpl;
        final int elementInt = dsiStream.getElementInt();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsiMediaRecorderListener = (DSIMediaRecorderListener)iterator.next();
            try {
                if (null != dsiMediaRecorderListener && this.isSetNotification(dsiMediaRecorderListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.updateFormatStatus(formatStatusImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateFormatStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateFormatStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFormatStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateFormatStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSIMediaRecorderListener dsiMediaRecorderListener2 = dsiMediaRecorderListener;
                if (null != dsiMediaRecorderListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener2.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        for (int j = 0; j < super.listeners.size(); ++j) {
            try {
                dsiMediaRecorderListener = (DSIMediaRecorderListener)super.listeners.get(j);
                if (null != dsiMediaRecorderListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.responseList(array, elementInt2);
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
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
    
    public void selectionResult(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectionResult(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final long elementLong = dsiStream.getElementLong();
        final boolean elementBoolean = dsiStream.getElementBoolean();
        DSIMediaRecorderListener dsiMediaRecorderListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsiMediaRecorderListener = (DSIMediaRecorderListener)super.listeners.get(i);
                if (null != dsiMediaRecorderListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiMediaRecorderListener.selectionResult(elementInt, elementLong, elementBoolean);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectionResult' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectionResult' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectionResult' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectionResult!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSIMediaRecorderListener!", 0);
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
                    this.updateBrowseMode(dsiStream);
                    break;
                }
                case 3: {
                    this.updateDeviceList(dsiStream);
                    break;
                }
                case 4: {
                    this.updateMediaList(dsiStream);
                    break;
                }
                case 5: {
                    this.updateContentFilter(dsiStream);
                    break;
                }
                case 6: {
                    this.updateActiveMedia(dsiStream);
                    break;
                }
                case 7: {
                    this.updateBrowseFolder(dsiStream);
                    break;
                }
                case 8: {
                    this.updateListSize(dsiStream);
                    break;
                }
                case 9: {
                    this.updateImportProgress(dsiStream);
                    break;
                }
                case 10: {
                    this.updateDeletionProgress(dsiStream);
                    break;
                }
                case 11: {
                    this.updateFormatProgress(dsiStream);
                    break;
                }
                case 12: {
                    this.updateDatabaseSpace(dsiStream);
                    break;
                }
                case 13: {
                    this.updateImplicitCallName(dsiStream);
                    break;
                }
                case 14: {
                    this.updateImplicitVMName(dsiStream);
                    break;
                }
                case 15: {
                    this.updateRecordingLength(dsiStream);
                    break;
                }
                case 16: {
                    this.updateImportStatus(dsiStream);
                    break;
                }
                case 17: {
                    this.updateDeletionStatus(dsiStream);
                    break;
                }
                case 18: {
                    this.updateFormatStatus(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSIMediaRecorder listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.responseList(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.selectionResult(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSIMediaRecorder listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
