#include "mmeint.h"

int mmpl_language_find(void *hdl, const char *lang);
int mmpl_locale_set(void *hdl, const char *locale);
int conf_get_str(const char *name, char *buf, int len, const char *def);
int renderers_set_resource(void *hdl, const char *type, const char *name, const void *data, int len, int flags);

extern char g_locale[];

extern char media_lang[] __asm__("d_0822be00");

static int _lang_set(void *hdl, const char *locale) __asm__("FUN_081c0140");

static int _lang_set(void *hdl, const char *locale)
{
    char lang[3];
    int rc;

    strncpy(lang, locale, 2);
    lang[2] = 0;
    rc = mmpl_language_find(hdl, lang);
    if (rc != -1) {
        if (rc == 0) {
            if (verbose >= 0)
                MME_LOG(3, "_lang_set", 50, 0, "Requested language '%s' not found.", lang);
            errno = ENOENT;
        } else if (mmpl_locale_set(hdl, locale) != -1) {
            strncpy(g_locale, locale, 5);
            g_locale[5] = 0;
            return 0;
        }
    }
    return -1;
}

int lang_init(void *hdl)
{
    char locale[6];

    g_locale[0] = 0;
    if (conf_get_str("Locale", locale, 6, "en") != 0)
        return -1;
    return _lang_set(hdl, locale);
}

int lang_set(void *hdl, const char *locale)
{
    if (strcmp(g_locale, locale) == 0)
        return 0;
    return _lang_set(hdl, locale);
}

int lang_get(void *hdl, char *buf, int *len)
{
    strcpy(buf, g_locale);
    *len = strlen(g_locale) + 1;
    return 0;
}

int lang_media_set(void *hdl, const char *lang)
{
    char defaults[8];
    int len;

    len = strlen(lang);
    if (len != 0 && len != 2) {
        MME_LOG(2, "lang_media_set", 121, 0, "Invalid locale string requested.  Must be 0 or 2 characters long");
        errno = EINVAL;
        return -1;
    }
    defaults[0] = lang[0];
    defaults[1] = lang[1];
    defaults[4] = lang[0];
    defaults[5] = lang[1];
    defaults[7] = 0;
    defaults[2] = lang[0];
    defaults[3] = lang[1];
    defaults[6] = 0;
    if (renderers_set_resource(hdl, "dvd", "dvd:language_defaults", defaults, 8, 1) == -1) {
        MME_LOG(2, "lang_media_set", 147, 0, "Unable to set DVD language defaults: %s (%d).", strerror(errno), errno);
        return -1;
    }
    renderers_set_resource(hdl, "registry", "lang:audio:default", lang, strlen(lang) + 1, 3);
    strncpy(media_lang, lang, 2);
    media_lang[2] = 0;
    return 0;
}

int lang_media_get(void *hdl, char *buf, int *len)
{
    strcpy(buf, media_lang);
    *len = 6;
    return 0;
}

char *lang_media_str_get(void)
{
    char *p = media_lang;

    if (strlen(p) == 0)
        return 0;
    return p;
}
