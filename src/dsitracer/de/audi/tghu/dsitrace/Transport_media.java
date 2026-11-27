/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.media.ActiveMedia
 *  org.dsi.ifc.media.AudioStream
 *  org.dsi.ifc.media.Capabilities
 *  org.dsi.ifc.media.DeviceInfo
 *  org.dsi.ifc.media.EntryInfo
 *  org.dsi.ifc.media.ListEntry
 *  org.dsi.ifc.media.MediaInfo
 *  org.dsi.ifc.media.PlaybackMode
 *  org.dsi.ifc.media.Playposition
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.media.ActiveMedia;
import org.dsi.ifc.media.AudioStream;
import org.dsi.ifc.media.Capabilities;
import org.dsi.ifc.media.DeviceInfo;
import org.dsi.ifc.media.EntryInfo;
import org.dsi.ifc.media.ListEntry;
import org.dsi.ifc.media.MediaInfo;
import org.dsi.ifc.media.PlaybackMode;
import org.dsi.ifc.media.Playposition;

public final class Transport_media
extends TransportUtils {

    public static void packActiveMedia(Buffer buffer, ActiveMedia activeMedia) {
        if (activeMedia == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.ActiveMedia.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(activeMedia.deviceID));
        buffer.append(":");
        buffer.append(Long.toString(activeMedia.mediaID));
        buffer.append("}");
    }

    public static void packActiveMediaArray(Buffer buffer, ActiveMedia[] activeMediaArray) {
        if (activeMediaArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.ActiveMedia.class.getName());
        buffer.append("[]");
        for (int i = 0; i < activeMediaArray.length; ++i) {
            buffer.append(":");
            Transport_media.packActiveMedia(buffer, activeMediaArray[i]);
        }
        buffer.append("}");
    }

    public static void packAudioStream(Buffer buffer, AudioStream audioStream) {
        if (audioStream == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.AudioStream.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(audioStream.languageCode));
        buffer.append(":");
        buffer.append(Integer.toString(audioStream.numChannels));
        buffer.append(":");
        buffer.append(Integer.toString(audioStream.audioCoding));
        buffer.append(":");
        buffer.append(Integer.toString(audioStream.samplingRate));
        buffer.append(":");
        buffer.append(Integer.toString(audioStream.audioLanguageExtension));
        buffer.append("}");
    }

    public static void packAudioStreamArray(Buffer buffer, AudioStream[] audioStreamArray) {
        if (audioStreamArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.AudioStream.class.getName());
        buffer.append("[]");
        for (int i = 0; i < audioStreamArray.length; ++i) {
            buffer.append(":");
            Transport_media.packAudioStream(buffer, audioStreamArray[i]);
        }
        buffer.append("}");
    }

    public static void packCapabilities(Buffer buffer, Capabilities capabilities) {
        if (capabilities == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.Capabilities.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.skipFwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.skipBwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.browseWhilePlay));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.fastFwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.fastBwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.sloMoFwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.sloMoBwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.stillFwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.stillBwd));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.play));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.resume));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.pause));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.stop));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.setEntry));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.setTimePos));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.playbackModes));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.detailInfos));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(capabilities.listHandling));
        buffer.append("}");
    }

    public static void packCapabilitiesArray(Buffer buffer, Capabilities[] capabilitiesArray) {
        if (capabilitiesArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.Capabilities.class.getName());
        buffer.append("[]");
        for (int i = 0; i < capabilitiesArray.length; ++i) {
            buffer.append(":");
            Transport_media.packCapabilities(buffer, capabilitiesArray[i]);
        }
        buffer.append("}");
    }

    public static void packDeviceInfo(Buffer buffer, DeviceInfo deviceInfo) {
        if (deviceInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.DeviceInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(deviceInfo.deviceID));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.deviceType));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.resources));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.numSlots));
        buffer.append(":");
        buffer.append(Integer.toString(deviceInfo.flags));
        buffer.append("}");
    }

    public static void packDeviceInfoArray(Buffer buffer, DeviceInfo[] deviceInfoArray) {
        if (deviceInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.DeviceInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < deviceInfoArray.length; ++i) {
            buffer.append(":");
            Transport_media.packDeviceInfo(buffer, deviceInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packEntryInfo(Buffer buffer, EntryInfo entryInfo) {
        if (entryInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.EntryInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(entryInfo.entryID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.filename));
        buffer.append(":");
        buffer.append(Integer.toString(entryInfo.contentType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.title));
        buffer.append(":");
        buffer.append(Long.toString(entryInfo.trackNo));
        buffer.append(":");
        buffer.append(Long.toString(entryInfo.numTracks));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.album));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.artist));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.genre));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.year));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(entryInfo.comments));
        buffer.append(":");
        buffer.append(Long.toString(entryInfo.playtime));
        buffer.append(":");
        buffer.append(Long.toString(entryInfo.avgBitrate));
        buffer.append(":");
        buffer.append(Long.toString(entryInfo.samplingrate));
        buffer.append(":");
        buffer.append(Integer.toString(entryInfo.rating));
        buffer.append("}");
    }

    public static void packEntryInfoArray(Buffer buffer, EntryInfo[] entryInfoArray) {
        if (entryInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.EntryInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < entryInfoArray.length; ++i) {
            buffer.append(":");
            Transport_media.packEntryInfo(buffer, entryInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packListEntry(Buffer buffer, ListEntry listEntry) {
        if (listEntry == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.ListEntry.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(listEntry.entryID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(listEntry.filename));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(listEntry.title));
        buffer.append(":");
        buffer.append(Integer.toString(listEntry.contentType));
        buffer.append(":");
        buffer.append(Integer.toString(listEntry.secLength));
        buffer.append(":");
        buffer.append(Integer.toString(listEntry.flags));
        buffer.append("}");
    }

    public static void packListEntryArray(Buffer buffer, ListEntry[] listEntryArray) {
        if (listEntryArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.ListEntry.class.getName());
        buffer.append("[]");
        for (int i = 0; i < listEntryArray.length; ++i) {
            buffer.append(":");
            Transport_media.packListEntry(buffer, listEntryArray[i]);
        }
        buffer.append("}");
    }

    public static void packMediaInfo(Buffer buffer, MediaInfo mediaInfo) {
        if (mediaInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.MediaInfo.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(mediaInfo.deviceID));
        buffer.append(":");
        buffer.append(Long.toString(mediaInfo.mediaID));
        buffer.append(":");
        buffer.append(Integer.toString(mediaInfo.mediaType));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(mediaInfo.uniqueMediaID));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBase64(mediaInfo.name));
        buffer.append(":");
        buffer.append(Integer.toString(mediaInfo.flags));
        buffer.append("}");
    }

    public static void packMediaInfoArray(Buffer buffer, MediaInfo[] mediaInfoArray) {
        if (mediaInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.MediaInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < mediaInfoArray.length; ++i) {
            buffer.append(":");
            Transport_media.packMediaInfo(buffer, mediaInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packPlaybackMode(Buffer buffer, PlaybackMode playbackMode) {
        if (playbackMode == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.PlaybackMode.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(playbackMode.modeID));
        buffer.append(":");
        buffer.append(Integer.toString(playbackMode.scope));
        buffer.append(":");
        buffer.append(Integer.toString(playbackMode.modeFlag));
        buffer.append(":");
        buffer.append(Integer.toString(playbackMode.extraTag));
        buffer.append("}");
    }

    public static void packPlaybackModeArray(Buffer buffer, PlaybackMode[] playbackModeArray) {
        if (playbackModeArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.PlaybackMode.class.getName());
        buffer.append("[]");
        for (int i = 0; i < playbackModeArray.length; ++i) {
            buffer.append(":");
            Transport_media.packPlaybackMode(buffer, playbackModeArray[i]);
        }
        buffer.append("}");
    }

    public static void packPlayposition(Buffer buffer, Playposition playposition) {
        if (playposition == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.Playposition.class.getName());
        buffer.append(":");
        buffer.append(Long.toString(playposition.entryID));
        buffer.append(":");
        buffer.append(Integer.toString(playposition.timePosition));
        buffer.append("}");
    }

    public static void packPlaypositionArray(Buffer buffer, Playposition[] playpositionArray) {
        if (playpositionArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.media.Playposition.class.getName());
        buffer.append("[]");
        for (int i = 0; i < playpositionArray.length; ++i) {
            buffer.append(":");
            Transport_media.packPlayposition(buffer, playpositionArray[i]);
        }
        buffer.append("}");
    }

}

