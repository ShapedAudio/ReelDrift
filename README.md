# ReelDrift

> An analog tape delay & echo plugin built for control, warmth, and real understanding of your space.

Hey! **ReelDrift** is the second open-source plugin by **Shaped Audio**, built on the same tactile vintage-hardware blueprint as **[FilthyRich](https://github.com/ShapedAudio/FilthyRich)**. It pairs a classic reel-to-reel tape deck with a live echo-decay monitor so you can see and hear every repeat fade, wobble, filter, and saturate in real time.

**No black boxes, no gimmicks — just honest feedback and a tactile space to shape sound with intent.**

**[Visit the ReelDrift page](https://shapedaudio.com/ReelDrift/)** &middot; **[Download latest release (macOS & Windows)](https://github.com/ShapedAudio/ReelDrift/releases/latest)**

![ReelDrift — Warm Echo Mode](docs/assets/reeldrift-warm.png)

---

## Highlights

- **Animated Tape Transport Bay** — dual machined aluminum NAB reels rotating in sync with delay time and tape motion.
- **Echo & Drift Monitor** — recessed CRT display showing decaying echo taps, feedback saturation warmth, wobble, and ping-pong bounce.
- **Tempo Sync & Ping-Pong** — host-synced by default (`1/16`, `1/8`, `1/8D`, `1/4`, `1/4D`, `1/2`) right under the `TIME` knob, or switch off `SYNC` for free delay (`20 ms – 1500 ms`).
- **Tape Motion** — independent **Wow** and **Flutter** pitch modulation for organic tape drift.
- **Feedback Color** — FilthyRich-style `tanh` **Drive** saturation, **Tone** low-pass damping, and a built-in 120 Hz high-pass inside the feedback loop so low-end stays clean.
- **Echo VU Meter** — warm amber analog feedback meter.
- **Studio Workflow Polish** — **A / B** compare slots, clickable **POWER** bypass with smooth crossfade, double-click knobs to reset to the active preset default, and **80% / 100% / 120%** UI zoom.
- **Relaxed Character Presets** — `SLAPBACK`, `WARM ECHO`, `DUB DRIFT`, and `GHOST TAIL`.

![ReelDrift — Dub Drift Mode](docs/assets/reeldrift-dub.png)

---

## Install

Download the latest release from **[GitHub Releases](https://github.com/ShapedAudio/ReelDrift/releases/latest)**:

### macOS (`VST3` & `AU`)
1. Download and unzip **`ReelDrift-macOS.zip`**.
2. Move the plugin bundles into:
   - **VST3:** `~/Library/Audio/Plug-Ins/VST3/ReelDrift.vst3`
   - **AU:** `~/Library/Audio/Plug-Ins/Components/ReelDrift.component`
3. Rescan plugins in your DAW.

> **Why macOS may show a warning on first launch:**  
> This free build isn't signed with a paid Apple Developer account yet, so macOS automatically flags downloaded files as "unverified". To allow it safely:
> 1. Open **Terminal** (⌘ + Space, type `Terminal`, press Enter).
> 2. Paste this command and press Enter:
>    ```bash
>    xattr -cr ~/Library/Audio/Plug-Ins/VST3/ReelDrift.vst3 ~/Library/Audio/Plug-Ins/Components/ReelDrift.component
>    ```
> 3. Reopen your DAW and rescan plugins.

### Windows (`VST3`)
1. Download and unzip **`ReelDrift-Windows.zip`**.
2. Move **`ReelDrift.vst3`** into:
   - `C:\Program Files\Common Files\VST3\ReelDrift.vst3`
3. Rescan plugins in your DAW.

---

## Built with AI

No secrets here: **ReelDrift** is built transparently with **AI assistance** across DSP implementation, C++/JUCE UI code, automated testing, documentation, and design exploration — guided, tested in real DAW sessions, and directed by a human producer.

---

<details>
<summary><strong>For developers: Build from source &amp; run tests</strong></summary>

<br />

Requirements: macOS, Xcode Command Line Tools, CMake 3.22+, Git.

```bash
git clone https://github.com/ShapedAudio/ReelDrift.git
cd ReelDrift
git clone --depth 1 https://github.com/juce-framework/JUCE.git

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target ReelDrift_VST3 ReelDrift_AU ReelDriftTests -j
ctest --test-dir build --output-on-failure
```

To build a **Universal Binary** (Apple Silicon + Intel) for sharing with other producers:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
cmake --build build --target ReelDrift_VST3 ReelDrift_AU -j
```

</details>

---

## License

Released under the [MIT License](LICENSE).
