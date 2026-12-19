# The Pool Deck EQ

A hybrid equalizer VST3 and standalone app: a passive-style low/high program EQ (from The Sculptor) combined with a three-section
tube mid-range EQ, a gentle tube stage, input/output trim and a dry/wet mix. A live curve shows the combined response.

This is an independent design built from general knowledge of how such equalizers behave. It is not a model of, and is not
affiliated with or endorsed by, any hardware or software maker.

## Sections
* **Low / High (passive-style)**: low boost and low attenuation sharing one corner (20, 30, 60, 100 Hz; use both for the classic
  boost-and-cut shape), high boost with variable bandwidth (3, 4, 5, 8, 10, 12, 16 kHz) and a high attenuation shelf (5, 10, 20 kHz).
* **Mid-range (tube)**: low peak (200, 300, 500, 700 Hz, 1 kHz, up to +10 dB), dip (200 Hz to 7 kHz in 11 steps, up to -10 dB) and
  high peak (1.5, 2, 3, 4, 5 kHz, up to +8 dB).
* **Tube & levels**: tube drive (mostly 2nd harmonic), input, output, mix. Each EQ section has its own on/off switch.
* 11 presets. Mono in is copied to both sides. The window is resizable.

## Build
Push to GitHub; the Actions workflow builds the VST3 and standalone app for Windows, macOS and Linux with JUCE 8, runs the DSP test, and
makes a Windows installer (`ThePoolDeck-installer`). Manufacturer: uFx (code `uFx1`), plugin code `Pldk`.

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release
    ctest --test-dir build -C Release
