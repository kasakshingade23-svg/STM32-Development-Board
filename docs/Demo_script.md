# Two-minute walkthrough script (record this yourself)

Use screen recording on your own computer showing the actual KiCad project. Keep the recording near 120 seconds. Edit the script to reflect only the work you have reviewed and verified. Never claim measured results if the board has not been fabricated.

| Time | Show | Suggested narration |
|---|---|---|
| 0:00–0:15 | Project manager or schematic overview | "This is a compact 40 by 34 millimetre STM32 development board using the STM32G030F6P6. I chose a small TSSOP microcontroller with adequate memory and simple SWD debugging, suitable for an uncomplicated embedded prototype." |
| 0:15–0:40 | USB-C and regulator blocks | "USB-C supplies 5 volts only. The CC pins each have a 5.1 kiloohm pull-down for reversible attachment. A resettable PTC provides input overcurrent protection, and the AP2112 converts the input to 3.3 volts. Decoupling capacitors are placed near the regulator and MCU." |
| 0:40–0:57 | MCU, LED and SWD | "The MCU uses its internal 16 megahertz clock. PA5 drives a green LED through a one-kiloohm resistor. The five-pin SWD connector exposes the data, clock, reset, ground, and voltage reference signals. Other GPIO and UART pins are broken out." |
| 0:57–1:23 | PCB Editor, top and bottom, DRC results | "The PCB uses two copper layers and a standard 1.6 millimetre FR-4 fabrication option. I kept the power section near the USB connector and added ground fills and return vias. The project currently passes ERC, PCB DRC and schematic-to-PCB parity checks. The rule file also checks a subset of JLCPCB's published manufacturing limits." |
| 1:23–1:42 | main.c, startup, Makefile | "The firmware enables the GPIOA clock, makes PA5 a push-pull output and uses SysTick for a half-second delay. This should produce one on-off cycle per second. The project includes the build files." |
| 1:42–2:00 | BOM, Gerber folder, bring-up notes | "I exported Gerber and drill files and documented component selection, assembly, power-rail measurements and debugger troubleshooting. Physical bring-up and flash validation remain to be performed. The optional E-ink display was omitted to prioritize the required core board." |

If you compile and flash before recording, replace the corresponding limitation with the actual test result and show evidence. If no hardware is available, keep the proposed bring-up wording.

## Key questions to prepare for

- Why STM32G030F6P6 instead of RP2040? Easy hand assembly with TSSOP, on-chip Flash, internal clock and SWD.
- Why two CC resistors? Detection in both plug orientations.
- Why LDO? Simple low-current load; at 100 mA approximately 170 mW dissipation.
- Why decoupling close to MCU? Lower loop inductance and local transient current support.
- Why ground plane and vias? Shorter return path, lower impedance, and more stable references.
- Why not claim the design is fully tested? Electrical design-rule checks don't replace prototype verification.
