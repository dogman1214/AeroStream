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

Full CSV with pricing in [`BOM.csv`](BOM.csv).

| Part | Qty | Package | Est. Total (USD) | Link |
| :--- | :---: | :--- | :---: | :--- |
| `ESP32-S3-WROOM-1U-N16R8` | 1 | `ESP32-S3-WROOM-1U` | $5.50 | [DigiKey](https://www.digikey.com/en/products/detail/espressif-systems/ESP32-S3-WROOM-1U-N16R8/16162641) |
| `CS43131-CNZ` | 1 | `QFN-40` | $5.50 | [DigiKey](https://www.digikey.com/en/products/detail/cirrus-logic-inc/CS43131-CNZ/7388594) |
| `TP4056-42-ESOP8` | 1 | `ESOP-8` | $0.20 | [LCSC](https://www.lcsc.com/product-detail/C16581.html) |
| `AP2112K-3.3TRG1` | 1 | `SOT-23-5` | $0.25 | [DigiKey](https://www.digikey.com/en/products/detail/diodes-incorporated/AP2112K-3-3TRG1/4470746) |
| `AP2112K-1.8TRG1` | 1 | `SOT-23-5` | $0.25 | [DigiKey](https://www.digikey.com/en/products/detail/diodes-incorporated/AP2112K-1-8TRG1/4470745) |
| `TXU0304PWR` | 1 | `TSSOP-14` | $0.55 | [DigiKey](https://www.digikey.com/en/products/detail/texas-instruments/TXU0304PWR/14641423) |
| `TXS0102DCTR` | 1 | `SSOP-8` | $0.55 | [DigiKey](https://www.digikey.com/en/products/detail/texas-instruments/TXS0102DCTR/1632642) |
| `PCA9555PW,118` | 1 | `TSSOP-24` | $1.20 | [DigiKey](https://www.digikey.com/en/products/detail/nxp-usa-inc/PCA9555PW-118/735672) |
| `USBLC6-2SC6` | 1 | `SOT-23-6` | $0.35 | [DigiKey](https://www.digikey.com/en/products/detail/stmicroelectronics/USBLC6-2SC6/1040559) |
| `CX3225GB22579D0HEQCC` (`22.5792 MHz 8pF`) | 1 | `SMD 3225-4` | $0.60 | [DigiKey](https://www.digikey.com/en/products/detail/kyocera-avx/CX3225GB22579D0HEQCC/4453872) |
| `AO3401A` | 2 | `SOT-23` | $0.24 | [DigiKey](https://www.digikey.com/en/products/detail/alpha-omega-semiconductor-inc/AO3401A/1855773) |
| `BSS138` | 1 | `SOT-23` | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/onsemi/BSS138/244210) |
| `AO3400A` | 1 | `SOT-23` | $0.12 | [DigiKey](https://www.digikey.com/en/products/detail/alpha-omega-semiconductor-inc/AO3400A/1855772) |
| `B5819W` Schottky Diode | 1 | `SOD-123` | $0.15 | [DigiKey](https://www.digikey.com/en/products/detail/good-ark-semiconductor/B5819W/18648698) |
| `PESD5V0S1BA,115` Bidirectional TVS | 2 | `SOD-323` | $0.40 | [DigiKey](https://www.digikey.com/en/products/detail/nexperia-usa-inc/PESD5V0S1BA-115/1157463) |
| `HRO TYPE-C-31-M-12` | 1 | `USB-C 16P` | $0.45 | [LCSC](https://www.lcsc.com/product-detail/USB-Connectors_Korean-Hroparts-Elec-TYPE-C-31-M-12_C165948.html) |
| `Molex 104031-0811` | 1 | `microSD SMD` | $2.20 | [DigiKey](https://www.digikey.com/en/products/detail/molex/1040310811/2370379) |
| `Same Sky SJ1-3535NG` | 1 | `3.5 mm PTH` | $1.10 | [DigiKey](https://www.digikey.com/en/products/detail/same-sky-formerly-cui-devices/SJ1-3535NG/738699) |
| `Hirose FH12-12S-0.5SH(55)` | 1 | `FPC 12P 0.5 mm` | $1.40 | [DigiKey](https://www.digikey.com/en/products/detail/hirose-electric-co-ltd/FH12-12S-0-5SH-55/1110316) |
| `E-Switch TL2201EEYA` | 3 | `DPDT PTH` | $3.45 | [DigiKey](https://www.digikey.com/en/products/detail/e-switch/TL2201EEYA/1805496) |
| `Omron B3U-1000P` | 4 | `SMD Tact` | $1.80 | [DigiKey](https://www.digikey.com/en/products/detail/aratas-formerly-omron-components/B3U-1000P/1534338) |
| `Omron B3S-1000` | 5 | `SMD Tact` | $2.75 | [DigiKey](https://www.digikey.com/en/products/detail/aratas-formerly-omron-components/B3S-1000/20686) |
| `Omron B3U-3000P` | 5 | `SMD Side-Act` | $2.75 | [DigiKey](https://www.digikey.com/en/products/detail/aratas-formerly-omron-components/B3U-3000P/1534340) |
| `TDK C2012X5R1A156M085AC` (`15 µF 10V X5R`) | 2 | `0805` | $0.40 | [DigiKey](https://www.digikey.com/en/products/detail/tdk/C2012X5R1A156M085AC/3951598) |
| `Murata GRM21BR61A106KE19L` (`10 µF 10V X5R`) | 5 | `0805` | $0.50 | [DigiKey](https://www.digikey.com/en/products/detail/murata-electronics/GRM21BR61A106KE19L/586719) |
| `Murata GRM188R61A475KE15D` (`4.7 µF 10V X5R`) | 2 | `0603` | $0.12 | [DigiKey](https://www.digikey.com/en/products/detail/murata-electronics/GRM188R61A475KE15D/5027562) |
| `Murata GRM188R61A225KE34D` (`2.2 µF 10V X5R`) | 10 | `0603` | $0.50 | [DigiKey](https://www.digikey.com/en/products/detail/murata-electronics/GRM188R61A225KE34D/587056) |
| `Murata GRM188R61A105KA61D` (`1 µF 10V X5R`) | 1 | `0603` | $0.04 | [DigiKey](https://www.digikey.com/en/products/detail/murata-electronics/GRM188R61A105KA61D/587071) |
| `Murata GRM188R71C104KA01D` (`0.1 µF 16V X7R`) | 11 | `0603` | $0.22 | [DigiKey](https://www.digikey.com/en/products/detail/murata-electronics/GRM188R71C104KA01D/587060) |
| `Murata GRM1885C1H8R2DZ01D` (`8.2 pF 50V C0G`) | 2 | `0603` | $0.10 | [DigiKey](https://www.digikey.com/en/products/detail/murata-electronics/GRM1885C1H8R2DZ01D/586927) |
| `Yageo RC0603FR-074R7L` (`4.7 Ω 1%`) | 1 | `0603` | $0.02 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-074R7L/5918374) |
| `Yageo RC0603FR-0722RL` (`22 Ω 1%`) | 2 | `0603` | $0.04 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0722RL/727055) |
| `Yageo RC0603FR-07220RL` (`220 Ω 1%`) | 1 | `0603` | $0.02 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-07220RL/727061) |
| `Yageo RC0603FR-072KL` (`2 kΩ 1%`) | 1 | `0603` | $0.02 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-072KL/727009) |
| `Yageo RC0603FR-074K7L` (`4.7 kΩ 1%`) | 4 | `0603` | $0.08 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-074K7L/727212) |
| `Yageo RC0603FR-075K1L` (`5.1 kΩ 1%`) | 2 | `0603` | $0.04 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-075K1L/727268) |
| `Yageo RC0603FR-0710KL` (`10 kΩ 1%`) | 10 | `0603` | $0.20 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0710KL/726880) |
| `Yageo RC0603FR-0747KL` (`47 kΩ 1%`) | 1 | `0603` | $0.02 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-0747KL/727253) |
| `Yageo RC0603FR-07100KL` (`100 kΩ 1%`) | 4 | `0603` | $0.08 | [DigiKey](https://www.digikey.com/en/products/detail/yageo/RC0603FR-07100KL/726889) |
| `ER-TFT2.79-2` 2.79" IPS Display | 1 | `12-pin 0.5 mm FPC` | $9.50 | [BuyDisplay](https://www.buydisplay.com/2-79-inch-142x428-resolution-ips-tft-lcd-display-nv3007-4-wire-spi) |
| `504050` 3.7 V LiPo Battery | 1 | `50 × 40 × 5 mm` | $6.50 | [eBay](https://www.ebay.com/itm/237201347927) |
| 3D-Printed Enclosure (Case + Caps + Clip) | 1 | Resin/SLA | $14.00 | Custom (`3d model/exports/`) |
| Two-Way Mirror Acrylic Sheet | 1 | Laser-cut | $4.00 | [Canal Plastic](https://www.canalplastic.com/products/see-thru-mirror-acrylic-sheet) |
| `NBK SETS-M3-12` Flat Head Screws | 4 | `M3 × 12 mm` | $0.60 | [DigiKey](https://www.digikey.com/en/products/detail/nbk-america-llc/SETS-M3-12/23315555) |
| 4-Layer PCB | 1 | `92.55 × 55.05 mm` | $12.00 | [JLCPCB](https://jlcpcb.com/) |
| **TOTAL (Est., excl. shipping/tax)** | | | **$80.86** | |

---
