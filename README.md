# ai-assisted-ecu-vv
Simulated ECU fan controller: requirements to verification 

# ECU Fan Controller (`fan_demo`)

[![CI](https://github.com/ravikiranmysore/ai-assisted-ecu-vv/actions/workflows/ci.yml/badge.svg)](https://github.com/ravikiranmysore/ai-assisted-ecu-vv/actions/workflows/ci.yml)

Built a simulated ECU fan controller in C++17 with requirement-linked GoogleTest unit tests, a deterministic SIL-style CSV harness, a scoped Python MCP server for AI-assisted test generation under human review, and GitHub Actions CI running automated checks on every push.

The repository demonstrates a complete, traceable engineering workflow - from **stakeholder needs** and **software requirements** all the way through **C++ implementation**, **deterministic testing**, **MCP integration in Antigravity IDE**, **GitHub Actions CI**, and a final **PASS/FAIL test report**.

## Full end-to-end flow

```mermaid
flowchart TD
    SN["1. Stakeholder Needs (SN-01 to SN-06)<br/>docs/01-stakeholder-needs.md"]
    REQ["2. Software Requirements (REQ-01 to REQ-13)<br/>docs/02-requirements.md"]
    ARCH["3. Architecture & C++ Logic<br/>docs/03-architecture.md, src/"]
    UT["Unit Tests (GoogleTest)<br/>tests/test_fan_controller.cpp"]
    CSV["CSV Scenarios<br/>scenarios/*.csv"]
    HAR["C++ Test Harness (fan_harness)<br/>Deterministic grading (REQ-11)"]
    CI["GitHub Actions CI (ci.yml)<br/>Automated checks on every push"]
    MCP["MCP Server (stdio)<br/>mcp_server/server.py (REQ-13)"]
    IDE["Antigravity IDE (AI Agent)"]
    HUM["Human Reviewer (REQ-12)"]
    RES["End Result: PASS / FAIL & report.html"]

    SN --> REQ
    REQ --> ARCH
    REQ --> UT
    REQ --> CSV
    ARCH --> UT
    ARCH --> HAR
    CSV --> HAR
    HAR --> RES
    UT --> CI
    HAR --> CI
    CI --> RES

    REQ -->|"read by list_requirements()"| MCP
    MCP -->|"run_scenario() / get_report()"| HAR
    MCP <-->|"MCP tools (stdio)"| IDE
    RES --> MCP

    HUM -->|"asks for coverage gaps & runs"| IDE
    IDE -.->|"proposes new CSV scenario"| HUM
    HUM -->|"reviews & merges"| CSV
```

*(If your Markdown viewer does not render HTML line breaks in Mermaid, see the step-by-step walkthrough below — every stage maps cleanly to a folder or doc in this repo.)*

---

## Step-by-step walkthrough

### 1. Stakeholder Needs (`SN-01`–`SN-06`)

Defines *why* the system exists across four stakeholder roles — full table in [docs/01-stakeholder-needs.md](docs/01-stakeholder-needs.md):

| ID | Stakeholder | Need |
|----|-------------|------|
| `SN-01` | Driver | Engine is cooled before overheating. |
| `SN-02` | Driver | Fan does not keep switching on and off. |
| `SN-03` | Safety | Cooling continues if the temperature sensor fails. |
| `SN-04` | Service | A sensor fault can be identified. |
| `SN-05` | Developer | Logic can be tested without hardware. |
| `SN-06` | Developer | AI help with testing can be trusted and controlled. |

### 2. Software Requirements (`REQ-01`–`REQ-13`)

Turns each stakeholder need into testable requirements — full table in [docs/02-requirements.md](docs/02-requirements.md):

- **Control & safety (`REQ-01`–`REQ-09`, Test):** 100 ms cycle time, `>= 90 °C` turns fan **On**, `<= 80 °C` turns fan **Off**, hysteresis between `80` and `90 °C`, **Off** at startup, invalid readings (`sensor_ok = 0` or outside `-40..150 °C`, including `NaN`) force fan **On** and set **Fault**, and 5 consecutive valid readings clear the fault.
- **Design (`REQ-10`, Code review):** controller accesses sensor and fan only via `ITempSensor` and `IFan` interfaces.
- **AI & harness trust (`REQ-11`–`REQ-13`, Code review / Process / Test):**
  - `REQ-11`: `fan_harness` decides PASS/FAIL deterministically (no AI grading).
  - `REQ-12`: AI-generated scenarios must be reviewed by a human before merge.
  - `REQ-13`: the MCP server only accepts plain `.csv` filenames inside `scenarios/`.

### 3. Architecture & Implementation (`src/`, `docs/03-architecture.md`)

- `src/interfaces.h` defines `ITempSensor` and `IFan` so tests can substitute fake sensors/fans (`REQ-10`).
- `src/fan_controller.h` / `src/fan_controller.cpp` implement the explicit 3-state machine (`Off`, `On`, `Fault`) with zero dynamic allocation in the control loop.
- See [docs/03-architecture.md](docs/03-architecture.md) for the component diagram, state-machine diagram, and design trade-offs.

### 4. Verification (`tests/`, `scenarios/`, `harness/`)

- **Unit tests (`tests/test_fan_controller.cpp`):** GoogleTest suite verifying individual requirements (`REQ-02`–`REQ-09`), including startup state (`REQ-05`) and `NaN` handling (`REQ-06`).
- **Scenario CSVs (`scenarios/*.csv`):** time-series inputs and expected outputs (`time_ms,temp_c,sensor_ok,expected_fan,expected_fault`), spaced every 100 ms.
- **C++ test harness (`harness/main.cpp`):** runs every `.csv` file against `FanController`, prints `PASS`/`FAIL` with the first failing row if any, returns exit code `0` (all pass) or `1` (any fail), and writes `report.html`.

### 5. MCP Server & Antigravity IDE Connection (`mcp_server/`)

[mcp_server/server.py](mcp_server/server.py) wraps the requirements file and `fan_harness` as a local **stdio MCP server** (`mcp>=2,<3` in [mcp_server/requirements.txt](mcp_server/requirements.txt)).

Exposed tools:

| Tool | What it does |
|------|--------------|
| `list_requirements` | Returns the contents of `docs/02-requirements.md`. |
| `run_scenario(name)` | Validates `name` is a plain `.csv` inside `scenarios/` (`REQ-13`), copies it to a temp directory, and runs `fan_harness`. |
| `get_report()` | Runs `fan_harness` across all files in `scenarios/` and returns stdout, stderr, and exit code. |

#### Setup steps

1. **Build the C++ project** first so `fan_harness` (or `fan_harness.exe`) exists under `build/` (see [Building and running locally](#building-and-running-locally)).
2. **Create a Python virtual environment and install dependencies:**
   ```sh
   python -m venv .venv
   # Windows PowerShell:
   .venv\Scripts\pip install -r mcp_server\requirements.txt
   # Linux/macOS:
   # .venv/bin/pip install -r mcp_server/requirements.txt
   ```
3. **Register the server in Antigravity IDE** as `fan-harness` (via MCP Servers settings / config JSON), replacing `<repo>` with your absolute path:
   ```json
   {
     "mcpServers": {
       "fan-harness": {
         "command": "<repo>/.venv/Scripts/python.exe",
         "args": ["<repo>/mcp_server/server.py"],
         "env": {
           "MINGW_BIN": "<optional-path-to-mingw-bin-on-windows>"
         }
       }
     }
   }
   ```
   - On Linux/macOS, use `<repo>/.venv/bin/python` and omit `MINGW_BIN`.
   - On Windows with MinGW, `MINGW_BIN` is appended to `PATH` by `server.py` so `fan_harness.exe` finds its runtime DLLs.

### 6. End-to-End AI-Assisted Test Loop

Once `fan-harness` is connected in Antigravity IDE:

1. **Read rules & baseline:** Ask the agent to call `list_requirements` and `get_report`.
2. **Find gaps:** Compare `docs/02-requirements.md` against `scenarios/*.csv` to spot untested edge cases (for example, out-of-range temperatures, boundary values, recovery counter reset, or recovering into `On`).
3. **Draft a scenario:** Have the agent propose a new CSV scenario in chat (without silently grading or merging it).
4. **Human review (`REQ-12`):** Review the expected outputs, then add the file to `scenarios/`.
5. **Deterministic verdict (`REQ-11`):** Ask the agent to call `get_report` again. `fan_harness` runs all CSVs, checks every row, outputs `PASS`/`FAIL` + exit code, and generates `report.html`.

---

## Continuous Integration (CI)

Every push to `main` triggers [GitHub Actions CI](https://github.com/ravikiranmysore/ai-assisted-ecu-vv/actions/workflows/ci.yml) (`.github/workflows/ci.yml`), which builds the project and runs automated checks — including the unit tests and scenario harness — so regressions and invalid scenarios are caught automatically.

---

## Project layout

| Path | Description |
|------|-------------|
| `docs/` | [Stakeholder needs](docs/01-stakeholder-needs.md), [software requirements](docs/02-requirements.md), and [architecture](docs/03-architecture.md) |
| `src/` | `ITempSensor` / `IFan` interfaces and `FanController` implementation |
| `demo/` | Standalone demo executable (`fan_demo`) |
| `harness/` | CSV scenario runner (`fan_harness`) that generates `report.html` |
| `scenarios/` | CSV test scenarios (`time_ms,temp_c,sensor_ok,expected_fan,expected_fault`) |
| `tests/` | GoogleTest unit tests (`fan_tests`) |
| `mcp_server/` | Python MCP server (`server.py`, `requirements.txt`) connecting `fan_harness` to Antigravity IDE |
| `.github/workflows/ci.yml` | GitHub Actions workflow running automated checks on every push (on GitHub) |

## Building and running locally

```sh
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

To run only the CSV scenario harness directly (generates `report.html` in the current working directory):

```sh
# Linux / macOS
./build/fan_harness scenarios

# Windows PowerShell (path may vary by generator/config)
.\build\fan_harness.exe scenarios
```
