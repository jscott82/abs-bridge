# ABS Bridge

Getting the Teves MK60E5 ABS/DSC unit talking to the race Cayman: an ESP32 that
sits between the two CAN buses and translates frames.

Started as "CAN Mappers": ESP32 tools to listen to a bus, replay captured frames
and bridge two buses so messages can be passed through, filtered or rewritten.

All sketches use the ESP32's built-in TWAI controller (RX GPIO6, TX GPIO7);
the bridge adds an MCP2515 on SPI as the second bus. Serial at 115200.

## Sketches (Arduino IDE)
| Sketch | What it does |
|---|---|
| `CAN_Receiver` | Prints every frame received, 500 kbps |
| `CAN_Receiver_with_timer` | Same, with a `millis()` timestamp on each frame |
| `CAN_Transmitter` | Sends a set of captured frames (0x718, 0x14A, 0x24A, 0x44A, 0x44B) on a timer |
| `CAN_Bridge` | TWAI bus (250 kbps) to MCP2515 bus (1 Mbps), forwarding frames; hook for rewriting in `CAN1_readMsg()` |

Libraries: ESP32 core (`driver/twai.h`), MCP_CAN_lib (coryjfowler) for the bridge.

## Captures
`captures/good_capture.txt` is a raw log from `CAN_Receiver`. The Excel analysis of
the captures (`capture.xlsx`, `NewCapture.xlsx`) lives in OneDrive under
`MyProjects/abs-bridge`.
