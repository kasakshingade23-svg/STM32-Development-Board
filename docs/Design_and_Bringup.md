# Engineering design notes and bring-up plan | Rev A

## 1. Architecture

```
USB-C 5 V (power only)
    │ CC1/CC2 independently terminated to ground by 5.1 kΩ
    ▼
F1 resettable PTC → AP2112K-3.3 LDO → 3V3 rail → STM32G030F6P6
                                                 ├─ PA5 → 1 kΩ → green LED → GND
                                                 ├─ SWDIO / SWCLK / NRST → J2
                                                 ├─ PA0, PA1, PA2/PA3 UART, PA6/7 → J3
                                                 └─ PA4 → J4
```

USB-C is a power-only sink. It is not a USB communications device and does not negotiate PD. Two independent 5.1 kΩ CC pull-downs permit a standard Type-C source to detect the sink regardless of plug orientation. Connector shell and ground pins are tied to board ground.

## 2. MCU selection and clock/reset

STM32G030F6P6: Cortex-M0+, 32 KB Flash, 8 KB RAM, 20-pin TSSOP with 0.65 mm pitch; supports SWD, GPIO, UART, SPI and I2C. TSSOP offers visually inspectable leads and easier hand rework than BGA/QFN. The small program fits the available memory comfortably. HSI16 is the reset-default clock; no external oscillator is needed for LED blinking. No precise clock-dependent USB data is attempted. NRST (pin 6) uses the MCU's internal reset bias, 100 nF to GND, and a normally-open tactile switch to GND. Do not change option bytes or disable SWD unless necessary.

Pin assignments (datasheet table/diagram, TSSOP20):

| MCU pin | Net | Purpose |
|---:|---|---|
| 4 | 3V3 | Digital/analog supply |
| 5 | GND | Supply return |
| 6 | NRST | Reset and debugger reset |
| 7/8 | PA0/PA1 | Expansion GPIO |
| 9/10 | PA2/PA3 | USART2 TX/RX-capable expansion pins |
| 11 | PA4 | Auxiliary GPIO |
| 12 | PA5 | Active-high user LED |
| 13/14 | PA6/PA7 | Expansion GPIO |
| 18 | PA13/SWDIO | Debug data |
| 19 | PA14/SWCLK | Debug clock |
| 1–3, 15–17, 20 | Not connected | Unused pins; marked NC intentionally |

## 3. Power and sizing

- F1 is a 250 mA nominal-hold resettable PTC. Hold current is temperature-dependent and it is **not** a precision instantaneous current limiter; it supplements, not replaces, source current limiting.
- U2 AP2112K-3.3: VIN accepts 5 V nominal, EN tied to the protected input, 3.3 V output, pin 4 internally NC. C1 1 µF ceramic bypass, C2 4.7 µF ceramic output; review effective capacitance/DC bias and the regulator datasheet. C3 100 nF placed close to MCU supply/return, C4 4.7 µF local bulk capacitor.
- Conservative design target: **100 mA maximum total USB input current**, including external GPIO loads. This is a target, not a measured current or an entitlement to higher USB power. MCU steady current depends on its workload and clock; LED is a small load. Leave adequate PTC temperature derating.
- Approximate regulator dissipation at the 100 mA target: (5.0 - 3.3) V × 0.10 A = 0.17 W. At 20 mA it is 34 mW. Do not exploit the regulator's headline 600 mA rating without checking power dissipation, silicon/board thermal resistance, input rating, USB source, fuse and copper.
- Green LED has typical forward voltage near 2.0 V; 1 kΩ gives about (3.3 - 2.0)/1000 = 1.3 mA. Actual LED current/brightness depend on Vf and GPIO output voltage. The firmware drives PA5 high to light the LED.
- Only power from USB or a controlled current-limited bench supply during bring-up. No reverse-current/power multiplexing circuit. Do not inject power on 3V3 headers or connect a programmer's supply output.
- Improvement before production: verify ESD/transient withstand and add appropriately selected TVS protection at the USB and external headers if the operating environment requires it.

