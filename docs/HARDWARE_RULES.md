# Hardware Constraints & Pinout Rules

## Module: ESP32-S3-WROOM-1-N16R8 (16MB Octal Flash, 8MB Octal PSRAM)

The ESP32-S3 N16R8 variant uses **Octal SPI** for both its embedded Flash and PSRAM to achieve high data throughput. Because of this, several GPIO pins are physically wired inside the module package to the memory chips. 

**Using these reserved pins for general GPIO (buttons, displays, motors) will cause boot failures, PSRAM corruption, and system crashes.**

### 🛑 Strictly Reserved Pins (DO NOT USE)
*   **GPIO 26 to GPIO 32**: Reserved for primary SPI0/SPI1 bus (Flash / PSRAM).
*   **GPIO 33 to GPIO 37**: Reserved for Octal SPI data lines (SPID4, SPID5, SPID6, SPID7) and the Data Strobe (SPIDQS).

### ⚠️ Strapping Pins (Use with Caution)
These pins determine the boot mode of the ESP32-S3. Be careful if you pull them high or low externally.
*   **GPIO 0**: Must be HIGH during boot (normal execution).
*   **GPIO 3**: JTAG / Strapping.
*   **GPIO 45**: VDD_SPI voltage selection.
*   **GPIO 46**: Boot mode strapping.

### ✅ Recommended Safe Pins
For connecting the Rotary Encoder, SPI Display, and Motor Driver, stick to the following safe GPIO ranges:
*   **GPIO 4 to 21**
*   **GPIO 38 to 44**
*   **GPIO 47, 48**

*(Refer to `firmware/include/pin_config.h` for the exact mapped assignments and compiler-enforced safety checks).*
