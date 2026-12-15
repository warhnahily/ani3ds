# 3DS WiFi Manager — Y2K Edition

A New Nintendo 3DS homebrew prototype for organizing Wi-Fi profiles with a Y2K-inspired dual-screen interface.

## Included in this build

- Neon cyan / pink interface with animated header pulse.
- Dual-screen UI, buttons and touch navigation.
- Local library for up to 64 profiles (the system's native Wi-Fi storage still has its own three-slot limit).
- Manual profile entry using the Nintendo software keyboard.
- Profile listing and deletion.
- Parser for common Wi-Fi QR payload strings.

## Not yet implemented

- Live camera capture and QR decoding. The QR screen is currently a placeholder; the parser alone does not scan images.
- Applying profiles to Nintendo's protected native Wi-Fi slots or connecting automatically. Profiles are currently stored in the application's own SD-card database. Use System Settings to configure the actual connection.
- Password encryption. Credentials are stored without encryption on the SD card. The database uses hex encoding for file-format safety, but this is trivially reversible. Do not save networks whose credentials must remain private.

## Build and download

The GitHub Actions workflow builds a 3DSX and packages a CIA with devkitPro, bannertool and makerom. Run the workflow from the wifi-manager-y2k branch. The resulting 3ds-wifi-manager artifact contains the CIA, 3DSX, checksums and toolchain versions.

## Install

Copy the CIA to the SD card and install it with FBI. This is a prototype and has not been hardware-tested yet.

## Controls

- HOME: A = profile library, B = QR scanner screen, X = add manually, Y = About.
- Library: D-pad = select, A = details, Y = delete, X = add manually, B = back.
- Add manually: A = enter SSID and password, B = back.
- START = return home.

## License

The project is distributed under GPL-3.0-or-later.

The banner artwork is supplied as a standard RGB PNG for bannertool compatibility.
