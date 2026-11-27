// 
// Decompiled by Procyon v0.6.0
// 

package com.harmanbecker.dsi.tvtuner;

import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.tvtuner.EWSInfo;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import org.dsi.ifc.tvtuner.ProgramInfo;
import org.dsi.ifc.tvtuner.ServiceInfo;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.tvtuner.DSITVTunerListener;
import com.harmanbecker.dsi.base.DSIStream;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.base.DSIListener;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.tvtuner.EPGFullInfoImpl;
import com.harmanbecker.dsi.tvtuner.EPGShortInfoImpl;
import com.harmanbecker.dsi.tvtuner.EWSInfoImpl;
import com.harmanbecker.dsi.tvtuner.ProgramInfoImpl;
import com.harmanbecker.dsi.tvtuner.ServiceInfoImpl;

public class DSITVTunerListenerImpl extends DSIListenerImpl
{
    public DSITVTunerListenerImpl(final DSIManager dsiManager) {
        super(dsiManager, (short)35, 0);
    }
    
    public DSITVTunerListenerImpl(final DSIManager dsiManager, final int n) {
        super(dsiManager, (short)35, n);
    }
    
    public void addListener(final DSIListener dsiListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dsiListener);
    }
    
    public void updateTunerState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTunerState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateTunerState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTunerState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTunerState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTunerState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTunerState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateServiceList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateServiceList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final ServiceInfoImpl[] array = new ServiceInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new ServiceInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final ServiceInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateServiceList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateServiceList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateServiceList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateServiceList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateServiceList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateSelectedService(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedService(...)");
        }
        final ProgramInfoImpl programInfoImpl = new ProgramInfoImpl();
        programInfoImpl.decodePayload(dsiStream);
        final ProgramInfoImpl programInfoImpl2 = programInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateSelectedService(programInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedService!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateSelectedSource(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateSelectedSource(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateSelectedSource(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateSelectedSource' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateSelectedSource' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSelectedSource' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateSelectedSource!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateTVNormArea(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTVNormArea(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateTVNormArea(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTVNormArea' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTVNormArea' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTVNormArea' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTVNormArea!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateAudioFormat(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAudioFormat(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateAudioFormat(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAudioFormat' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAudioFormat' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAudioFormat' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAudioFormat!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateVideoFormat(elementInt, elementInt2);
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
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateMuteState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateMuteState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateMuteState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateMuteState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateMuteState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMuteState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateMuteState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateTerminalMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTerminalMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateTerminalMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTerminalMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTerminalMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTerminalMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTerminalMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateScreenModeTT(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateScreenModeTT(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateScreenModeTT(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateScreenModeTT' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateScreenModeTT' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateScreenModeTT' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateScreenModeTT!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateKeyPanelState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateKeyPanelState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateKeyPanelState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateKeyPanelState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateKeyPanelState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateKeyPanelState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateKeyPanelState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateDiversityState(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateDiversityState(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateDiversityState(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateDiversityState' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateDiversityState' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateDiversityState' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateDiversityState!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateTVNormList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTVNormList(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateTVNormList(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTVNormList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTVNormList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTVNormList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTVNormList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateTVNormAreaSubList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTVNormAreaSubList(...)");
        }
        int[] elementIntArray_;
        int[] elementIntArray = elementIntArray_ = dsiStream.getElementIntArray();
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateTVNormAreaSubList(elementIntArray, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTVNormAreaSubList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTVNormAreaSubList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTVNormAreaSubList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTVNormAreaSubList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateAV1Norm(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAV1Norm(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateAV1Norm(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAV1Norm' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAV1Norm' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAV1Norm' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAV1Norm!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateAV2Norm(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAV2Norm(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateAV2Norm(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAV2Norm' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAV2Norm' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAV2Norm' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAV2Norm!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateEPGMode(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEPGMode(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateEPGMode(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEPGMode' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEPGMode' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEPGMode' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEPGMode!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateEPGListData(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEPGListData(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final EPGShortInfoImpl[] array = new EPGShortInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new EPGShortInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final EPGShortInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateEPGListData(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEPGListData' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEPGListData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEPGListData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEPGListData!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateEPGDetailData(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEPGDetailData(...)");
        }
        final EPGFullInfoImpl epgFullInfoImpl = new EPGFullInfoImpl();
        epgFullInfoImpl.decodePayload(dsiStream);
        final EPGFullInfoImpl epgFullInfoImpl2 = epgFullInfoImpl;
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateEPGDetailData(epgFullInfoImpl2, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEPGDetailData' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEPGDetailData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEPGDetailData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEPGDetailData!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateEPGProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEPGProgress(...)");
        }
        byte elementByte_;
        byte elementByte = elementByte_ = dsiStream.getElementByte();
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateEPGProgress(elementByte, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEPGProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEPGProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEPGProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEPGProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updatePresetKeyPanel(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updatePresetKeyPanel(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updatePresetKeyPanel(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updatePresetKeyPanel' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updatePresetKeyPanel' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePresetKeyPanel' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updatePresetKeyPanel!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateTypeDescr(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateTypeDescr(...)");
        }
        String elementString_;
        String elementString = elementString_ = dsiStream.getElementString();
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateTypeDescr(elementString, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateTypeDescr' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateTypeDescr' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateTypeDescr' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateTypeDescr!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateFBlockKey(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateFBlockKey(...)");
        }
        int elementInt_;
        int elementInt = elementInt_ = dsiStream.getElementInt();
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateFBlockKey(elementInt, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateFBlockKey' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateFBlockKey' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateFBlockKey' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateFBlockKey!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateEWSInfoList(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateEWSInfoList(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        final EWSInfoImpl[] array = new EWSInfoImpl[elementInt];
        if (null != array) {
            for (int i = 0; i < elementInt; ++i) {
                array[i] = new EWSInfoImpl();
                array[i].decodePayload(dsiStream);
            }
        }
        final EWSInfoImpl[] array2 = array;
        final int elementInt2 = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateEWSInfoList(array2, elementInt2);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateEWSInfoList' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateEWSInfoList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateEWSInfoList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateEWSInfoList!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateAutostoreRunning(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAutostoreRunning(...)");
        }
        boolean elementBoolean_;
        boolean elementBoolean = elementBoolean_ = dsiStream.getElementBoolean();
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateAutostoreRunning(elementBoolean, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAutostoreRunning' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAutostoreRunning' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAutostoreRunning' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAutostoreRunning!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void updateAutostoreProgress(final DSIStream dsiStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAutostoreProgress(...)");
        }
        byte elementByte_;
        byte elementByte = elementByte_ = dsiStream.getElementByte();
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        Iterator iterator = super.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dsitvTunerListener = (DSITVTunerListener)iterator.next();
            try {
                if (null != dsitvTunerListener && this.isSetNotification(dsitvTunerListener, dsiStream.getSubType())) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.updateAutostoreProgress(elementByte, elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'updateAutostoreProgress' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'updateAutostoreProgress' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAutostoreProgress' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable t) {
                        this.ERR("error in HMI listener implementation of updateAutostoreProgress!", t);
                    }
                }
            }
            catch (ClassCastException ex) {
                DSITVTunerListener dsitvTunerListener2 = dsitvTunerListener;
                if (null != dsitvTunerListener2) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener2.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void selectService(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectService(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitvTunerListener = (DSITVTunerListener)super.listeners.get(i);
                if (null != dsitvTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.selectService(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectService!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void selectNextService(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling selectNextService(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitvTunerListener = (DSITVTunerListener)super.listeners.get(i);
                if (null != dsitvTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.selectNextService(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'selectNextService' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'selectNextService' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'selectNextService' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of selectNextService!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void switchSource(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling switchSource(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitvTunerListener = (DSITVTunerListener)super.listeners.get(i);
                if (null != dsitvTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.switchSource(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'switchSource' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'switchSource' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'switchSource' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of switchSource!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void getEPGDetailData(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling getEPGDetailData(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitvTunerListener = (DSITVTunerListener)super.listeners.get(i);
                if (null != dsitvTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.getEPGDetailData(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'getEPGDetailData' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'getEPGDetailData' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'getEPGDetailData' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of getEPGDetailData!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void startAutostore(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling startAutostore(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitvTunerListener = (DSITVTunerListener)super.listeners.get(i);
                if (null != dsitvTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.startAutostore(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'startAutostore' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'startAutostore' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'startAutostore' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of startAutostore!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
    
    public void stopAutostore(final DSIStream dsiStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling stopAutostore(...)");
        }
        final int elementInt = dsiStream.getElementInt();
        DSITVTunerListener dsitvTunerListener = null;
        for (int i = 0; i < super.listeners.size(); ++i) {
            try {
                dsitvTunerListener = (DSITVTunerListener)super.listeners.get(i);
                if (null != dsitvTunerListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsitvTunerListener.stopAutostore(elementInt);
                        super.dt = this.getDelayMSec(super.t1);
                        this.DBG("process duration of callback method 'stopAutostore' : " + String.valueOf(super.dt) + " msec");
                        if (500L < super.dt) {
                            if (1000L < super.dt) {
                                this.ERR("error : callback method 'stopAutostore' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'stopAutostore' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (final Throwable t) {
                        this.ERR("error in HMI listener implementation of stopAutostore!", t);
                    }
                }
            }
            catch (final ClassCastException ex) {
                final DSIListener dsiListener = (DSIListener)super.listeners.get(i);
                if (null != dsiListener) {
                    try {
                        super.t1 = this.getTimeMSec();
                        dsiListener.asyncException(8101, "class cast exception in installed listeners of DSITVTunerListener!", 0);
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
                    this.updateTunerState(dsiStream);
                    break;
                }
                case 2: {
                    this.updateServiceList(dsiStream);
                    break;
                }
                case 3: {
                    this.updateSelectedService(dsiStream);
                    break;
                }
                case 4: {
                    this.updateSelectedSource(dsiStream);
                    break;
                }
                case 5: {
                    this.updateTVNormArea(dsiStream);
                    break;
                }
                case 6: {
                    this.updateAudioFormat(dsiStream);
                    break;
                }
                case 7: {
                    this.updateVideoFormat(dsiStream);
                    break;
                }
                case 8: {
                    this.updateMuteState(dsiStream);
                    break;
                }
                case 9: {
                    this.updateTerminalMode(dsiStream);
                    break;
                }
                case 10: {
                    this.updateScreenModeTT(dsiStream);
                    break;
                }
                case 11: {
                    this.updateKeyPanelState(dsiStream);
                    break;
                }
                case 12: {
                    this.updateDiversityState(dsiStream);
                    break;
                }
                case 13: {
                    this.updateTVNormList(dsiStream);
                    break;
                }
                case 14: {
                    this.updateTVNormAreaSubList(dsiStream);
                    break;
                }
                case 15: {
                    this.updateAV1Norm(dsiStream);
                    break;
                }
                case 16: {
                    this.updateAV2Norm(dsiStream);
                    break;
                }
                case 17: {
                    this.updateEPGMode(dsiStream);
                    break;
                }
                case 18: {
                    this.updateEPGListData(dsiStream);
                    break;
                }
                case 19: {
                    this.updateEPGDetailData(dsiStream);
                    break;
                }
                case 20: {
                    this.updateEPGProgress(dsiStream);
                    break;
                }
                case 21: {
                    this.updatePresetKeyPanel(dsiStream);
                    break;
                }
                case 22: {
                    this.updateTypeDescr(dsiStream);
                    break;
                }
                case 23: {
                    this.updateFBlockKey(dsiStream);
                    break;
                }
                case 24: {
                    this.updateEWSInfoList(dsiStream);
                    break;
                }
                case 25: {
                    this.updateAutostoreRunning(dsiStream);
                    break;
                }
                case 26: {
                    this.updateAutostoreProgress(dsiStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITVTuner listener error : unhandled notification type " + String.valueOf(dsiStream.getSubType()));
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
                        this.selectService(dsiStream);
                        break;
                    }
                    case 2001: {
                        this.selectNextService(dsiStream);
                        break;
                    }
                    case 2002: {
                        this.switchSource(dsiStream);
                        break;
                    }
                    case 2003: {
                        this.getEPGDetailData(dsiStream);
                        break;
                    }
                    case 2004: {
                        this.startAutostore(dsiStream);
                        break;
                    }
                    case 2005: {
                        this.stopAutostore(dsiStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSITVTuner listener error : unhandled response type " + String.valueOf(dsiStream.getSubType()));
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
