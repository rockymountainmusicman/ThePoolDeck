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

## Presets
The bar at the top of the window lists the factory presets and **Your presets**. **<** and **>** step through them. **Save** asks for
a name and stores all the current settings in `Documents / Umberfield Presets / The Pool Deck EQ` (a small `.ufxpreset` file, safe to copy to another
computer); **Delete** moves one of your presets to the trash, and **Open the presets folder** shows them. The same presets appear in
the The Pool Deck EQ built into The Workshop.

## Build
Push to GitHub; the Actions workflow builds the VST3 and standalone app for Windows, macOS and Linux with JUCE 8, runs the DSP test, and
makes a Windows installer (`ThePoolDeck-installer`). Manufacturer: Umberfield Audio (code `uFx1`), plugin code `Pldk`.

    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release
    ctest --test-dir build -C Release

## Installing (Windows, Mac and Linux)

Every push builds all three on GitHub. Open the run under **Actions** and download from its artifacts:

- **ThePoolDeck-Windows** (from *Build*): run `ThePoolDeck-Setup.exe`. The VST3 goes to `C:\Program Files\Common Files\VST3\Umberfield Audio`, the app to
  `C:\Program Files\Umberfield Audio`, with a Desktop shortcut if you want one.
  A copy from before the Umberfield Audio folder is removed. The bare VST3 is in the download too.
- **ThePoolDeck-Mac** (from *Build Mac*): open `ThePoolDeck-Mac.pkg`, for Intel and Apple Silicon, macOS 11 or later. It installs the VST3, the Audio
  Unit (Logic, GarageBand), and the app in *Applications / Umberfield Audio* with a Desktop shortcut if you want one. It is not signed with an Apple developer account, so the first time macOS
  blocks it: open *System Settings > Privacy & Security* and click *Open Anyway*.
- **ThePoolDeck-Linux** (from *Build*): unpack `ThePoolDeck-Linux.tar.gz` and run `./install.sh`. The VST3 goes to `~/.vst3/Umberfield Audio`, the app to
  the applications menu, with a Desktop shortcut if you want one.
  `./install.sh --uninstall` removes it. Built on Ubuntu 24.04 (needs glibc 2.39 or later).

## Bookends

The strip along the bottom puts the two amplifiers of Umberto's hand-built pedal around the whole plugin: a MOSFET booster with a
fixed 5k resistor in front and a Fetzer Valve JFET stage behind, with a volume knob ahead of the JFET. A newly added Pool Deck opens
with it on and pushed: Volume at +12 dB and Match on. Songs and presets saved before Bookends open with it off, then a plain wire, so
they sound the same. **Volume** at 0 dB is as loud as without Bookends; higher is louder and warmer. **Match** takes off afterwards
what Volume added, so the knob brings warmth without a jump in loudness. Switched on, the two stages add about one sample of delay
(0.02 ms), which is not reported to the host. Factory presets leave the strip as it is.
