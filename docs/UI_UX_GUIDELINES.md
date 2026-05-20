\# UI/UX Display Specification Guidelines



\## 1. Target Hardware Coordinates

\* \*\*Resolution:\*\* 240x240 pixels (Square) or 240x320 pixels (Portrait Aspect).

\* \*\*Color Depth:\*\* 16-bit High Color (RGB565 format; Big Endian).

\* \*\*Refresh Limits:\*\* Maintained via SPI DMA (Direct Memory Access) to achieve ≥30 FPS during transitions.



\---



\## 2. Asset Pipeline \& Pre-Processing Rules

To minimize computation on the ESP32-S3, the companion app must execute asset transformations \*before\* pushing to the Supabase Storage bucket.

\[User Asset] ---> \[App Image Picker] ---> \[Crop to 1:1 or 3:4] ---> \[Downscale to 240x240] ---> \[Upload to Supabase]

### Image Constraints

\* \*\*Dimensions:\*\* Fixed max width of 240px.

\* \*\*Compression:\*\* Progressive JPEG optimization, target file size `< 40 KB` to preserve PSRAM decoding allocation.

\* \*\*Aspect Management:\*\* Fill container with centering. No scaling calculations are performed on-chip.



\---



\## 3. Typography \& UI Layout Hierarchy

Text rendering uses the standard canvas coordinate space starting at top-left `(0,0)`.



| Layer Element | Font Scale / Library | X-Coordinate | Y-Coordinate | Constraints / Alignment |

| :--- | :--- | :--- | :--- | :--- |

| \*\*Status Bar\*\* | GLCD / Font 1 (8px) | 8px | 8px | Right-aligned icons for Wi-Fi strength. |

| \*\*Header / Name\*\* | FreeSans9ptBold | 16px | 32px | Max 14 characters; truncates with "..." |

| \*\*Body Message\*\* | FreeSans12pt | 16px | 64px | Multiline wrapped dynamically at 208px boundary. |

| \*\*Timestamp\*\* | Small Font (8px) | 16px | 224px | Muted tone; bottom-left baseline layout. |



\### Padding \& Margins

\* \*\*Hardware Safe Zone:\*\* 12px absolute margin on all edges to account for physical enclosure overlay offsets.



\---



\## 4. Universal Device Display States

The firmware state machine must transition clean, flicker-free layouts across 5 primary states:



+--------------+          +-------------------+          +--------------------+

| 1. IDLE/WAKE | =======> | 2. RX\_INCOMING    | =======> | 3. DISPLAY\_PAYLOAD |

+--------------+          +-------------------+          +--------------------+

^                            |                             |

| Cleared                    v Error                       v Clear Intent

|                  +-------------------+                   |

+================= | 4. FAULT\_SYSTEM   | <=================+

+-------------------+





\### State Definitions

1\. \*\*IDLE / WAKE STATE:\*\* Displays ambient graphics, time, or an empty inbox symbol. Flag position: $0^\\circ$.

2\. \*\*RX\_INCOMING STATE:\*\* Occurs when the real-time listener registers a payload insert. Shows a loading wheel or download sequence animation.

3\. \*\*DISPLAY\_PAYLOAD STATE:\*\* Renders the text and download image synchronously. Flag position: Driven to $90^\\circ$ via hardware PWM.

4\. \*\*FAULT\_SYSTEM STATE:\*\* Display triggers a clear red banner showing error strings (`ERR\_WIFI\_DISCONNECT`, `ERR\_STORAGE\_404`).



\---



\## 5. Color Palette Reference

Values must be defined in the firmware firmware architecture using native 16-bit hex literals:



\* \*\*Primary Background (Dark):\*\* `#121212` $\\rightarrow$ `0x10A2`

\* \*\*Text Primary (White):\*\* `#FFFFFF` $\\rightarrow$ `0xFFFF`

\* \*\*Accent Alert (Rose):\*\* `#FF2A6D` $\\rightarrow$ `0xF94D`

\* \*\*System Success (Emerald):\*\* `#05FF9B` $\\rightarrow$ `0x07F3`

