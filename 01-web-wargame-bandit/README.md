 # 01 — ESP32 Web Wargame (Bandit-Style)

> [Leia em Português](README.pt-BR.md)

A minimalist educational web wargame hosted on an ESP32 with an I2C OLED display on a breadboard, designed to practice HTTP analysis, route discovery, state validation, and real-time hardware feedback.

## Objective
Simulate a lightweight, isolated web target inside a lab VLAN to practice inspecting HTTP responses, analyzing headers, handling encoded parameters, and enforcing step-by-step access control.

## Hardware & Topology
* **Microcontroller:** ESP32 DevKit mounted on a breadboard
* **Display:** 0.96" I2C OLED (`SSD1306`, address `0x3C`) wired via jumpers (`SDA` on `GPIO 21` / `D21`, `SCL` on `GPIO 22` / `D22`, `GND`, and `3V3`)
* **Indicator:** ESP32 onboard LED (`GPIO 2`) and real-time status updates on the OLED display
* **Network:** Segmented in a dedicated VLAN on a managed switch, isolated from the main network with no public internet exposure
  
## Lab Setup in Action
![ESP32 Web Wargame running with I2C OLED display on breadboard](assets/esp32-oled-wargame-running.jpg)

## Concepts Practiced
* Information disclosure via HTML markup and custom HTTP response headers.
* Handling encoded parameters (Base64) and differentiating `GET` vs. `POST` requests.
* Server-side state/flow enforcement to prevent direct access to subsequent stages.

## Defensive Mitigation
* Strip technical comments, internal routes, and architectural hints from HTTP responses.
* Never expose secrets or tokens in unauthenticated headers or rely on reversible encoding (such as Base64) for access control.
* Enforce authentication and server-side state/authorization checks on every sensitive endpoint.

## Folder Structure
* `firmware/bandit_esp32_oled.ino`: HTTP server firmware and OLED/LED state feedback logic.
* `writeups/walkthrough.md`: High-level progression guide and study notes.
