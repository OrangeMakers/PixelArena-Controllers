# Security Policy

## Supported Versions

This project currently supports the latest commit on master/main.

## Reporting a Vulnerability

Please open a private security advisory in GitHub Security, or contact the maintainers before public disclosure.

## Security Notes

- This firmware acts as a BLE HID keyboard.
- It does not include Wi-Fi networking or telemetry code.
- BLE names are randomized with a short chip-ID suffix.
- A pairing window timeout limits discoverability when no device has connected.
