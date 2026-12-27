/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc strlen=0x0804cc08 strcpy=0x08048cd0 strtol=0x0804a400 */
#include "tmcSourceSelection.h"

extern const char s_transmitServices[] __asm__("s_0942dd58");
extern const char s_receiveServices[] __asm__("s_0942dd74");
extern const char s_serviceSelected[] __asm__("s_0942dd90");
extern const char s_transmitCommand[] __asm__("s_0942ddc0");
extern const char s_programme[] __asm__("s_0942dddc");
extern const char s_hexadecimal[] __asm__("s_0942dde0");
extern const char s_serviceKey[] __asm__("s_0942dde4");
extern const char s_parameterError[] __asm__("s_0942dde8");
extern const char s_serviceKeyFailed[] __asm__("s_0942de28");
extern const char s_groupsFailed[] __asm__("s_0942de60");
extern const char s_unknownParameter[] __asm__("s_0942de94");
extern const char s_formatServiceKey[] __asm__("s_0942ded4");
extern const char s_formatProgramme[] __asm__("s_0942dedc");
extern const char s_formatGroups[] __asm__("s_0942dee4");
extern const char s_transmitSource[] __asm__("s_0942deec");
extern const char s_updateFailed[] __asm__("s_0942df50");

enum { TMC_PARAMETER_NONE, TMC_PARAMETER_SERVICE_KEY, TMC_PARAMETER_PROGRAMME, TMC_PARAMETER_GROUPS };

int compareText(const char *text, const char *other) __asm__("FUN_08e85694");
long strtol(const char *text, char **end, int base);
int parseGroups(TmcSourceEntry *entry, const char *text) __asm__("FUN_08257c00");
int serviceAuthorised() __asm__("FUN_08256dd8");
int availableServices() __asm__("FUN_08260304");
int activeServices() __asm__("FUN_0826031c");
int selectedKind() __asm__("FUN_0825f94c");
int servicesInUse(void) __asm__("FUN_08260334");
int selectService(int service) __asm__("FUN_08260378");
int runDriverCommand(int services, const char *command, char *answer, int size) __asm__("FUN_0825f584");
int nextSource(int index, TmcSourceEntry *entry) __asm__("FUN_08256ed8");
void formatGroups(TmcSourceEntry *entry, char *text, int size) __asm__("FUN_08256f08");
void clearSources() __asm__("FUN_0825dbd0");
void restoreSources() __asm__("FUN_08256e14");
void applySources() __asm__("FUN_08257be0");
void beginSources() __asm__("FUN_08256cf0");
void initialiseSource(TmcSourceEntry *entry) __asm__("FUN_08256e34");
int addSource(TmcSourceEntry *entry) __asm__("FUN_08256cb8");
int sourcesChanged() __asm__("FUN_08257b64");
void countSourceChange() __asm__("FUN_0825f810");

static __inline__ int bitOf(const unsigned value, const int bit)
{
    return (value >> bit) & 1;
}

static __inline__ int isServiceKey(const unsigned key)
{
    return key <= 7;
}

void tmcMapServices(TmcSourceSelection *const selection, const unsigned services, int *const value)
{
    int result = 0;
    if (bitOf(services, 1)) {
        result = TMC_SERVICE_TUNER;
        if (serviceAuthorised())
            result = TMC_SERVICE_TUNER | TMC_SERVICE_PAY;
    }
    if (bitOf(services, 5))
        result |= TMC_SERVICE_SATELLITE;
    if (bitOf(services, 6))
        result |= TMC_SERVICE_ONLINE;
    *value = result;
}

void tmcUpdateServices(TmcSourceSelection *const selection, TmcServiceState *const state, const int time, const int services)
{
    int elapsed = 0;
    TmcValueJob job;
    if (!state->m_time || time - state->m_time > state->m_interval)
        elapsed = 1;
    else if (state->m_services == services)
        return;
    job.m_request = 0;
    job.m_type = state->m_type;
    switch (job.m_type) {
    case TMC_JOB_SERVICES:
    case TMC_JOB_AVAILABLE_SERVICES:
    case TMC_JOB_ACTIVE_SERVICES:
        tmcMapServices(selection, services, &job.m_value);
        break;
    case TMC_JOB_SERVICE:
        job.m_value = services;
        break;
    default:
        return;
    }
    if (elapsed || state->m_value != job.m_value) {
        tmcTrace(&tmcTraceInfo, s_transmitServices, job.m_type, jobName(job.m_type), job.m_value);
        sendJob(selection->m_queue, &job, 4, 1);
        state->m_services = services;
        state->m_value = job.m_value;
        if (time)
            state->m_time = time;
        else
            state->m_time = 1;
    }
}

