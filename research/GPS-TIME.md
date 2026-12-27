# GPS time

The 3G High and Basic only offer "Radio clock" and "Quartz clock" as time source. This adds "GPS" with a time zone and
automatic summer time, after the 3G+ (`CombiProcessor` in its HMI, the `[Car][Clock]` handler in its MMI3GApplication).

## Settings

SETUP, top-left soft key "Time", where the car's coding has the clock menu. The two new rows show only while the time source is GPS.

| Row | Values |
|---|---|
| Time source (model 110128) | GPS, radio clock (only if the cluster has one), quartz clock |
| Summer time (110204) | auto, off; greyed out in a zone without a rule |
| Time zone (110203) | the 3G+'s 33 offsets, +12:00 to -11:00; the first time it is worked out from the clock the car has |

Summer time by zone, as on the 3G+: +00:00 to +02:00 the European rule (last Sunday of March to last Sunday of October,
01:00 UTC), -09:00 to -04:00 the American one (second Sunday of March to first Sunday of November, 02:00 local). The
other zones have none.

Where the cluster offers no choice of source itself, the row is greyed out until the receiver has a valid time, or GPS
is already chosen.

Stored in `/HBpersistence/gpstime`: `<GPS on 0/1> <zone in quarter hours, 999 not known yet> <automatic summer time 0/1>`.
Texts are English only (`ClockTexts`).

## How it works

- `GpsClock` reads `/dev/ndr/name/sensor/GPS/AllGps` once a minute until the clock is right, then not again until the
  next start or a change of the settings. With a fix, the two readings that confirm it follow 10 s apart. A reading is 56
  bytes, with the UTC date and time at 26-32 (year u16 LE, month, day, hour, minute, second) and the fix at 33 (0 none,
  1 time only, 2 2D, 3 3D). It needs a position fix and three readings in a row that advance with the JVM's clock.
- `GpsTime` holds the date handling, tested by `tools/sm-host.sh`.
- The cluster owns the car's clock and stays on its quartz clock. When it is more than 30 s off, the HMI sends it the
  date (if that differs) and time, the same way the Time menu does. GPS is never sent to the cluster as its source.
- If the cluster does not take the time, the next tries wait 1 minute, then twice as long each time, up to an hour.
- With the cluster on the radio clock nothing is set.

## What differs from the 3G+

- The 3G+ adds the zone and summer time and sends the result to the cluster as a GPS sync (BAP clock function 24), if the
  cluster has that function, and the cluster stores GPS as its source. It does so once per start and whenever GPS is
  picked. The High's MMI3GApplication knows of a cluster's GPS source but has no sync, zone or summer time call. Here the
  HMI does it and stores the settings on the unit.
- The 3G+ sends the next summer time change ahead to the cluster. Here a change while the unit is on is made at the next
  start.
- One of the two summer time rules is coded in a 3G+; here the zone picks it.
- The 3G+ picks the zone on a world map. The High has no such widget or images, so it is a drop-down.
- The 3G+ drops dates before 2009, which locks GPS time out on receivers past their week rollover. Here they are
  corrected.

## The date of an ANTARIS 4 receiver

GPS counts weeks modulo 1024, and a receiver this old can come out 1024 weeks (7168 days) early. A date before 2026
gets 1024 weeks added; if it is still before 2026, it is not used.

## Checking it on a car

`cat /tmp/gpstime.log`; each line starts with the JVM's clock in ms.

| Line | Tells |
|---|---|
| `receiver date ...` | the first steady date after a start, also with GPS time off; `1024 weeks back` when it had to be corrected |
| `clock ... set to ..., standing/moving` | the cluster was sent a time, and whether the car was moving |
| `cluster reports h:m:s, N s off` | the next three times from the cluster: near 0 when it took the time |