## 4. PCB layout and fabrication

Board outline: 40 × 34 mm. All components top side, no via-in-pad. Standard JLCPCB-compatible 2-layer 1.6 mm nominal rigid FR-4; outer layers 1 oz (nominal 35 µm). The CAD stack-up represents an approximate 1.53 mm FR-4 core plus 35 µm copper each side and nominal solder mask. Production laminate thickness/epsilon must be confirmed with fabricator; no controlled impedance requested.

- F.Cu carries component pads, primary routing and ground fill; B.Cu is mostly a ground return plane with some necessary signal crossings. Ground vias connect the copper fills near SMD return pads. Preserve short return paths when revising.
- Signals routed with 0.20 mm nominal traces, short power runs 0.24 mm, minimum clearance checked against 0.20 mm conservative design rule; 0.70 mm through via diameter and 0.30 mm drill (0.20 mm annular ring). Zones use 0.20 mm clearance.
- USB-C connector at edge; F1 and LDO are nearby. C3/C4 are adjacent to MCU; local VDD/GND connections avoid long power loops. SWD routed from MCU to header; external headers separated from the input section.
- Review JLCPCB rules in hardware/STM32_Devboard.kicad_dru. This local KiCad check applies a documented subset of published capabilities, not JLCPCB's actual online CAM review. Standard library footprint outlines may use smaller silkscreen strokes; silkscreen text is 1 mm with 0.15 mm stroke. Inspect CAM preview and ask fabricator if anything is unclear.
- PTH USB-C shell slots generated from the connector's specified footprint; verify the slot drill preview and pin alignment from the current manufacturer's drawing. All symbols/footprints are standard KiCad library parts; there is no need to invent custom symbols for standard devices.
- BOM specifies candidate MPNs. Validate individual supplier stock, footprints, part revisions, effective capacitor capacitance, PTC ratings, switch variant and pin-header lengths before purchase.

## 5. Assembly and staged power-up (proposed procedure)

1. Before ordering, inspect Gerbers (top/bottom copper, soldermask, silkscreen, Edge.Cuts and PTH drill). Verify connector edge, orientation, 40×34 mm outline, no missing copper and slot dimensions. Check DFM.
2. Use ESD precautions, magnification, flux and suitable lead-free solder. For reflow, apply paste with stencil, place parts aligned to pad numbers, and use a paste-/component-qualified temperature profile. For hand soldering, solder small passives, regulator and MCU with a fine tip + flux; use drag soldering and wick for TSSOP; install USB connector and its through-hole shell stakes, then pin headers. Verify LED polarity, MCU pin 1, LDO pin 1, switch and connector seating.
3. Inspect every joint under magnification, especially MCU adjacent pins and USB CC/VBUS contacts. Power disconnected: measure resistance 5V–GND and 3V3–GND; allow capacitors to charge on the meter. Investigate a persistent low-resistance short before power is applied. Confirm continuity across F1.
4. First power-up: no external peripherals or debugger power. Use a bench supply 5.0 V with current limit initially ~50 mA, or a USB current-limited source. Connect supply after identifying ground and the VBUS input; never feed an unknown pin. If supply immediately goes into current limit or IC gets hot, disconnect.
5. Measure voltages using a DMM with ground at J2 pin 3 or J3 pin 2. Expected values: J1 VBUS approximately 5 V; F1 output close to input (small load-dependent drop); C2 or J2 pin 1 approximately 3.3 V; U1 supply approximately 3.3 V; NRST high near 3.3 V when released, low when pressed. Verify no excessive current, heat or unstable regulator output. Check ripple with short oscilloscope ground spring.
6. Connect genuine ST-LINK with common ground, VTref sense, SWDIO, SWCLK, and NRST (see mapping below). Board remains powered by USB; do not connect ST-LINK's supply output. Start with low SWD speed (100–400 kHz) and connect under reset if needed.
7. Build firmware with Arm GCC + Make. Program HEX using STM32CubeProgrammer over SWD; verify the programming and run/reset. LED should be on for 500 ms and off for 500 ms (~1 Hz cycle). Probe PA5 or LED anode with oscilloscope; expect a 3.3 V GPIO waveform with approximately 50% duty cycle at PA5; the LED anode voltage is limited by LED forward voltage.
8. Test reset button, cold boot, both USB-C orientations, debugger reconnect and several minutes of operation. Record supply readings, actual current, oscilloscope frequency and any failures. This document contains **expected**, not measured, values.