void tmcInitialiseServices(TmcSourceSelection *const selection)
{
    tmcStartServices(selection, tmcTime(), availableServices(), activeServices(), selectedKind(), servicesInUse());
}

void tmcRequestServices(TmcSourceSelection *const selection, const int type, const int request, const int *const services)
{
    if (!selection->m_queue)
        return;
    tmcTrace(&tmcTraceDebug, s_receiveServices, type, jobName(type), *services);
    int service = *services;
    int selected = selectService(service);
    if (selected != service)
        tmcTrace(&tmcTraceError, s_serviceSelected, service, selected);
    tmcUpdateServices(selection, &selection->m_selected, tmcTime(), selectedKind());
}

void tmcDriverCommand(TmcSourceSelection *const selection, const int type, const int request, TmcDriverCommand *const command)
{
    if (!selection->m_queue)
        return;
    TmcTextJob job;
    int services = 0;
    switch (command->m_kind) {
    case 1:
        services = TMC_SERVICE_TUNER;
        break;
    case 2:
        services = TMC_SERVICE_TUNER;
        break;
    case 5:
        services = TMC_SERVICE_SATELLITE;
        break;
    case 6:
        services = TMC_SERVICE_ONLINE;
        break;
    }
    runDriverCommand(services, command->m_command, job.m_text, 256);
    job.m_request = request;
    job.m_type = TMC_JOB_DRIVER_COMMAND;
    tmcTrace(&tmcTraceInfo, s_transmitCommand, TMC_JOB_DRIVER_COMMAND, jobName(TMC_JOB_DRIVER_COMMAND), job.m_text);
    sendJob(selection->m_queue, &job, 256, 1);
}

void tmcParseParameters(TmcSourceSelection *const selection, const char *const parameters, TmcSourceEntry *const entry)
{
    char text[10];
    unsigned programme = 0;
    unsigned length = 0;
    int parameter = TMC_PARAMETER_NONE;
    const unsigned size = strlen(parameters) + 1;
    unsigned i;
    text[0] = 0;
    for (i = 0; i < size && length < sizeof(text); i++) {
        if (parameter == TMC_PARAMETER_NONE) {
            if (parameters[i] == '=') {
                text[length] = 0;
                if (compareText(s_programme, text) == 0) {
                    parameter = TMC_PARAMETER_PROGRAMME;
                    strcpy(text, s_hexadecimal);
                    length = 2;
                } else if (compareText(s_serviceKey, text) == 0) {
                    parameter = TMC_PARAMETER_SERVICE_KEY;
                    text[0] = 0;
                    length = 0;
                }
            } else if (parameters[i] == ';') {
                tmcTrace(&tmcTraceError, s_parameterError, text);
                text[0] = 0;
                length = 0;
            } else {
                text[length++] = parameters[i];
            }
        } else if (parameters[i] == ';' || parameters[i] == 0) {
            text[length] = 0;
            switch (parameter) {
            case TMC_PARAMETER_SERVICE_KEY: {
                const unsigned key = strtol(text, 0, 10);
                if (key <= 7)
                    entry->m_serviceKey = key;
                else
                    tmcTrace(&tmcTraceError, s_serviceKeyFailed, parameters, key);
                break;
            }
            case TMC_PARAMETER_PROGRAMME:
                programme = strtol(text, 0, 16);
                entry->m_programme = programme;
                break;
            case TMC_PARAMETER_GROUPS:
                if (!parseGroups(entry, text))
                    tmcTrace(&tmcTraceError, s_groupsFailed, parameters, text);
                break;
            default:
                tmcTrace(&tmcTraceError, s_unknownParameter, parameter);
                break;
            }
            parameter = TMC_PARAMETER_NONE;
            text[0] = 0;
            length = 0;
        } else {
            text[length++] = parameters[i];
        }
    }
}

