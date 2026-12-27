package de.audi.tghu.tone.app.volume.popup;

import java.util.Arrays;
import java.util.HashMap;

class VolumeMap {
    private final int[] volumes = new int[AudioSource.COUNT];
    private final HashMap entertainment = new HashMap();

    VolumeMap() {
        Arrays.fill(this.volumes, -1);
        this.volumes[AudioSource.ENT_MUTE] = 0;
    }

    synchronized void update(int connection, int volume) {
        int type = AudioSource.typeOf(connection);
        this.volumes[type] = volume;
        if (type == AudioSource.ENTERTAINMENT) {
            this.entertainment.put(new Integer(connection), new Integer(volume));
        }
    }

    synchronized int getVolume(AudioSource source, int entertainmentConnection) {
        if (source.type != AudioSource.ENTERTAINMENT && source.type != AudioSource.ENT_VOL_LOCK) {
            return this.volumes[source.type];
        }
        Integer volume = (Integer)this.entertainment.get(new Integer(entertainmentConnection));
        return volume != null ? volume.intValue() : this.volumes[AudioSource.ENTERTAINMENT];
    }
}
