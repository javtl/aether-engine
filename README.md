# Aether Engine 🌠

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Finite State Machines](https://img.shields.io/badge/Finite_State_Machines-FSM-6A5ACD?style=for-the-badge)
![Hardware Abstraction](https://img.shields.io/badge/Hardware-Abstraction-orange?style=for-the-badge)
![GoogleTest](https://img.shields.io/badge/GoogleTest-Testing-4285F4?style=for-the-badge&logo=google&logoColor=white)

Aether Engine is a small C++17 project designed to demonstrate deterministic state-machine design, clean architecture, and professional engineering practices for embedded/firmware-adjacent roles.

> This is a learning and portfolio project, not production gaming-machine software. Regulated gaming hardware goes through laboratory certification and a homologated RNG; this project is a state-machine and architecture exercise, not a replica of one.

---

## 🎯 Project goal

Build a project that demonstrates:

- Clean software architecture (FSM, interfaces, separation of concerns).
- Modern C++ idioms (RAII, `enum class`, STL, no unnecessary dynamic allocation).
- Deterministic, fully-tested system design.
- Honest documentation: every claim is something that has been implemented, measured, or tested.

---

## 📊 Current status — v0.1

### ✅ Completed

- [x] Repository structure and initial CMake configuration (AE-03).
- [x] Reproducible build from a clean clone, including successful CMake configuration, compilation, and CTest invocation. CTest runs but reports no tests yet (AE-03).

### 🚧 Planned for v0.1

| Ticket | Feature                                          | Status  |
| ------ | ------------------------------------------------ | ------- |
| AE-05  | FSM: headers and interface                       | Planned |
| AE-06  | FSM: implementation and state transitions        | Planned |
| AE-07  | FSM: unit tests with GoogleTest                  | Planned |
| AE-08  | RAII and ownership review                        | Planned |
| AE-09  | AddressSanitizer and UndefinedBehaviorSanitizer  | Planned |
| AE-10  | Hardware abstraction (`IHardware`) and simulator | Planned |
| AE-11  | Controller and dependency injection              | Planned |
| AE-12  | Integration tests                                | Planned |
| AE-13  | Final README and technical documentation         | Planned |

These features are deliberately staged as individual tickets. Each implementation must compile and meet its verification criteria before the next ticket begins.

See `roadmap_tickets.md` for the complete ticket-by-ticket breakdown.

### 🔭 Future roadmap

| Version | Feature                                                     | Status          |
| ------- | ----------------------------------------------------------- | --------------- |
| v0.2    | SHA-256 (own implementation, verified against NIST vectors) | Planned (AE-15) |

Provably Fair and HMAC-SHA256 remain potential future extensions. They have not yet been assigned implementation tickets or release versions.

---

## 🧩 Architecture

**Status: Planned for v0.1.**

The following diagram represents the intended architecture. It is not an implemented or verified system yet.

```text
            Controller
            /        \
           v          v
          Fsm       IHardware
                        ^
                        |
                 SimulatedHardware
```

The intended design keeps the `Controller` dependent on `IHardware`, while the `Fsm` remains independent of both hardware and the controller.

The FSM must contain no hardware-related dependencies under `include/aether/Fsm.hpp`.

---

## 🎮 Finite State Machine

**Status: Planned for v0.1 (AE-05 to AE-07).**

The intended state-transition sequence is:

```text
IDLE -> BETTING -> SPINNING -> RESULT -> PAYOUT -> IDLE
```

Any state can transition to `ERROR` via `TRIGGER_ERROR`. Only `RESET` leaves `ERROR`.

| State      | Intended meaning                        |
| ---------- | --------------------------------------- |
| `IDLE`     | Waiting for a bet or a new game         |
| `BETTING`  | Player has placed a bet                 |
| `SPINNING` | Game calculation in progress            |
| `RESULT`   | Outcome calculated, awaiting evaluation |
| `PAYOUT`   | Payout being issued                     |
| `ERROR`    | Safe state; only `RESET` exits it       |

### Design decisions

- **Single-threaded:** no `std::mutex` in v0.1. Concurrency is outside the current scope and will only be considered if a concrete requirement arises and is documented in the roadmap.
- **`bool` return on invalid events:**
- **Centralized transitions:** every state change goes through one method in `Fsm`.
- **Callbacks as observers:** `Fsm` notifies state changes without knowing what the listener does with them.
- **Dependency injection:** `Controller` receives `IHardware&` through its constructor, so the simulator can be swapped for another implementation without touching the FSM.

These are design requirements for the planned implementation, not claims about existing functionality.

---

## 🧪 Testing

The testing infrastructure is configured, but no project tests have been implemented yet. Running CTest currently reports that no tests are available.

Unit and integration tests are planned under AE-07 and AE-12.

bash

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

---

## 💻 Building

### Requirements

- C++17 compiler.
  - GCC 13.3 on Linux (verified).
  - Clang and MSVC have not been tested.
- CMake 3.20+.
- Git.

### Quick start

bash

```bash
git clone https://github.com/javtl/aether-engine.git
cd aether-engine

cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

### Verified environment

The project has been successfully configured and compiled using GCC 13.3 on Linux.

The following environments have not yet been tested:

- Other GCC versions.
- Clang.
- MSVC.
- Windows.

Successful compilation on the verified environment should not be interpreted as confirmed cross-platform compatibility.

---

## 📁 Project layout

The initial repository structure is established under AE-03. The following directories form the planned organization for the project:

```text
aether-engine/
├── CMakeLists.txt
├── README.md
│
├── include/
│   └── aether/
│
├── src/
│
└── tests/
```

Source files and tests will be added as their corresponding tickets are implemented.

The `LICENSE` file has not yet been added to the repository.

---

## 🗂️ Git workflow

**Planned branches:**

- `main` — stable, tested code only.
- `feature/fsm` — FSM implementation.
- `feature/hardware-interface` — hardware abstraction.
- `feature/controller` — controller implementation.
- `test/...` — testing work.
- `chore/...` — maintenance and configuration.
- `docs/...` — documentation.

Work is intended to be merged into `main` once its tests pass.

See `roadmap_tickets.md` for the complete branch and ticket breakdown.

**Remotes:** GitHub and Bitbucket are synchronized. The `main` branch currently points to commit `66d0374` on both remotes.

---

## 📚 Design rationale

### Why single-threaded?

Adding `std::mutex` before there's a concrete need adds complexity without a corresponding benefit for a 6-state FSM.

Concurrency is outside the current implementation scope. It should only be introduced when a concrete requirement justifies it, together with dedicated tests.

### Why `bool` instead of exceptions for invalid events?

```cpp
if (!fsm.handleEvent(event)) {
    // expected, not exceptional — caller decides what to do
}
```

### Why is the FSM hardware-agnostic?

The intended design makes the `Controller` depend on `IHardware`, while the `Fsm` depends on neither.

This separation allows the hardware implementation to be replaced without modifying the state-machine logic. It also keeps hardware-specific concerns outside the FSM, making the state-transition logic easier to test independently.

### Why is SHA-256 not here yet?

SHA-256 deserves its own verified implementation, including NIST test vectors, rather than a rushed implementation bolted onto the FSM work.

It is planned as AE-15 for v0.2, after v0.1 is completed.

---

## 🎓 Learning goals

| Topic        | How                                                                     |
| ------------ | ----------------------------------------------------------------------- |
| C++17        | RAII, `enum class`, `std::function`, STL containers                     |
| Architecture | FSM, interfaces, separation of concerns, dependency injection           |
| Testing      | GoogleTest, deterministic test design, edge cases                       |
| CMake        | `FetchContent`, targets, warnings-as-signal                             |
| Git          | Short-lived branches, merge workflow, dual remotes (GitHub + Bitbucket) |
| Debugging    | GDB, AddressSanitizer, UndefinedBehaviorSanitizer                       |

---

## 📦 Dependencies

- **GoogleTest** — configured to be fetched via CMake `FetchContent` (v1.14.0).
- Standard library only otherwise (`<functional>`, `<cstdint>`, `<optional>`, etc.).

---

## 📝 Known limitations

- No concurrency: the FSM has not been tested under multiple threads.
- No real hardware protocol (UART/SPI/I2C) — the hardware layer is a deterministic simulator only.
- No cryptography yet — SHA-256/Provably Fair are future roadmap items, not implemented.
- Sanitizers have not yet been run against the project; their configuration and verification are planned under AE-09.
- No measured test coverage percentage — coverage will be demonstrated by the transition/scenario tests, not by an assumed or unverified number.
- Compiler verification is limited to GCC 13.3 on Linux. Clang, MSVC, and Windows have not been tested.
- CTest currently reports no tests available because project tests have not yet been implemented.

---

## 📝 License

The intended license is MIT. The `LICENSE` file has not yet been added to the repository.

---

## 👨‍💻 Author

**Javier L.**
