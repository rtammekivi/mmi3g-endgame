/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIFatalException
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.base.DSINonFatalException
 *  org.dsi.ifc.media.DSIMedia
 *  org.dsi.ifc.media.ListEntry
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractBaseTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.DSIMediaListenerProxy;
import de.audi.tghu.dsitrace.IDSIListenerFacade;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_media;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.media.DSIMedia;
import org.dsi.ifc.media.ListEntry;

public final class DSIMediaProxy
extends AbstractBaseTraceProxy
implements DSIMedia {

    public DSIMediaProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.media.DSIMedia.class.getName());
    }

    protected IDSIListenerFacade yyGetListenerFacade(DSIListener dSIListener) {
        IDSIListenerFacade iDSIListenerFacade = this.yyRegistry.getListenerFacade(dSIListener, org.dsi.ifc.media.DSIMediaListener.class.getName());
        if (iDSIListenerFacade == null) {
            iDSIListenerFacade = new DSIMediaListenerProxy(this.yyRegistry, dSIListener, this.yyTraceMode);
            this.yyRegistry.registerListenerFacade(iDSIListenerFacade);
        }
        return iDSIListenerFacade;
    }

    public void setPlaybackMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setPlaybackMode");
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
        ((DSIMedia)this.yyDestService).setPlaybackMode(n);
    }

    public void setPreferredLanguage(String string) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setPreferredLanguage");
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
        ((DSIMedia)this.yyDestService).setPreferredLanguage(string);
    }

    public void setVideoNorm(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setVideoNorm");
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
        ((DSIMedia)this.yyDestService).setVideoNorm(n);
    }

    public void setRating(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setRating");
                if (n == 2) {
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
        ((DSIMedia)this.yyDestService).setRating(l, l2);
    }

    public void setParentalML(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setParentalML");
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
        ((DSIMedia)this.yyDestService).setParentalML(l);
    }

    public void requestFullyQualifiedName(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "requestFullyQualifiedName");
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
        ((DSIMedia)this.yyDestService).requestFullyQualifiedName(l);
    }

    public void grantTempPMLRequest() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "grantTempPMLRequest");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).grantTempPMLRequest();
    }

    public void denyTempPMLRequest() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "denyTempPMLRequest");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).denyTempPMLRequest();
    }

    public void enableContentFilter(boolean bl) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "enableContentFilter");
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
        ((DSIMedia)this.yyDestService).enableContentFilter(bl);
    }

    public void setBrowseMode(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setBrowseMode");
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
        ((DSIMedia)this.yyDestService).setBrowseMode(n);
    }

    public void setEntry(long l, int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setEntry");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).setEntry(l, n);
    }

    public void play() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "play");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).play();
    }

    public void resume() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "resume");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).resume();
    }

    public void pause() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "pause");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).pause();
    }

    public void stop() throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "stop");
                if (n == 2) {
                    // empty if block
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).stop();
    }

    public void seek(int n, int n2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "seek");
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
        ((DSIMedia)this.yyDestService).seek(n, n2);
    }

    public void skip(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "skip");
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
        ((DSIMedia)this.yyDestService).skip(n);
    }

    public void setActiveMedia(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setActiveMedia");
                if (n == 2) {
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
        ((DSIMedia)this.yyDestService).setActiveMedia(l, l2);
    }

    public void changeFolder(ListEntry[] listEntryArray) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "changeFolder");
                if (n == 2) {
                    buffer.append("|");
                    Transport_media.packListEntryArray(buffer, listEntryArray);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).changeFolder(listEntryArray);
    }

    public void loadDisc(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "loadDisc");
                if (n == 2) {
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
        ((DSIMedia)this.yyDestService).loadDisc(l, l2);
    }

    public void ejectDisc(long l, long l2) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "ejectDisc");
                if (n == 2) {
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
        ((DSIMedia)this.yyDestService).ejectDisc(l, l2);
    }

    public void requestList(long l, int n, int n2, long l2) throws DSINonFatalException, DSIFatalException {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "requestList");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packLong(buffer, l2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSIMedia)this.yyDestService).requestList(l, n, n2, l2);
    }

    public void executeMenuCmd(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "executeMenuCmd");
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
        ((DSIMedia)this.yyDestService).executeMenuCmd(n);
    }

    public void setVideoAngle(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setVideoAngle");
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
        ((DSIMedia)this.yyDestService).setVideoAngle(l);
    }

    public void setAudioStream(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setAudioStream");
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
        ((DSIMedia)this.yyDestService).setAudioStream(l);
    }

    public void setVideoFormat(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setVideoFormat");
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
        ((DSIMedia)this.yyDestService).setVideoFormat(n);
    }

    public void setSubtitleLanguage(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "setSubtitleLanguage");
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
        ((DSIMedia)this.yyDestService).setSubtitleLanguage(l);
    }

    public void requestDetailInfo(long l) throws DSINonFatalException, DSIFatalException {
        int n = this.yyTraceMode;
        if (n != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "requestDetailInfo");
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
        ((DSIMedia)this.yyDestService).requestDetailInfo(l);
    }

    public void requestResetFactorySettings(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "requestResetFactorySettings");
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
        ((DSIMedia)this.yyDestService).requestResetFactorySettings(n);
    }

    public void requestStillSkip(int n) throws DSINonFatalException, DSIFatalException {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "requestStillSkip");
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
        ((DSIMedia)this.yyDestService).requestStillSkip(n);
    }

}

