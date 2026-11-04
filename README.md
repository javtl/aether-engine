# Aether Engine 🌠

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Finite State Machines](https://img.shields.io/badge/Finite_State_Machines-FSM-6A5ACD?style=for-the-badge)
![Hardware Abstraction](https://img.shields.io/badge/Hardware-Abstraction-orange?style=for-the-badge)
![GoogleTest](https://img.shields.io/badge/GoogleTest-Testing-4285F4?style=for-the-badge&logo=google&logoColor=white)

Aether Engine is a small, technically rigorous C++17 project built to demonstrate deterministic state-machine design, clean architecture, and professional engineering practices for an embedded/firmware-adjacent roles.

> This is a learning and portfolio project, not production gaming-machine software. Regulated gaming hardware goes through laboratory certification and a homologated RNG; this project is a state-machine and architecture exercise, not a replica of one.

---

## 🎯 Project goal

Build a project that demonstrates:

- Clean software architecture (FSM, interfaces, separation of concerns)
- Modern C++ idioms (RAII, `enum class`, STL, no unnecessary dynamic allocation)
- Deterministic, fully-tested system design
- Honest documentation: every claim below is something that was measured or tested

---

## 📊 Current status — v0.1

### ✅ Complete

- [x] Project structure and CMake configuration (library + demo executable + test executable)
- [x] Finite State Machine (single-threaded, no mutex)
- [x] Unit tests for every FSM transition (GoogleTest, FetchContent)
- [x] Hardware abstraction (`IHardware`) with a deterministic simulator
- [x] `Controller` connecting hardware events to the FSM, with no transition logic of its own
- [x] Integration tests: full cycle, error path, invalid event mid-sequence
- [x] Clean compilation with `-Wall -Wextra -Wpedantic`
- [x] Tests pass under AddressSanitizer and UndefinedBehaviorSanitizer (Linux/WSL)
- [x] Repository synced on GitHub and Bitbucket
- [x] Reproducible build from a clean clone

### 🚧 Out of scope for v0.1 — roadmap

| Version | Feature | Status |
|---|---|---|
| v0.2 | SHA-256 (own implementation, verified against NIST vectors) | Planned |
| v0.3 | Provably Fair protocol (commit → play → reveal → verify) | Planned |
| v0.4 | HMAC-SHA256 | Planned |
| v0.5 | Thread-safe event system (`std::mutex`, ThreadSanitizer-verified) | Planned |
| v0.6+ | UART/SPI/I2C simulation, cross-compilation to ARM | Planned |

These are deliberately deferred, not missing by oversight — see [Design Rationale](#-design-rationale).

---

## 🧩 Architecture

```
            Controller
            /        \
           v          v
          Fsm       IHardware
                        ^
                        |
                 SimulatedHardware
```

The `Controller` knows about `IHardware`; the `Fsm` knows about neither hardware nor the controller. No header under `include/aether/Fsm.hpp` includes anything hardware-related.

## 🎮 Finite State Machine

```
IDLE -> BETTING -> SPINNING -> RESULT -> PAYOUT -> IDLE
```

Any state can transition to `ERROR` via `TRIGGER_ERROR`. Only `RESET` leaves `ERROR`.

| State | Meaning |
|---|---|
| `IDLE` | Waiting for a bet or a new game |
| `BETTING` | Player has placed a bet |
| `SPINNING` | Game calculation in progress |
| `RESULT` | Outcome calculated, awaiting evaluation |
| `PAYOUT` | Payout being issued |
| `ERROR` | Safe state; only `RESET` exits it |

### Design decisions

- **Single-threaded:** no `std::mutex` in v0.1. Concurrency is added only when there's a concrete reason to, in its own version with its own tests (see roadmap).
- **`bool` return on invalid events:** a rejected transition is an expected outcome, not an exceptional one. The caller decides how to react.
- **Centralized transitions:** every state change goes through one method in `Fsm`.
- **Callbacks as observers:** `Fsm` notifies state changes without knowing what the listener does with them.
- **Dependency injection:** `Controller` receives `IHardware&` through its constructor, so the simulator can be swapped for another implementation without touching the FSM.

---

## 🧪 Testing

Unit tests cover every FSM transition, including rejections and the error/reset path. Integration tests run the simulator through a full cycle and an error scenario.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

### Sanitizers (Linux / WSL)

```bash
cmake -S . -B build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer -g"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

> AddressSanitizer and UndefinedBehaviorSanitizer were run on Linux/WSL. They were **not** used under MinGW, where they are not reliably available.

---

## 💻 Building

### Requirements

- C++17 compiler (GCC, Clang, or MSVC)
- CMake 3.20+
- Git

### Quick start

```bash
git clone https://github.com/javtl/aether-engine.git
cd aether-engine

cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/aether_engine
```

---

## 📁 Project layout

```
aether-engine/
├── CMakeLists.txt
├── README.md
├── LICENSE
│
├── include/
│   └── aether/
│       ├── Fsm.hpp
│       ├── Types.hpp
│       └── IHardware.hpp
│
├── src/
│   ├── Fsm.cpp
│   ├── SimulatedHardware.cpp
│   ├── Controller.cpp
│   └── main.cpp
│
└── tests/
    ├── FsmTests.cpp
    └── IntegrationTests.cpp
```

---

## 🗂️ Git workflow

**Branches:**

- `main` — stable, tested code only
- `feature/fsm`, `feature/hardware-interface`, `feature/controller` — short-lived, merged once tested
- `test/...`, `chore/...`, `docs/...` — as needed

All work is merged into `main` once its tests pass. See `roadmap_tickets.md` for the full ticket-by-ticket breakdown.

**Remotes:** this repository is kept in sync on both GitHub and Bitbucket, per the target job posting's version-control requirement.

```bash
git remote -v
# origin    https://github.com/javtl/aether-engine.git (fetch/push)
# bitbucket https://bitbucket.org/<user>/aether-engine.git (fetch/push)

git push origin main
git push bitbucket main
```

---

## 📚 Design rationale

### Why single-threaded?

Adding `std::mutex` before there's a concrete need adds complexity without a corresponding benefit for a 6-state FSM. Concurrency is planned for v0.5, with its own tests under ThreadSanitizer, once there's hardware simulation that actually needs it.

### Why `bool` instead of exceptions for invalid events?

```cpp
if (!fsm.handleEvent(event)) {
    // expected, not exceptional — caller decides what to do
}
```

### Why is the FSM hardware-agnostic?

The `Controller` depends on `IHardware`; the `Fsm` depends on neither. This means the simulator can be replaced by a different implementation later without touching the state machine — the part of the project that is hardest to get wrong.

### Why are SHA-256 and Provably Fair not here yet?

They're real, interesting pieces of this domain, but they deserve their own verified implementation (NIST test vectors, a documented protocol) rather than a rushed one bolted onto the FSM work. They're staged as v0.2 and v0.3 in the roadmap above.

---

## 🎓 Learning goals

| Topic | How |
|---|---|
| C++17 | RAII, `enum class`, `std::function`, STL containers |
| Architecture | FSM, interfaces, separation of concerns, dependency injection |
| Testing | GoogleTest, deterministic test design, edge cases |
| CMake | `FetchContent`, targets, warnings-as-signal |
| Git | Short-lived branches, merge workflow, dual remotes (GitHub + Bitbucket) |
| Debugging | GDB, AddressSanitizer, UndefinedBehaviorSanitizer |

---

## 📦 Dependencies

- **GoogleTest** — fetched automatically via CMake `FetchContent` (v1.14.0)
- Standard library only otherwise (`<functional>`, `<cstdint>`, `<optional>`, etc.)

---

## 📝 Known limitations

- No concurrency: the FSM has not been tested under multiple threads.
- No real hardware protocol (UART/SPI/I2C) — the hardware layer is a deterministic simulator only.
- No cryptography yet — SHA-256/Provably Fair are roadmap items, not implemented.
- Sanitizers were run on Linux/WSL only; Windows build was checked for compilation, not for memory safety under MSVC's sanitizer.
- No measured test coverage percentage — coverage is demonstrated by the transition/scenario table in the test files, not by a tool-generated number.

---

## 📝 License

MIT License. See `LICENSE` for details.

## 👨‍💻 Author

[**Javier L.**](https://www.linkedin.com/in/javierlsw/)

---

**Status:** v0.1 in progress. See `roadmap_tickets.md` for the current ticket.
