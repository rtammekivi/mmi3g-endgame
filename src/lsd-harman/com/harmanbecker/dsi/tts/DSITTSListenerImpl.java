/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.tts;

import com.harmanbecker.dsi.base.DSIListenerImpl;
import com.harmanbecker.dsi.base.DSIManager;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.tts.TTSInfoImpl;
import java.io.IOException;
import java.util.Iterator;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.tts.DSITTSListener;

public class DSITTSListenerImpl
extends DSIListenerImpl {
    public DSITTSListenerImpl(DSIManager dSIManager) {
        super(dSIManager, (short)26, 0);
    }

    public DSITTSListenerImpl(DSIManager dSIManager, int n) {
        super(dSIManager, (short)26, n);
    }

    public void addListener(DSIListener dSIListener) throws DSINonFatalException, ClassCastException {
        super.addListener(dSIListener);
    }

    public void updateAudioRequest(DSIStream dSIStream) throws IOException {
        if (this.isDebugLevel()) {
            this.DBG("calling updateAudioRequest(...)");
        }
        TTSInfoImpl tTSInfoImpl = new TTSInfoImpl();
        tTSInfoImpl.decodePayload(dSIStream);
        TTSInfoImpl tTSInfoImpl2 = tTSInfoImpl;
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateAudioRequest(tTSInfoImpl2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAudioRequest' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAudioRequest' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAudioRequest' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAudioRequest!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateLanguage(DSIStream dSIStream) throws IOException {
        String string;
        if (this.isDebugLevel()) {
            this.DBG("calling updateLanguage(...)");
        }
        String string2 = string = dSIStream.getElementString();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateLanguage(string2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateLanguage' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateLanguage' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateLanguage!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateVoice(DSIStream dSIStream) throws IOException {
        String string;
        if (this.isDebugLevel()) {
            this.DBG("calling updateVoice(...)");
        }
        String string2 = string = dSIStream.getElementString();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateVoice(string2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVoice' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVoice' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVoice' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVoice!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateVolume(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateVolume(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateVolume(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVolume' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVolume' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVolume' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVolume!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateSpeed(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateSpeed(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateSpeed(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateSpeed' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateSpeed' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateSpeed' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateSpeed!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updatePitch(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updatePitch(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updatePitch(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updatePitch' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updatePitch' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updatePitch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updatePitch!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateAvailableLanguages(DSIStream dSIStream) throws IOException {
        String[] stringArray;
        if (this.isDebugLevel()) {
            this.DBG("calling updateAvailableLanguages(...)");
        }
        String[] stringArray2 = stringArray = dSIStream.getElementStringArray();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateAvailableLanguages(stringArray2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateAvailableLanguages' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateAvailableLanguages' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateAvailableLanguages' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateAvailableLanguages!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateVoiceList(DSIStream dSIStream) throws IOException {
        String[] stringArray;
        if (this.isDebugLevel()) {
            this.DBG("calling updateVoiceList(...)");
        }
        String[] stringArray2 = stringArray = dSIStream.getElementStringArray();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateVoiceList(stringArray2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateVoiceList' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateVoiceList' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateVoiceList' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateVoiceList!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateMinVolume(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMinVolume(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateMinVolume(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMinVolume' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMinVolume' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMinVolume' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMinVolume!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateMaxVolume(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxVolume(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateMaxVolume(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMaxVolume' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMaxVolume' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxVolume' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMaxVolume!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateMinSpeed(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMinSpeed(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateMinSpeed(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMinSpeed' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMinSpeed' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMinSpeed' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMinSpeed!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateMaxSpeed(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxSpeed(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateMaxSpeed(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMaxSpeed' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMaxSpeed' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxSpeed' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMaxSpeed!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateMinPitch(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMinPitch(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateMinPitch(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMinPitch' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMinPitch' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMinPitch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMinPitch!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void updateMaxPitch(DSIStream dSIStream) throws IOException {
        long l;
        if (this.isDebugLevel()) {
            this.DBG("calling updateMaxPitch(...)");
        }
        long l2 = l = dSIStream.getElementLong();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        Iterator iterator = this.listenerPersistence.keySet().iterator();
        while (iterator.hasNext()) {
            dSITTSListener = (DSITTSListener)iterator.next();
            try {
                if (!(null == dSITTSListener || !this.isSetNotification(dSITTSListener, dSIStream.getSubType()))) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.updateMaxPitch(l2, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'updateMaxPitch' : " + String.valueOf(this.dt) + " msec");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'updateMaxPitch' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'updateMaxPitch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of updateMaxPitch!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSITTSListener dSITTSListener2 = dSITTSListener;
                if (null != dSITTSListener2) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener2.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " ms");
                        if (!(500L >= this.dt)) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            }
                            else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseSetRole(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetRole(...)");
        }
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseSetRole(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseSetRole' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseSetRole' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseSetRole' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseSetRole!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseAudioTrigger(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseAudioTrigger(...)");
        }
        short s = dSIStream.getElementShort();
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseAudioTrigger(s, n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseAudioTrigger' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseAudioTrigger' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseAudioTrigger' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseAudioTrigger!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseSetLanguage(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetLanguage(...)");
        }
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseSetLanguage(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseSetLanguage' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseSetLanguage' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseSetLanguage' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseSetLanguage!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseSetVoice(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetVoice(...)");
        }
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseSetVoice(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseSetVoice' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseSetVoice' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseSetVoice' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseSetVoice!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseSetVolume(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetVolume(...)");
        }
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseSetVolume(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseSetVolume' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseSetVolume' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseSetVolume' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseSetVolume!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseSetSpeed(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetSpeed(...)");
        }
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseSetSpeed(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseSetSpeed' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseSetSpeed' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseSetSpeed' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseSetSpeed!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void responseSetPitch(DSIStream dSIStream) throws IOException, DSINonFatalException, DSIFatalException {
        if (this.isDebugLevel()) {
            this.DBG("calling responseSetPitch(...)");
        }
        int n = dSIStream.getElementInt();
        DSITTSListener dSITTSListener = null;
        for (int i = 0; i < this.listeners.size(); ++i) {
            try {
                dSITTSListener = (DSITTSListener)this.listeners.get(i);
                if (null != dSITTSListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSITTSListener.responseSetPitch(n);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'responseSetPitch' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'responseSetPitch' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'responseSetPitch' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of responseSetPitch!", throwable);
                    }
                }
            }
            catch (ClassCastException classCastException) {
                DSIListener dSIListener = (DSIListener)this.listeners.get(i);
                if (null != dSIListener) {
                    try {
                        this.t1 = this.getTimeMSec();
                        dSIListener.asyncException(8101, "class cast exception in installed listeners of DSITTSListener!", 0);
                        this.dt = this.getDelayMSec(this.t1);
                        this.DBG("process duration of callback method 'asyncException' : " + String.valueOf(this.dt) + " msec");
                        if (500L < this.dt) {
                            if (1000L < this.dt) {
                                this.ERR("error : callback method 'asyncException(...)' needs more than 1 second!");
                            } else {
                                this.WARNING("warning : callback method 'asyncException(...)' needs more than 500 msec!");
                            }
                        }
                    }
                    catch (Throwable throwable) {
                        this.ERR("error in HMI listener implementation of asyncException!", throwable);
                    }
                }
            }
        }
    }

    public void processNotification(DSIStream dSIStream) throws IOException {
        if (null != dSIStream) {
            switch (dSIStream.getSubType()) {
                case 1: {
                    this.updateAudioRequest(dSIStream);
                    break;
                }
                case 2: {
                    this.updateLanguage(dSIStream);
                    break;
                }
                case 3: {
                    this.updateVoice(dSIStream);
                    break;
                }
                case 4: {
                    this.updateVolume(dSIStream);
                    break;
                }
                case 5: {
                    this.updateSpeed(dSIStream);
                    break;
                }
                case 6: {
                    this.updatePitch(dSIStream);
                    break;
                }
                case 7: {
                    this.updateAvailableLanguages(dSIStream);
                    break;
                }
                case 8: {
                    this.updateVoiceList(dSIStream);
                    break;
                }
                case 9: {
                    this.updateMinVolume(dSIStream);
                    break;
                }
                case 10: {
                    this.updateMaxVolume(dSIStream);
                    break;
                }
                case 11: {
                    this.updateMinSpeed(dSIStream);
                    break;
                }
                case 12: {
                    this.updateMaxSpeed(dSIStream);
                    break;
                }
                case 13: {
                    this.updateMinPitch(dSIStream);
                    break;
                }
                case 14: {
                    this.updateMaxPitch(dSIStream);
                    break;
                }
                default: {
                    this.ERR(8000, "DSITTS listener error : unhandled notification type " + String.valueOf(dSIStream.getSubType()));
                }
            }
        }
    }

    public void processResponse(DSIStream dSIStream) {
        if (null != dSIStream) {
            try {
                switch (dSIStream.getSubType()) {
                    case 2000: {
                        this.responseSetRole(dSIStream);
                        break;
                    }
                    case 2001: {
                        this.responseAudioTrigger(dSIStream);
                        break;
                    }
                    case 2002: {
                        this.responseSetLanguage(dSIStream);
                        break;
                    }
                    case 2003: {
                        this.responseSetVoice(dSIStream);
                        break;
                    }
                    case 2004: {
                        this.responseSetVolume(dSIStream);
                        break;
                    }
                    case 2005: {
                        this.responseSetSpeed(dSIStream);
                        break;
                    }
                    case 2006: {
                        this.responseSetPitch(dSIStream);
                        break;
                    }
                    default: {
                        this.ERR(8010, "DSITTS listener error : unhandled response type " + String.valueOf(dSIStream.getSubType()));
                        break;
                    }
                }
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.ERR(8011, dSINonFatalException.getMessage());
            }
            catch (DSIFatalException dSIFatalException) {
                this.ERR(8012, dSIFatalException.getMessage());
            }
            catch (IOException iOException) {
                this.ERR(8013, iOException.getMessage());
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

