# Two-Node CAN Bus Communication — Bare-Metal STM32F103 (No HAL)

Two STM32F103C8T6 (Blue Pill) boards talk over a real CAN bus at **500 kbps** through **SN65HVD230** transceivers.
One node transmits a data frame every second; the other receives it and prints it over USART.
Everything is written at **register level in Embedded C** — no HAL, no CMSIS drivers.

---

## Hardware

| Item | Qty |
|---|---|
| STM32F103C8T6 Blue Pill | 2 |
| SN65HVD230 CAN transceiver (3.3 V) | 2 |
| USB-to-UART adapter (for the serial monitor) | 1–2 |
| ST-Link V2 programmer | 1 |

**Connections (each node):**
- MCU **CAN_TX → transceiver TX**, MCU **CAN_RX → transceiver RX** (CAN1 pins remapped: PB9 = CAN_TX, PB8 = CAN_RX via AFIO_MAPR CAN_REMAP = 10)
- Transceiver **CANH ↔ CANH** and **CANL ↔ CANL** between the two nodes
- Transceivers powered from 3.3 V, common ground
- USART TX → USB-UART adapter → PC (Docklight serial monitor)

---

## Repository layout

```
can1_Transmit/   Node 1: sends a CAN frame every second
  Inc/           base.h, gpio.h, usart.h, can.h
  Src/           main.c, can.c, gpio.c, usart.c
can1_Receive/    Node 2: receives frames and prints them
  Inc/ Src/      same structure
```

---

## How it works

### 1. CAN initialisation (`can1_init`)
1. Enable the CAN1 clock in `RCC_APB1ENR` (bit 25).
2. Leave **sleep mode** (`MCR.SLEEP = 0`) and wait for `MSR.SLAK = 0`.
3. Enter **initialisation mode** (`MCR.INRQ = 1`) and wait for `MSR.INAK = 1`.
4. Program the **bit timing** (`CAN_BTR`) — see below.
5. Configure **filter bank 0**: mask mode, 32-bit scale, assigned to **FIFO0**, activated.
6. Leave initialisation mode (`MCR.INRQ = 0`) and wait for `MSR.INAK = 0` — the node joins the bus.

### 2. Bit timing — 500 kbps from an 8 MHz APB1 clock

| Parameter | Register value | Actual |
|---|---|---|
| BRP (prescaler) | 0 | ÷1 → 1 tq = 125 ns |
| TS1 | 11 | 12 tq |
| TS2 | 2 | 3 tq |
| SJW | 1 | 2 tq |

- Bit time = 1 (sync) + 12 + 3 = **16 tq × 125 ns = 2 µs → 500 kbps**
- Sample point = (1 + 12) / 16 = **81.25 %**

```c
CAN1_BTR = (0 << 0) | (11 << 16) | (2 << 20) | (1 << 24);
```

### 3. Transmit node (`CAN1_Transmit`)
- Finds an empty transmit mailbox (`TSR.TME0/1/2`).
- Loads the DLC (`TDT0R`), 8 data bytes (`TDL0R`, `TDH0R`) and the **standard 11-bit ID 0x123** (`TI0R`, bits 31:21).
- Requests transmission (`TI0R.TXRQ = 1`) and waits for `TSR.RQCP0`, **with a timeout** so the code never hangs.
- Checks the result: `TXOK0` = success; `ALST0` = arbitration lost; `TERR0` = bus error.
- On success, prints the frame over USART and increments `data[0]`, so every frame is different.

Frame sent every 1 s: `ID 0x123, DLC 8, data 11 22 33 44 55 66 77 88` (first byte increments).

### 4. Receive node (`CAN1_Receive`)
- Polls `RF0R.FMP0` to see whether a message is pending in FIFO0.
- Reads the ID (`RI0R >> 21`), DLC (`RDT0R`) and data (`RDL0R`, `RDH0R`).
- Releases the FIFO mailbox (`RF0R.RFOM0 = 1`).
- Prints the frame over USART, along with `RF0R` and the error status register `ESR` for debugging.

---

## Debugging story: the bus-off fault

At first the nodes would not communicate and the error counters climbed until the controller went **bus-off**.
Reading `ESR`, `MSR` and `TSR` over USART and in the debugger showed the CAN peripheral was never actually clocked.

**Root cause:** the clock-enable register was defined at the wrong offset, **0x18 (`RCC_APB2ENR`) instead of 0x1C (`RCC_APB1ENR`)**.
CAN1 sits on the APB1 bus, so the write enabled nothing useful.
After correcting the offset, the error status stayed clean and frames flowed in both the TX and RX logs.

---

## What I learned
- CAN controller modes (sleep → initialisation → normal) and the handshake bits (SLAK, INAK)
- Calculating bit timing and the sample point from the peripheral clock
- Mailboxes, FIFOs and acceptance filters
- Reading error registers (ESR, TSR) to diagnose bus problems
- Verifying register addresses against the reference manual (RM0008)

## Tools
STM32CubeIDE · ST-Link V2 · Docklight · STM32F103 Reference Manual (RM0008)

## Author
**Iman Chakraborty** — Embedded Firmware Developer (bare-metal STM32 / ESP32)
GitHub: [amritashreecando-code](https://github.com/amritashreecando-code)