int tmcSendSources(TmcSourceSelection *const selection, const int count)
{
    int result = 0;
    if (!selection->m_queue)
        return 0;
    while (selection->m_next >= 0 && count != 0) {
        TmcSourceJob job;
        TmcSourceEntry entry;
        memset(&job, 0, sizeof(job));
        job.m_type = TMC_JOB_SOURCE_LIST;
        job.m_request = 0;
        job.m_source.m_flags = 4;
        int next = nextSource(selection->m_next, &entry);
        if (next >= 0) {
            job.m_source.m_flags = 0;
            if (selection->m_next == 0)
                job.m_source.m_flags = 1;
            if (next == 0)
                job.m_source.m_flags |= 2;
            char *text = job.m_source.m_parameters;
            unsigned size = 256;
            job.m_source.m_selection = entry.m_selection;
            job.m_source.m_source = entry.m_source;
            job.m_source.m_unique = entry.m_unique;
            job.m_source.m_sourceCountry = entry.m_sourceCountry;
            job.m_source.m_sourceTable = entry.m_sourceTable;
            job.m_source.m_sourceService = entry.m_sourceService;
            job.m_source.m_country = entry.m_country;
            job.m_source.m_table = entry.m_table;
            job.m_source.m_service = entry.m_service;
            if (entry.m_sourceTable == 0 && isServiceKey(entry.m_serviceKey)) {
                int length = tmcFormat(text, size, s_formatServiceKey, entry.m_serviceKey);
                if (length > 0) {
                    text += length;
                    size -= length;
                }
            }
            if (entry.m_programme && size > 8) {
                if (text != job.m_source.m_parameters) {
                    *text++ = ';';
                    size--;
                }
                int length = tmcFormat(text, size, s_formatProgramme, entry.m_programme);
                if (length > 0) {
                    text += length;
                    size -= length;
                }
            }
            if (entry.m_groups && size > 9) {
                char groups[8];
                if (text != job.m_source.m_parameters) {
                    *text++ = ';';
                    size--;
                }
                formatGroups(&entry, groups, 5);
                int length = tmcFormat(text, size, s_formatGroups, groups);
                if (length > 0) {
                    text += length;
                    size -= length;
                }
            }
            if (size)
                *text = 0;
            job.m_source.m_parameters[255] = 0;
        }
        tmcTrace(&tmcTraceDebug, s_transmitSource, job.m_type, jobName(job.m_type), selection->m_next, job.m_source.m_flags,
                 job.m_source.m_selection, job.m_source.m_source, job.m_source.m_unique, job.m_source.m_sourceCountry,
                 job.m_source.m_sourceTable, job.m_source.m_sourceService, job.m_source.m_country, job.m_source.m_table,
                 job.m_source.m_service, job.m_source.m_parameters);
        sendJob(selection->m_queue, &job, 276, 1);
        if (next <= 0) {
            selection->m_next = -1;
            result = 0;
        } else {
            selection->m_next = next;
            result = 64;
        }
    }
    return result;
}

void tmcUpdateSource(TmcSourceSelection *const selection, const int type, const int request, TmcSourceUpdate *const update)
{
    int cancelled = bitOf(update->m_flags, 2);
    if (cancelled) {
        clearSources();
        restoreSources();
        applySources();
        return;
    }
    if (bitOf(update->m_flags, 0)) {
        clearSources();
        beginSources();
    }
    TmcSourceEntry entry;
    initialiseSource(&entry);
    entry.m_selection = update->m_selection;
    entry.m_source = update->m_source;
    entry.m_unique = update->m_unique;
    entry.m_sourceCountry = update->m_sourceCountry;
    entry.m_sourceTable = update->m_sourceTable;
    entry.m_sourceService = update->m_sourceService;
    entry.m_country = update->m_country;
    entry.m_table = update->m_table;
    entry.m_service = update->m_service;
    tmcParseParameters(selection, update->m_parameters, &entry);
    int result = addSource(&entry);
    if (result < 0)
        tmcTrace(&tmcTraceWarning, s_updateFailed, result);
    if (bitOf(update->m_flags, 1)) {
        selection->m_next = cancelled;
        if (sourcesChanged())
            countSourceChange();
    }
}
