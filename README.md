# ReelDrift

> An analog tape delay & echo plugin by **Shaped Audio**.

**ReelDrift** pairs a classic reel-to-reel tape deck with a live echo-decay monitor so you can see and hear every repeat fade, wobble, filter, and saturate in real time.

## Highlights

- **Animated Tape Transport Bay** — dual machined aluminum NAB reels rotating in sync with delay time and tape motion.
- **Echo & Drift Monitor** — recessed CRT display showing decaying echo taps, feedback saturation warmth, wobble, and ping-pong bounce.
- **Tempo Sync & Ping-Pong** — free delay (`20 ms – 1500 ms`) or host-synced note divisions (`1/16`, `1/8`, `1/8D`, `1/4`, `1/4D`, `1/2`).
- **Tape Motion** — independent **Wow** and **Flutter** pitch modulation.
- **Feedback Color** — FilthyRich-style `tanh` **Drive** saturation, **Tone** low-pass damping, and 120 Hz high-pass inside the feedback loop.
- **Workflow Polish** — **A / B** compare, clickable **POWER** bypass, presets (`SLAPBACK`, `WARM ECHO`, `DUB DRIFT`, `GHOST TAIL`), double-click reset, and **80% / 100% / 120%** zoom.

## Build & Test

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target ReelDrift_VST3 ReelDrift_AU ReelDriftTests -j
ctest --test-dir build --output-on-failure
```

## License

Released under the [MIT License](LICENSE).
