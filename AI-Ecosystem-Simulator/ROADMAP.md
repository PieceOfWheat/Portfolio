# Open-World AI Ecosystem Simulation — Roadmap

## Project Goal

A C++ portfolio project showcasing modern C++, data structures, class hierarchy design, memory management and caching. A procedurally generated open world split into chunks, populated by creatures belonging to competing AI tribes. Visuals are minimal (coloured tiles via raylib); the focus is code architecture.

The central story of the project: build it the straightforward object-oriented way, measure it, rebuild it data-oriented, and show the numbers.

Assumed pace: 10–15 hours per week. Core scope (stretch goals excluded): 3–4 months. A web-playable version exists after Phase 2 (\~4–5 weeks) and is kept live from then on.

## Tech Stack

- C++20, CMake with CMakePresets.json
- Dependencies via CMake FetchContent (no package manager needed)
- raylib for simple 2D rendering
- FastNoiseLite (single header) for terrain; writing own Perlin/Simplex noise is an optional extra
- Catch2 v3 or GoogleTest for unit tests
- Google Benchmark for micro-benchmarks, Tracy for frame profiling
- clang-format and clang-tidy
- Emscripten for the WebAssembly build
- GitHub Actions for CI and releases

## Core Principles (apply from day one)

- **Deterministic simulation:** fixed timestep plus a single seeded RNG. Same seed and input always produce the same world. Needed for reproducible bugs, reliable benchmarks and neuroevolution.
- **Headless mode:** the simulation runs without rendering, as fast as possible. Needed for clean benchmarks (rendering would dominate frame time) and for training neural networks over thousands of generations.
- **Platform abstraction:** the main loop and file I/O sit behind a thin layer so the browser build (which cannot use a blocking `while` loop) is not a late refactor.
- **Tested and sanitised:** every new data structure gets unit tests; CI runs AddressSanitizer and UndefinedBehaviorSanitizer.

## Phase 1 — Foundations (1–2 weeks)

- CMake project structure with presets, warnings as errors, clang-format and clang-tidy
- Unit test target wired up (even if it only has a few tests)
- GitHub Actions CI: build and test on GCC, Clang and MSVC; a sanitizer job (ASan + UBSan)
- Fixed-timestep game loop behind a platform layer (native loop vs `emscripten_set_main_loop`)
- Seeded RNG owned by the simulation; headless run mode via a command-line flag
- Simple grid world rendered with raylib
- Creatures wandering using a classic inheritance hierarchy (Entity -> Creature -> species), kept small since it will be replaced in Phase 3
- Camera panning and zoom
- Emscripten smoke-test build, to catch web issues early

## Design Decision — Before Phase 2

**What happens to creatures in chunks that are unloaded?** If they freeze when the camera moves away, the tribe competition stops making sense. This decision shapes the chunk format, so make it before building streaming.

| Option | Description | Trade-off |
|---|---|---|
| A. Bounded world, everything simulates | Fixed world size (e.g. 16x16 chunks). All entities always update. Streaming and the LRU cache apply to terrain and render data only. | Simplest; world size is capped |
| B. Simulation radius > render radius | Chunks near the camera simulate; entities are serialised with their chunk when it unloads. | Truly open world; distant regions freeze |
| C. Level of detail | Distant chunks run a cheap, coarse update. | Most realistic; most complex |

Recommendation: start with A. Record the decision and reasoning in the README.

## Phase 2 — Open World (2–3 weeks)

- Noise-based terrain generation (water, grass, forest, rock)
- Chunk system (e.g. 32x32 tiles per chunk)
- Chunk streaming: load/unload chunks around the camera
- LRU cache for recently used chunks, with unit tests
- Serialise chunks to disk (binary format) and reload them, with round-trip unit tests
- Spatial partitioning for fast neighbour queries, with unit tests
- **Baseline benchmarks** of the inheritance-based version (headless): entity counts, frame times, neighbour query cost
- Tag the commit `v0.2-oop-baseline` so anyone can check out and re-run the "before" numbers
- **Milestone: first web release** on GitHub Pages, linked at the top of the README

## Phase 3 — Memory and ECS (2–3 weeks)

- Refactor inheritance hierarchy into an Entity Component System (sparse-set storage with packed component arrays)
- Data-oriented layout (structure of arrays) for cache friendliness
- Object pools for creatures and food
- Custom allocators, each justified by a measurement rather than added for its own sake:
  - Arena allocator for per-frame scratch memory
  - Pool allocator for chunk buffers
- Benchmarks against the `v0.2-oop-baseline` tag: entity counts, frame times, cache behaviour
- Document the trade-offs in the README (great interview talking point)

## Phase 4 — Ecosystem (1–2 weeks)

- Food growth and regrowth
- Hunger, energy, ageing, breeding and death
- Basic population balancing
- **Two-phase tick:** a read phase (each creature reads world state and records what it wants to do) followed by an apply phase (changes are resolved and written). Keeps updates order-independent and prepares for parallelism in Phase 6.

## Phase 5 — AI Tribes (3–4 weeks)

- Pluggable Brain interface: senses in, action out. All tribes get the same senses and actions so comparisons are fair.
- Core:
  - Tribe 1: Finite state machine (simple reference implementation)
  - Tribe 2: Neural network written from scratch, trained via neuroevolution (survivors pass on mutated weights). Training runs headless.
- Stretch:
  - Tribe 3: Utility AI (score each option, pick best)
  - Tribe 4: Behaviour tree
- Inter-tribe interaction: competition for food and territory
- Stats tracking: population, territory, food gathered, survival time

## Phase 6 — Polish (1–2 weeks)

- Thread pool for parallel chunk updates (built on the Phase 4 two-phase tick to avoid races at chunk boundaries)
- Web build: either single-threaded, or threaded via the `coi-serviceworker` workaround (see Distribution)
- In-app stats dashboard (graphs per tribe)
- Expand test coverage
- Polished README with GIFs, architecture diagram and benchmark results

## Distribution

Goal: interviewers can run the project without building it.

- Web build (primary): compile with Emscripten to WebAssembly, host free on GitHub Pages, link it at the top of the README. Zero install. Live from Phase 2 onwards.
  - Threads in WebAssembly need `SharedArrayBuffer`, which requires COOP/COEP HTTP headers. GitHub Pages does not allow custom headers, so either run single-threaded in the browser or use `coi-serviceworker`.
  - Chunk saves in the browser use Emscripten's IDBFS (IndexedDB-backed file system).
- Native releases: GitHub Actions builds Windows, macOS and Linux binaries on every version tag and attaches them to GitHub Releases.
- Windows runtime: statically link the MSVC runtime (/MT) or bundle the Visual C++ Redistributable so the exe runs on a clean machine.
- Docker skipped: poorly suited to graphical apps.

## Key Concepts to Learn Along the Way

- RAII, smart pointers, move semantics
- Cache locality, structure of arrays vs array of structures
- Custom allocators and object pools
- Templates and concepts
- Deterministic simulation and reproducibility
- Profiling and benchmarking methodology
- Sanitizers and undefined behaviour
- Concurrency: threads, atomics, thread pools, data races
- Neural network basics and genetic algorithms
