#include "PoolDeckDsp.h"
#include <cstdio>
#include <vector>

using namespace pooldeck;
static int failures = 0;
#define CHECK(cond, ...) do { if (! (cond)) { ++failures; std::printf ("FAIL: "); std::printf (__VA_ARGS__); std::printf ("\n"); } } while (0)

int main()
{
    for (double fs : { 44100.0, 48000.0, 96000.0 })
    {
        // flat at zero
        Settings s;
        double worst = 0.0;
        for (double f : { 30.0, 100.0, 500.0, 1000.0, 3000.0, 8000.0, 16000.0 }) worst = std::max (worst, std::abs (responseDb (s, fs, f)));
        CHECK (worst < 0.001, "not flat at zero (%.4f dB)", worst);

        // mid low peak: +10 dB at its frequency for every switch position
        for (double f : { 200.0, 300.0, 500.0, 700.0, 1000.0 })
        {
            Settings m; m.midLow = 10.0; m.midLowFreq = f;
            const double g = responseDb (m, fs, f);
            CHECK (std::abs (g - 10.0) < 0.05, "low peak at %.0f gives %.2f dB", f, g);
        }
        // dip: -10 dB at centre
        for (double f : { 200.0, 500.0, 1000.0, 2000.0, 5000.0, 7000.0 })
        {
            Settings m; m.dip = 10.0; m.dipFreq = f;
            const double g = responseDb (m, fs, f);
            CHECK (std::abs (g + 10.0) < 0.05, "dip at %.0f gives %.2f dB", f, g);
        }
        // high peak: +8 dB
        for (double f : { 1500.0, 3000.0, 5000.0 })
        {
            Settings m; m.midHigh = 10.0; m.midHighFreq = f;
            const double g = responseDb (m, fs, f);
            CHECK (std::abs (g - 8.0) < 0.05, "high peak at %.0f gives %.2f dB", f, g);
        }
        // section switches
        {
            Settings m; m.midLow = 10.0; m.lowBoost = 10.0; m.midsOn = false;
            CHECK (std::abs (responseDb (m, fs, 500.0)) < 3.0 && responseDb (m, fs, 60.0) > 5.0, "mids switch");
            m.midsOn = true; m.passiveOn = false;
            CHECK (std::abs (responseDb (m, fs, 500.0) - 10.0) < 1.0 && std::abs (responseDb (m, fs, 30.0)) < 1.0, "passive switch");
        }
        // hybrid: passive low shelf + mid peak combine by adding in dB
        {
            Settings a, b, c;
            a.lowBoost = 7.0; b.midLow = 6.0; b.midLowFreq = 500.0;
            c = a; c.midLow = 6.0; c.midLowFreq = 500.0;
            for (double f : { 40.0, 250.0, 500.0, 2000.0 })
                CHECK (std::abs (responseDb (c, fs, f) - responseDb (a, fs, f) - responseDb (b, fs, f)) < 1e-6, "sections do not add at %.0f", f);
        }
        // passive boost + cut pair at 60 Hz: bump below, dip above (as in the Sculptor)
        {
            Settings m; m.lowBoost = 7.0; m.lowAtten = 7.0; m.lowFreq = 60.0;
            CHECK (responseDb (m, fs, 35.0) > 0.5 && responseDb (m, fs, 130.0) < -1.5, "boost/cut pair shape");
        }
    }

    // running filter agrees with the analytic response (steady sine through the time-domain code)
    {
        const double fs = 48000.0, f = 700.0;
        Settings s; s.midLow = 8.0; s.midLowFreq = 700.0; s.dip = 5.0; s.dipFreq = 3000.0; s.lowBoost = 4.0;
        HybridEq eq; eq.prepare (fs); eq.setSettings (s);
        double peak = 0.0;
        for (int i = 0; i < 48000; ++i)
        {
            const double y = eq.process (0, std::sin (2.0 * pi * f * i / fs));
            if (i > 24000) peak = std::max (peak, std::abs (y));
        }
        const double measured = 20.0 * std::log10 (peak), expected = responseDb (s, fs, f);
        std::printf ("time-domain %.3f dB, analytic %.3f dB\n", measured, expected);
        CHECK (std::abs (measured - expected) < 0.05, "time domain mismatch");
    }
    CHECK (Tube::process (0.3, 0.0) == 0.3, "tube bypass");
    CHECK (std::abs (Tube::process (0.0, 0.8)) < 1e-12, "tube DC");

    if (failures == 0) std::printf ("All DSP checks passed\n");
    return failures == 0 ? 0 : 1;
}
