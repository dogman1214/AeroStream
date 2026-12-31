# AeroStream (AS-01)

**AeroStream** is a pocketable, Y2K-inspired lossless Digital Audio Player (DAP) built around an **ESP32-S3-WROOM-1U** and a **Cirrus Logic CS43131** DAC/headphone amp. I wanted to mimic the aesthetic of the Sony NW A-### MP3 players, with the screen hidden under the seamless mirror body. It plays music from a MicroSD card with physical controls. This is offline only, with an expected battery life of around 12 hours. Pretty good if you ask me.
---

## Why I Made This
So I noticed that the market of MP3 players was saturated with iPhone-like slop, just a big screen (basically a phone), which had no incentives over not using my current phone. The market for used Sony MP3 players is extremely inflated in price, and there aren't many DAP that aren't screen-oriented, the only example being Fiio Snowsky Echo. I wanted the type of DAP like the Sony MP3 players, so I mimicked that design. Also, this is going to be semi-affordable, aiming for a price of under $100.

### How to use it

Although the firmware isn't tested yet, as I don't have the physical product yet, I'm aiming to have a d-pad to navigate the main menus, which is playlist browsing and all the settings, with the EQ button and Back button to assist. There are 3 toggle switches: 1 for power, the other two for shuffle and repeat settings. There is a series of buttons on the top for volume, pause/play, skip/prev, and a microSD card slot on the top. To load songs you just make folders in the microSD card per playlist, and load them with songs. Im aiming for it to be pretty simple and intuitive.
---

## Pictures

### 3D Model (Front)
![AeroStream 3D Model Front](docs/images/3d-model.png)

### 3D Model (Back, has a detachable pocket clip)
![AeroStream 3D Model Back](docs/images/3d-model-back.png)

### PCB 
![AeroStream PCB Top](docs/images/pcb-layout.png)
![AeroStream PCB Bottom](docs/images/pcb-back.png)

### Schematic
![AeroStream Schematic](docs/images/schematic.svg)

---

## Specs

- **MCU:** `ESP32-S3-WROOM-1U-N16R8` 
- **DAC / Amp:** `CS43131-CNZR` 
- **Display:** `ER-TFT2.79-2` (`142 × 428` NV3007 IPS) 
- **Storage:** MicroSD card
- **Controls:** 14 user buttons/toggles
- **Power:** `504050` 1S LiPo
- **PCB:** `92.55 × 55.05 mm`, 4-layer (`F.Cu`, `In1.Cu`, `In2.Cu`, `B.Cu`). Latest design is the AeroStream_Ribbon_V2.
- **Enclosure:** Printable STL and STEP files provided. Consists of two pieces of the case and numerous pieces for small buttons (and the clip as well).
- **Manufacturing Files:** [`PCB/AeroStream/gerbers.zip`](PCB/AeroStream/gerbers.zip), [`PCB/AeroStream/AeroStream_Ribbon_V2.step`](PCB/AeroStream/AeroStream_Ribbon_V2.step), and [`BOM.csv`](BOM.csv)

---


## Bill of Materials (BOM)

> *Verify LCSC/DigiKey stock, exact voltage ratings, and part footprints before ordering.*

