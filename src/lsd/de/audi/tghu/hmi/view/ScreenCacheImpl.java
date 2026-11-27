/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.hmi.view.ScreenCache;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.ImageLoader;
import java.util.ArrayList;
import java.util.HashMap;

public class ScreenCacheImpl
implements ScreenCache {
    private static final int APPLICATION_MULTIPLIER = 10000;
    private static final int MAX_SCREENS_CACHED_PER_APPLICATION = 10;
    private HashMap screenCache = new HashMap();
    private int currentApplicationID = -1;
    private HashMap cachedScreensPerApplication = new HashMap();
    private ImageLoader imageLoader;
    private LogChannel logScreenCache;

    public ScreenCacheImpl(ImageLoader imageLoader) {
        this.imageLoader = imageLoader;
        this.logScreenCache = Framework.getLogChannel("Fw.ScreenCache");
    }

    public void putScreen(Screen screen) {
        this.handleScreenChange(screen);
    }

    private void handleScreenChange(Screen screen) {
        this.insertIntoCache(screen);
        int n = screen.getID() / 10000;
        if (n == this.currentApplicationID) {
            this.changeInSameApplication(screen);
        } else {
            this.leaveCurrentApplication();
            this.currentApplicationID = n;
            this.changeInSameApplication(screen);
        }
    }

    public Screen getScreen(int n) {
        Screen screen = (Screen)this.screenCache.get(new Integer(n));
        if (screen != null) {
            this.handleScreenChange(screen);
        }
        return screen;
    }

    private void changeInSameApplication(Screen screen) {
        if (this.isDynamicCached(screen)) {
            ArrayList arrayList = (ArrayList)this.cachedScreensPerApplication.get(new Integer(this.currentApplicationID));
            if (arrayList == null) {
                arrayList = new ArrayList(10);
                this.cachedScreensPerApplication.put(new Integer(this.currentApplicationID), arrayList);
                arrayList.add(0, screen);
            } else if (arrayList.contains(screen)) {
                int n = arrayList.indexOf(screen);
                if (n != 0) {
                    arrayList.remove(n);
                    arrayList.add(1, screen);
                }
            } else {
                if (arrayList.size() == 10) {
                    Screen screen2 = (Screen)arrayList.remove(arrayList.size() - 1);
                    this.removeFromCache(screen2);
                }
                arrayList.add(1, screen);
            }
        }
    }

    private boolean isDynamicCached(Screen screen) {
        return screen.getID() % 10000 / 5000 == 0;
    }

    private void insertIntoCache(Screen screen) {
        Integer n = new Integer(screen.getID());
        if (this.screenCache.get(n) == null) {
            this.screenCache.put(n, screen);
            this.imageLoader.newScreenInCache(screen);
            this.logScreenCache.log(1000000, "ScreenCacheImpl#insertIntoCache put screen with id %1 in cache", (long)screen.getID());
        } else {
            this.logScreenCache.log(1000000, "ScreenCacheImpl#insertIntoCache screen with id %1 is already in cache", (long)screen.getID());
        }
    }

    private void removeFromCache(Screen screen) {
        Integer n = new Integer(screen.getID());
        if (this.screenCache.get(n) != null) {
            this.screenCache.remove(n);
            this.imageLoader.screenRemovedFromCache(screen);
            this.logScreenCache.log(1000000, "ScreenCacheImpl#removeFromCache removed screen with id %1 from cache", (long)screen.getID());
        } else {
            this.logScreenCache.log(1000000, "ScreenCacheImpl#removeFromCache screen with id %1 was not in the cache", (long)screen.getID());
        }
    }

    private void leaveCurrentApplication() {
        ArrayList arrayList = (ArrayList)this.cachedScreensPerApplication.get(new Integer(this.currentApplicationID));
        if (arrayList != null) {
            while (arrayList.size() > 1) {
                Screen screen = (Screen)arrayList.remove(arrayList.size() - 1);
                this.removeFromCache(screen);
            }
        }
    }

    public void clear() {
        this.screenCache.clear();
        this.cachedScreensPerApplication.clear();
    }
}

