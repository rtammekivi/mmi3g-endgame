// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.timtuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.timtuner.TIMRecordingSettings;
import org.dsi.ifc.timtuner.TIMMemoUsage;
import org.dsi.ifc.timtuner.TIMStatus;
import org.dsi.ifc.timtuner.TIMTimer;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.timtuner.TIMMessage;
import org.dsi.ifc.timtuner.DSITIMTunerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.timtuner.TIMMemoUsageImpl;
import com.harmanbecker.dsi.timtuner.TIMMessageImpl;
import com.harmanbecker.dsi.timtuner.TIMRecordingSettingsImpl;
import com.harmanbecker.dsi.timtuner.TIMStatusImpl;
import com.harmanbecker.dsi.timtuner.TIMTimerImpl;

public class DSITIMTunerListenerImpl extends DSIListenerImpl
{
    public DSITIMTunerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)22, 0);
    }
    
    public DSITIMTunerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)22, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateTIMMessageList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTIMMessageList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TIMMessageImpl[] array = new TIMMessageImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TIMMessageImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TIMMessageImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitimTunerListener = (DSITIMTunerListener)iterator.next();
            try {
                if (null != dsitimTunerListener && this.isSetNotification(dsitimTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.updateTIMMessageList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTIMMessageList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTIMMessageList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTIMMessageList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTIMMessageList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITIMTunerListener dsitimTunerListener2 = dsitimTunerListener;
                if (null != dsitimTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
    
    public void updateTIMTimerList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTIMTimerList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final TIMTimerImpl[] array = new TIMTimerImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new TIMTimerImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final TIMTimerImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitimTunerListener = (DSITIMTunerListener)iterator.next();
            try {
                if (null != dsitimTunerListener && this.isSetNotification(dsitimTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.updateTIMTimerList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTIMTimerList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTIMTimerList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTIMTimerList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTIMTimerList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITIMTunerListener dsitimTunerListener2 = dsitimTunerListener;
                if (null != dsitimTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
    
    public void updateTIMStatus(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTIMStatus(...)");
        }
        final TIMStatusImpl timStatusImpl = new TIMStatusImpl();
        timStatusImpl.decodePayload(dsiStream);
        final TIMStatusImpl timStatusImpl2 = timStatusImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitimTunerListener = (DSITIMTunerListener)iterator.next();
            try {
                if (null != dsitimTunerListener && this.isSetNotification(dsitimTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.updateTIMStatus(timStatusImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTIMStatus' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTIMStatus' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTIMStatus' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTIMStatus!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITIMTunerListener dsitimTunerListener2 = dsitimTunerListener;
                if (null != dsitimTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
    
    public void updateTIMMemoUsage(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTIMMemoUsage(...)");
        }
        final TIMMemoUsageImpl timMemoUsageImpl = new TIMMemoUsageImpl();
        timMemoUsageImpl.decodePayload(dsiStream);
        final TIMMemoUsageImpl timMemoUsageImpl2 = timMemoUsageImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitimTunerListener = (DSITIMTunerListener)iterator.next();
            try {
                if (null != dsitimTunerListener && this.isSetNotification(dsitimTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.updateTIMMemoUsage(timMemoUsageImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTIMMemoUsage' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTIMMemoUsage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTIMMemoUsage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTIMMemoUsage!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITIMTunerListener dsitimTunerListener2 = dsitimTunerListener;
                if (null != dsitimTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
    
    public void updateTIMAvailable(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTIMAvailable(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitimTunerListener = (DSITIMTunerListener)iterator.next();
            try {
                if (null != dsitimTunerListener && this.isSetNotification(dsitimTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.updateTIMAvailable(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTIMAvailable' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTIMAvailable' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTIMAvailable' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTIMAvailable!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITIMTunerListener dsitimTunerListener2 = dsitimTunerListener;
                if (null != dsitimTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
    
    public void updateTIMRecordingSettings(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTIMRecordingSettings(...)");
        }
        final TIMRecordingSettingsImpl timRecordingSettingsImpl = new TIMRecordingSettingsImpl();
        timRecordingSettingsImpl.decodePayload(dsiStream);
        final TIMRecordingSettingsImpl timRecordingSettingsImpl2 = timRecordingSettingsImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitimTunerListener = (DSITIMTunerListener)iterator.next();
            try {
                if (null != dsitimTunerListener && this.isSetNotification(dsitimTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.updateTIMRecordingSettings(timRecordingSettingsImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTIMRecordingSettings' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTIMRecordingSettings' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTIMRecordingSettings' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTIMRecordingSettings!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITIMTunerListener dsitimTunerListener2 = dsitimTunerListener;
                if (null != dsitimTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
    
    public void playback(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling playback(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITIMTunerListener dsitimTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitimTunerListener = (DSITIMTunerListener)super.listeners.get(i);
                if (null != dsitimTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitimTunerListener.playback(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'playback' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'playback' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'playback' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of playback!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITIMTunerListener!", 0);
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
                    this.updateTIMMessageList(dsiStream);
                    break;
                }
                case 2: {
                    this.updateTIMTimerList(dsiStream);
                    break;
                }
                case 3: {
                    this.updateTIMStatus(dsiStream);
                    break;
                }
                case 4: {
                    this.updateTIMMemoUsage(dsiStream);
                    break;
                }
                case 5: {
                    this.updateTIMAvailable(dsiStream);
                    break;
                }
                case 6: {
                    this.updateTIMRecordingSettings(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITIMTuner listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.playback(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSITIMTuner listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