| Ref(s) | Qty | Part / Value | Package / Footprint | Notes |
| :--- | :---: | :--- | :--- | :--- |
| `U1` | 1 | `ESP32-S3-WROOM-1U-N16R8` | `ESP32-S3-WROOM-1U` | Wi-Fi/BT disabled in firmware (no ext. antenna) |
| `U5` | 1 | `CS43131-CNZR` | `QFN-40` | 32-bit DAC + Class-H headphone amp |
| `U2` | 1 | `TP4056-42-ESOP8` | `ESOP-8` | 1S LiPo charger (`R4 = 2 kΩ` → ~0.6 A) |
| `U3` | 1 | `AP2112K-3.3` | `SOT-23-5` | 3.3 V / 600 mA LDO |
| `U4` | 1 | `AP2112K-1.8` | `SOT-23-5` | 1.8 V / 600 mA LDO |
| `U6` | 1 | `TXU0304PW` | `TSSOP-14` | Unidirectional I²S / INT level shifter |
| `U7` | 1 | `TXS0102DCT` | `SSOP-8` | Bidirectional I²C level shifter |
| `U8` | 1 | `PCA9555PW` | `TSSOP-24` | 16-bit I²C I/O expander (`0x20`) |
| `U9` | 1 | `USBLC6-2SC6` | `SOT-23-6` | USB-C ESD protection |
| `Y1` | 1 | `22.5792 MHz` crystal | `SMD 3225-4` | **Use `C_L = 6–7 pF`** (CS43131 spec: `5–8 pF`) |
| `Q1`, `Q3` | 2 | `Q_PMOS` (e.g. `AO3401A` / `SI2301CDS`) | `SOT-23` | **Logic-level P-MOSFET** (load-share & power switch) |
| `Q2` | 1 | `BSS138` | `SOT-23` | Inverting MOSFET for CS43131 `*RESET` |
| `Q_BL` | 1 | `2N7002` *(swap → `AO3400A`)* | `SOT-23` | Backlight low-side PWM switch |
| `D1` | 1 | `SS14` / `B5819W` (`≥ 1 A` Schottky) | `SOD-123` | Load-sharing OR diode |
| `D2`, `D3` | 2 | `5 V < 15 pF` Bidirectional TVS (e.g. `PESD5V0S1BB`) | `SOD-323` | **Must be bidirectional** for Class-H swing |
| `J2` | 1 | `HRO TYPE-C-31-M-12` | `USB-C 16P` | Charging + native USB-C data/flashing |
| `J3` | 1 | `Molex 104031-0811` | `microSD SMD` | Push-pull slot with card-detect switch |
| `J4` | 1 | `CUI SJ1-3535NG` | `3.5 mm Horiz. PTH` | Stereo headphone output |
| `J5` | 1 | `Hirose FH12-12S-0.5SH` | `FPC 12P 0.50 mm` | Bottom-contact ZIF for display |
| `J1` | 1 | `BAT_SOLDER_PADS` | `SMD 2P (2.4 × 3.2 mm)` | No part to buy — solder battery leads here |
| `DISP` | 1 | `ER-TFT2.79-2` (`NV3007` 2.79" IPS) | Bare 12-pin FPC | BuyDisplay `142 × 428` bar display |
| `BAT` | 1 | `504050` 1S LiPo (protected) | Pouch cell | `~50 × 40 × 5 mm`, ~`1000 mAh` |
| `POWER1`, `SW_SHUFFLE1`, `SW_REPEAT1` | 3 | `E-Switch TL2201EEYA` | `DPDT PTH` | Latching tactile switches |
| `BTN_UP1`, `DOWN1`, `LEFT1`, `RIGHT1`, `CENTER1` | 5 | `Omron B3S-1000` | `SMD Tact` | Full-circle D-pad |
| `BTN_PREV1`, `PLAY1`, `SKIP1`, `VOL_UP1`, `VOL_DOWN1` | 5 | `Omron B3U-3000P` | `SMD Side-act` | Top-rail keys |
| `BTN_EQ1`, `BACK1`, `BOOT1`, `RST1` | 4 | `Omron B3U-1000P` | `SMD Tact` | Faceplate EQ/BACK + rear BOOT/RST |
| `C12`, `C14` | 2 | `15 µF` `10 V+` X5R/X7R | `0805` | CS43131 `FILT+` / `FILT-` |
| `C3`, `C4`, `C28`, `C30`, `C34` | 5 | `10 µF` ceramic | `0805` | Rail / battery bulk decoupling |
| `C10`, `C33` | 2 | `4.7 µF` ceramic | `0603` | `VSYS` / `VBUS` decoupling |
| `C1`, `C2`, `C8`, `C9`, `C13`, `C15`–`C19` | 10 | `2.2 µF` X5R/X7R | `0603` | LDO output & CS43131 charge-pump caps |
| `C5` | 1 | `1 µF` ceramic | `0603` | `ESP32-S3` `EN` RC delay |
| `C6`, `C7`, `C11`, `C22`–`C27`, `C29`, `C31` | 11 | `0.1 µF` ceramic | `0603` | Local IC decoupling |
| `C20`, `C21` | 2 | `8.2 pF` C0G *(or `6.8 pF`)* | `0603` | Crystal load caps (match `Y1` `C_L`) |
| `R_BL` | 1 | `15 Ω` *(swap → `4.7 Ω`)* | `0603` | Display backlight current limit |
| `R10`, `R17` | 2 | `22 Ω` | `0603` | USB series damping |
| `R21` | 1 | `220 Ω` | `0603` | Reset button current limit |
| `R4` | 1 | `2 kΩ` | `0603` | `TP4056` `PROG` (~0.6 A) |
| `R22`–`R25` | 4 | `4.7 kΩ` | `0603` | I²C pull-ups (`3.3 V` & `1.8 V`) |
| `R1`, `R2` | 2 | `5.1 kΩ` | `0603` | USB-C `CC1`/`CC2` pull-downs |
| `R3`, `R7`–`R9`, `R11`, `R12`, `R16`, `R18`–`R20` | 10 | `10 kΩ` | `0603` | Pull-ups / pull-downs (SD, EN, BOOT, INT, Q2) |
| `R6` | 1 | `47 kΩ` | `0603` | CS43131 `*RESET` pull-up (`+1V8`) |
| `R5`, `R13`–`R15` | 4 | `100 kΩ` | `0603` | Load-share, power switch, `/BAT_ADC` divider |
| Hardware | 4 | `M3` screws | — | Case enclosure fasteners |
| Front sheet | 1 | `0.55 mm` two-way mirror sheet | Laser-cut | Dead-front faceplate (no screen cutout) |

---

## Credits

- **Datasheets & Reference Designs:** Cirrus Logic (`CS43131`), Espressif (`ESP32-S3-WROOM-1U`), Texas Instruments (`TXU0304`, `TXS0102`), NXP (`PCA9555`), Microchip AN1149 (USB/battery load sharing), EastRising / BuyDisplay (`ER-TFT2.79-2`), Hirose (`FH12-12S-0.5SH`), Molex (`104031-0811`).
- **Tools:** KiCad 10, Blender, VS Code + PlatformIO.
