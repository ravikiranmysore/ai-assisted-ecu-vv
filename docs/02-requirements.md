# Software Requirements

| ID     | Requirement | Need | Verify by |
|--------|-------------|------|-----------|
| REQ-01 | The controller shall read the temperature every 100 ms of simulated time. | SN-01 | Test |
| REQ-02 | The controller shall turn the fan on at 90 °C or above. | SN-01 | Test |
| REQ-03 | Without a sensor fault, the controller shall turn the fan off at 80 °C or below. | SN-02 | Test |
| REQ-04 | Without a sensor fault, the controller shall keep the fan state between 80 °C and 90 °C. | SN-02 | Test |
| REQ-05 | The fan shall be off at startup, before the first reading. | SN-02 | Test |
| REQ-06 | A reading shall be invalid if the sensor reports an error or the value is outside -40 to 150 °C. | SN-03, SN-04 | Test |
| REQ-07 | On an invalid reading, the controller shall turn the fan on in the same cycle. | SN-03 | Test |
| REQ-08 | On an invalid reading, the controller shall set a fault status. | SN-04 | Test |
| REQ-09 | The controller shall clear the fault after 5 valid readings in a row. | SN-03 | Test |
| REQ-10 | The control logic shall access the sensor and fan only through interfaces. | SN-05 | Code review |
| REQ-11 | The harness shall decide pass or fail without using AI. | SN-06 | Code review |
| REQ-12 | An AI-generated scenario shall be reviewed before merge. | SN-06 | Process check |
| REQ-13 | The MCP server shall only run scenarios in the project's scenario folder. | SN-06 | Test |
