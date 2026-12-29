# Architecture

## Components

```mermaid
flowchart LR
    S[ITempSensor] --> C[FanController]
    C --> F[IFan]
    C --> D[Fault status]
```

| Component     | Job                                    | Requirements     |
|---------------|----------------------------------------|------------------|
| ITempSensor   | Gives temperature and sensor OK flag   | REQ-10           |
| FanController | Checks readings and decides fan state  | REQ-02 to REQ-09 |
| IFan          | Switches the fan on or off             | REQ-10           |

The harness calls the controller every 100 ms of simulated time (REQ-01).

## State machine

```mermaid
stateDiagram-v2
    [*] --> Off
    Off --> On: 90 °C or above
    On --> Off: 80 °C or below
    Off --> Fault: invalid reading
    On --> Fault: invalid reading
    Fault --> On: 5th valid reading, above 80 °C
    Fault --> Off: 5th valid reading, 80 °C or below
```

The fan is on in both On and Fault.
An invalid reading in Fault restarts the count.

## Design decisions

| Decision | Reason | Trade-off |
|----------|--------|-----------|
| Interfaces for sensor and fan | Test without hardware | A little more code |
| Explicit state machine | Easy to review and test | More than a single flag |
| Fan on during a fault | Overheating is the bigger risk | Uses more power |
| No dynamic memory in the control loop | Predictable behaviour | Less flexible |
