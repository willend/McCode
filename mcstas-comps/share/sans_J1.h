// Bessel function of the first kind of order one, J1(x), usable on CPU and GPU (OpenACC).
// Replaces gsl_sf_bessel_J1 in the SANS contrib components.
// Double-precision Cephes j1 as used by sasmodels (lib/sas_J1.c), with names prefixed
// sans_ so it can be combined with the SasView components in one instrument.
// Absolute error 2.6e-16 (IEEE, 0 < x < 30).
// Cephes Math Library Release 2.8: June, 2000
// Copyright 1984, 1987, 1989, 2000 by Stephen L. Moshier
#ifndef SANS_J1_H
#define SANS_J1_H

static const double sans_RPJ1[4] = { -8.99971225705559398224E8, 4.52228297998194034323E11, -7.27494245221818276015E13, 3.68295732863852883286E15 };
static const double sans_RQJ1[8] = { 6.20836478118054335476E2,  2.56987256757748830383E5,  8.35146791431949253037E7,  2.21511595479792499675E10,
                                     4.74914122079991414898E12, 7.84369607876235854894E14, 8.95222336184627338078E16, 5.32278620332680085395E18 };
static const double sans_PPJ1[7] = { 7.62125616208173112003E-4, 7.31397056940917570436E-2, 1.12719608129684925192E0,  5.11207951146807644818E0,
                                     8.42404590141772420927E0,  5.21451598682361504063E0,  1.00000000000000000254E0 };
static const double sans_PQJ1[7] = { 5.71323128072548699714E-4, 6.88455908754495404082E-2, 1.10514232634061696926E0, 5.07386386128601488557E0,
                                     8.39985554327604159757E0,  5.20982848682361821619E0,  9.99999999999999997461E-1 };
static const double sans_QPJ1[8] = { 5.10862594750176621635E-2, 4.98213872951233449420E0, 7.58238284132545283818E1, 3.66779609360150777800E2,
                                     7.10856304998926107277E2,  5.97489612400613639965E2, 2.11688757100572135698E2, 2.52070205858023719784E1 };
static const double sans_QQJ1[7] = { 7.42373277035675149943E1, 1.05644886038262816351E3, 4.98641058337653607651E3, 9.56231892404756170795E3,
                                     7.99704160447350683650E3, 2.82619278517639096600E3, 3.36093607810698293419E2 };
#pragma acc declare copyin(sans_RPJ1[0:4], sans_RQJ1[0:8], sans_PPJ1[0:7], sans_PQJ1[0:7], sans_QPJ1[0:8], sans_QQJ1[0:7])

// Polynomial c[0]*x^N + ... + c[N]
#pragma acc routine seq
static double
sans_polevl (double x, const double* c, int N) {
  double ans = c[0];
  for (int i = 1; i <= N; i++)
    ans = ans * x + c[i];
  return ans;
}

// Polynomial x^N + c[0]*x^(N-1) + ... + c[N-1]
#pragma acc routine seq
static double
sans_p1evl (double x, const double* c, int N) {
  double ans = x + c[0];
  for (int i = 1; i < N; i++)
    ans = ans * x + c[i];
  return ans;
}

#pragma acc routine seq
static double
sans_J1 (double x) {
  const double Z1 = 1.46819706421238932572E1;
  const double Z2 = 4.92184563216946036703E1;
  const double SQRT1_PI = 0.56418958354775628;
  double ax = fabs (x), sign = x < 0 ? -1.0 : 1.0;
  double w, z, p, q;

  if (ax <= 5.0) {
    z = ax * ax;
    w = sans_polevl (z, sans_RPJ1, 3) / sans_p1evl (z, sans_RQJ1, 8);
    return sign * w * ax * (z - Z1) * (z - Z2);
  }
  w = 5.0 / ax;
  z = w * w;
  p = sans_polevl (z, sans_PPJ1, 6) / sans_polevl (z, sans_PQJ1, 6);
  q = sans_polevl (z, sans_QPJ1, 7) / sans_p1evl (z, sans_QQJ1, 7);
  p = p * (sin (ax) - cos (ax)) + w * q * (sin (ax) + cos (ax));
  return sign * p * SQRT1_PI / sqrt (ax);
}

// J0(x), Cephes j0 (sasmodels lib/sas_J0.c), replaces libm j0 on the GPU
static const double sans_PPJ0[7] = { 7.96936729297347051624E-4, 8.28352392107440799803E-2, 1.23953371646414299388E0, 5.44725003058768775090E0,
                                     8.74716500199817011941E0,  5.30324038235394892183E0,  9.99999999999999997821E-1 };
static const double sans_PQJ0[7] = { 9.24408810558863637013E-4, 8.56288474354474431428E-2, 1.25352743901058953537E0, 5.47097740330417105182E0,
                                     8.76190883237069594232E0,  5.30605288235394617618E0,  1.00000000000000000218E0 };
static const double sans_QPJ0[8] = { -1.13663838898469149931E-2, -1.28252718670509318512E0, -1.95539544257735972385E1, -9.32060152123768231369E1,
                                     -1.77681167980488050595E2,  -1.47077505154951170175E2, -5.14105326766599330220E1, -6.05014350600728481186E0 };
static const double sans_QQJ0[7] = { 6.43178256118178023184E1, 8.56430025976980587198E2, 3.88240183605401609683E3, 7.24046774195652478189E3,
                                     5.93072701187316984827E3, 2.06209331660327847417E3, 2.42005740240291393179E2 };
static const double sans_RPJ0[4] = { -4.79443220978201773821E9, 1.95617491946556577543E12, -2.49248344360967716204E14, 9.70862251047306323952E15 };
static const double sans_RQJ0[8] = { 4.99563147152651017219E2,  1.73785401676374683123E5,  4.84409658339962045305E7,  1.11855537045356834862E10,
                                     2.11277520115489217587E12, 3.10518229857422583814E14, 3.18121955943204943306E16, 1.71086294081043136091E18 };
#pragma acc declare copyin(sans_PPJ0[0:7], sans_PQJ0[0:7], sans_QPJ0[0:8], sans_QQJ0[0:7], sans_RPJ0[0:4], sans_RQJ0[0:8])

#pragma acc routine seq
static double
sans_J0 (double x) {
  const double DR1 = 5.78318596294678452118E0;
  const double DR2 = 3.04712623436620863991E1;
  const double SQ2OPI = 7.9788456080286535587989E-1;
  double ax = fabs (x), w, z, p, q, xn;

  if (ax <= 5.0) {
    z = ax * ax;
    if (ax < 1.0e-5)
      return 1.0 - z / 4.0;
    return (z - DR1) * (z - DR2) * sans_polevl (z, sans_RPJ0, 3) / sans_p1evl (z, sans_RQJ0, 8);
  }
  w = 5.0 / ax;
  q = 25.0 / (ax * ax);
  p = sans_polevl (q, sans_PPJ0, 6) / sans_polevl (q, sans_PQJ0, 6);
  q = sans_polevl (q, sans_QPJ0, 7) / sans_p1evl (q, sans_QQJ0, 7);
  xn = ax - 0.78539816339744830962;
  p = p * cos (xn) - w * q * sin (xn);
  return p * SQ2OPI / sqrt (ax);
}

#endif