### SWD connector J2 (left-to-right on board)

| Pin | Label | Connect to ST-LINK |
|---:|---|---|
| 1 | 3V3 | Target voltage sense / VTref ONLY |
| 2 | DIO | SWDIO |
| 3 | GND | GND |
| 4 | CLK | SWCLK |
| 5 | RST | NRST |

J3 from pin 1: 3V3, GND, PA0, PA1, UART_TX (PA2), UART_RX (PA3), PA6, PA7. J4 from pin 1: PA4, GND. Respect 3.3 V logic and absolute maximum ratings; do not drive inputs when board power is off.

## 6. Common hardware issues

| Symptom | Check |
|---|---|
| No VBUS | USB cable/source; independent CC pull-downs; both connector power contacts; continuity and orientation |
| VBUS present, 3V3 missing | F1, LDO VIN/EN and orientation; shorts at output; capacitor soldering; current-limit behavior |
| 3V3 unstable | C1/C2 correct value/placement; DC bias; supply cable and excessive load; scope ripple |
| SWD cannot connect | VTref, common ground, PA13/PA14 wiring, NRST level, solder bridges; low SWD clock; connect-under-reset |
| Firmware flashes, LED dark | Confirm PA5 output; diode orientation; R3 and D1 joints; check waveform at U1 pin 12 |
| High current/hot part | Remove power immediately; check polarity, solder shorts, incorrect part; isolate power stages |
| Reset intermittent | NRST capacitor, normally-open switch, soldering, debugger reset drive |

## 7. Reference sources and originality

- ST STM32G030x6/x8 datasheet: https://www.st.com/resource/en/datasheet/stm32g030f6.pdf
- ST AN5096 hardware development: https://www.st.com/resource/en/application_note/an5096-getting-started-with-stm32g0-series-hardware-development-stmicroelectronics.pdf
- ST RM0454 reference manual: https://www.st.com/resource/en/reference_manual/rm0454-stm32g0b0-advanced-armbased-32bit-mcus-stmicroelectronics.pdf
- Diodes AP2112 datasheet: https://www.diodes.com/datasheet/download/AP2112.pdf
- GCT USB4125 connector and drawing: https://gct.co/connector/usb4125
- USB-C configuration channel explanation: https://www.ti.com/lit/an/sdaa284/sdaa284.pdf
- JLCPCB capabilities: https://jlcpcb.com/capabilities/Capabilities
- JLCPCB board dimensions/thickness options: https://jlcpcb.com/help/article/pcb-dimensions
- C&K PTS810: https://www.ckswitches.com/media/1476/pts810.pdf
- Lite-On LED product details: https://www.digikey.in/en/products/detail/liteon/LTST-C170KGKT/386777
- Murata chosen 4.7 µF capacitor: https://www.digikey.com/en/products/detail/murata-electronics/GRM21BR71C475KE51L/6606095

The circuit choices derive from the manufacturer datasheets and hardware-design guidelines, but this specific schematic, component arrangement, routing and standalone blink code were generated for this assignment; they are not a copied reference-board layout. Standard KiCad library symbols and footprints are reused. Review independently, correct as needed, and disclose AI assistance where required.
