# Walkthrough — Project 01 (Web Wargame)

This guide outlines the logic behind each stage of the lab at a high level without providing ready-made solutions or attack commands.

## Setup
1. Power the ESP32 on the breadboard via USB inside your lab VLAN and note the local IP address displayed on the OLED screen (`0x3C`).
2. Use analysis tools strictly within this authorised, isolated environment.

## Stage Progression
* **Entry (`/`) & Level 0 (`/level0`):** Introduce sequential navigation and the difference between visually rendered web pages and the raw document returned by the server.
* **Level 1 (`/level1`):** Explores metadata in HTTP response headers, emphasising the need to inspect full responses beyond the HTML body.
* **Level 2 (`/level2`):** Covers submitting parameters via `GET` or `POST` and distinguishes format encoding (Base64) from cryptographic security or authentication.
* **Level 3 (`/level3`):** Demonstrates server-side prerequisite state verification before unlocking the final resource and updating the physical OLED/LED indicator.

## Key Takeaways
* Minor information disclosure and weak state validation flaws are common in embedded web interfaces when routes and state transitions are not properly reviewed.
* Pairing server state transitions with physical hardware indicators makes the relationship between HTTP requests and device behaviour immediately visible.****
