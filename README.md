# STM32 Mini Development Board — Rev A

A compact 40 × 34 mm, 2-layer development board for the hardware engineer take-home assignment. The schematic and PCB target STM32G030F6P6 (Cortex-M0+, 32 KB Flash, 8 KB SRAM). USB-C provides 5 V power only; the AP2112 produces 3.3 V. Firmware uses the internal 16 MHz oscillator and blinks the onboard active-high green LED on PA5. Programming/debugging is via SWD.

## Status and limitations

- KiCad 10.0.8 schematic ERC: 0 errors, 0 warnings.
- PCB DRC: 0 errors, 0 warnings, 0 unconnected items, 0 schematic-parity issues; JLCPCB-derived rule subset also passes.
- Schematic and PCB are editable; standard KiCad symbols and footprints used (no custom library necessary).
- Gerbers and Excellon drill files exported from the checked design; final manufacturer CAM/DFM review not performed.
- Bare-metal firmware source, startup and linker file provided. Host C syntax check passed; ARM target compilation and actual flashing were **not** performed because the cross-toolchain and physical board were not available.
- No physical board has been assembled or powered up. All bring-up readings are expected values, not measured results.
- Optional 3.2-inch E-ink interface is deliberately not implemented. USB data, USB PD, external oscillator, dedicated ESD protection, and external power injection are not supported.
- This is an AI-assisted draft for the candidate to review, validate, explain, and modify. Disclose assistance according to the employer's requirements. Do not present unperformed tests as completed work.

## Browse the project

| Directory | Contents |
|---|---|
| hardware/ | KiCad project, schematic, routed PCB, JLCPCB-derived custom DRC rules |
| firmware/ | C application, assembly startup, linker script, Makefile |
| manufacturing/ | BOM, placement CSV, Gerbers and drill files |
| docs/ | Schematic PDF, PCB top/bottom plots, engineering rationale, bring-up checklist, demo script |
| checks/ | Actual KiCad ERC/DRC reports and firmware validation status |

1. Install [KiCad](https://www.kicad.org/download/) 10 (the saved PCB uses the version 10 file format); install its standard symbol and footprint libraries. The 3D model library is optional.
2. Extract the complete archive. Open `hardware/STM32_Devboard.kicad_pro` from KiCad Project Manager.
3. Open Schematic Editor, inspect the five functional blocks, then **Inspect → Electrical Rules Checker**.
4. Open PCB Editor. Press **B** to refill copper zones; **Inspect → Design Rules Checker**, enable schematic parity, and run. Ensure project rule file resides beside the project.
5. Use **View → 3D Viewer** to check connector orientation and body clearance (install the standard 3D models if absent). For manufacture, view all Gerber layers and drill file in Gerber Viewer; verify the USB connector sits at the correct board edge.
6. Read `docs/Design_and_Bringup.md` and compare the symbols/pads against manufacturer tables before ordering.

## Firmware build

Install [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) and GNU Make, then:

```sh
cd firmware
make
```

Expected artifacts: `build/blink.elf`, `build/blink.hex`, `build/blink.bin`. Flash using ST-LINK + STM32CubeProgrammer over SWD. The binary load address is 0x08000000; the HEX file already encodes addresses. See the bring-up document before connecting the debugger.

Alternative for beginners: Create a new STM32CubeIDE MCU project for **STM32G030F6P6**. Enable HSI, configure PA5 as GPIO_Output, keep Serial Wire debug enabled, build with HAL. In the generated while loop add HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5); HAL_Delay(500);. Use CubeIDE's generated clock and startup files, not a mixture of the standalone startup files.

## Manufacturing

Standard JLCPCB rigid FR-4, two layers, 1.6 mm nominal, 1 oz external copper, standard green solder mask, lead-free HASL (or ENIG if desired), routed outline. No impedance-control requirement. The exact laminate/stack-up values and component current availability should be checked at order time. Upload only the contents of manufacturing/gerbers/ as a ZIP to fabrication service and inspect its preview/DFM before approving. The included placement CSV is from KiCad's general export, not a preapproved JLCPCB assembly-order file; component-library IDs/orientations would need independent PCBA verification.

## GitHub

A local Git repository and meaningful commits are included. The GitHub remote has not been published. After checking your assignment's AI-use policy and reviewing the design, create an empty GitHub repository (private if the employer requires it), open a terminal at this folder, and run:

```sh
git status
git log --oneline
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git
git branch -M main
git push -u origin main
```

Replace the placeholder URL with your own repository. Make your own genuine review and verification commits; record your two-minute screen walkthrough using docs/Demo_script.md and attach the video or a permitted share link.
