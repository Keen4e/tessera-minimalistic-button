# Minimalistic Button

A minimalist button for switches, lights, input booleans and fans: instead of an icon, only the entity's name is shown above a thin line. When the entity is on, the line glows amber (`theme::MARK_AMBER`); when it is off, the line is grey (`theme::SUBTLE`). The line keeps 20 % margin on each side by default; a tap toggles the entity. No state word (`on`/`off`) is drawn anywhere.

## Set up

1. Add the plugin to a screen in Tessera. The screen builds once.
2. In Layout, place the **Minimalistic Button** tile from the Plugins group.
3. In the inspector, type into the **Entity** field to search and auto-select a switch, light, input boolean or fan. Optionally override the displayed text or change the side margin (default 20 %).

## Tested on

- Guition ESP32-S3-4848S040, 4.0 in, 480 × 480 px, 3 × 5 grid (firmware 0.78.0 / 0.79.0) — five panels in daily use (Bad, Schlafzimmer, Küche, Wohnzimmer, Terrasse), 50 tiles in total.

## Good to know

- The name shown is Home Assistant's friendly name of the entity; the tile's own name is used as a fallback.
- The font steps down automatically so the full name fits without clipping; if it still does not fit, the name wraps to two lines when there is vertical room, otherwise it rolls as a marquee.
- The colour follows the screen's theme roles, so it works in both light and dark look.
