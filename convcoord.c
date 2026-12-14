// SPDX-FileCopyrightText: 2015 Googol Lee <i@googol.im>, @gutenye, @xingxing,
//                         @bewantbe, @GhostFlying, @larryli, @gumblex,
//                         @lbt05, @chenweiyj
// SPDX-License-Identifier: BSD-2-Clause
// Originally obtained from https://github.com/googollee/eviltransform
//
// convcoord.c - convert coordinates from gcj to wgs

#include <math.h>
#include <stddef.h>

static int outOfChina(double lat, double lng) {
  if (lng < 72.004 || lng > 137.8347) {
    return 1;
  }
  if (lat < 0.8293 || lat > 55.8271) {
    return 1;
  }
  return 0;
}

#define EARTH_R 6378137.0

static void transform(double x, double y, double *lat, double *lng) {
  double xy = x * y;
  double absX = sqrt(fabs(x));
  double xPi = x * M_PI;
  double yPi = y * M_PI;
  double d = 20.0 * sin(6.0 * xPi) + 20.0 * sin(2.0 * xPi);

  *lat = d;
  *lng = d;

  *lat += 20.0 * sin(yPi) + 40.0 * sin(yPi / 3.0);
  *lng += 20.0 * sin(xPi) + 40.0 * sin(xPi / 3.0);

  *lat += 160.0 * sin(yPi / 12.0) + 320 * sin(yPi / 30.0);
  *lng += 150.0 * sin(xPi / 12.0) + 300.0 * sin(xPi / 30.0);

  *lat *= 2.0 / 3.0;
  *lng *= 2.0 / 3.0;

  *lat += -100.0 + 2.0 * x + 3.0 * y + 0.2 * y * y + 0.1 * xy + 0.2 * absX;
  *lng += 300.0 + x + 2.0 * y + 0.1 * x * x + 0.1 * xy + 0.1 * absX;
}

static void delta(double lat, double lng, double *dLat, double *dLng) {
  if ((dLat == NULL) || (dLng == NULL)) {
    return;
  }
  const double ee = 0.00669342162296594323;
  transform(lng - 105.0, lat - 35.0, dLat, dLng);
  double radLat = lat / 180.0 * M_PI;
  double magic = sin(radLat);
  magic = 1 - ee * magic * magic;
  double sqrtMagic = sqrt(magic);
  *dLat = (*dLat * 180.0) / ((EARTH_R * (1 - ee)) / (magic * sqrtMagic) * M_PI);
  *dLng = (*dLng * 180.0) / (EARTH_R / sqrtMagic * cos(radLat) * M_PI);
}

void gcj2wgs(double gcjLat, double gcjLng, double *wgsLat, double *wgsLng) {
  if ((wgsLat == NULL) || (wgsLng == NULL)) {
    return;
  }
  if (outOfChina(gcjLat, gcjLng)) {
    *wgsLat = gcjLat;
    *wgsLng = gcjLng;
    return;
  }
  double dLat, dLng;
  delta(gcjLat, gcjLng, &dLat, &dLng);
  *wgsLat = gcjLat - dLat;
  *wgsLng = gcjLng - dLng;
}
