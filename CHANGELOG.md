# Changelog

## 0.4.1
- Repository layout fix: all plugin files now live at the top level (matching `path: .` in the community listing); no nested copy remains.

## 0.4.0
- Fix: the underline's side margin is now `inset` % from **each** edge (default 20 % per side) instead of half that.
- Documented the boards used for testing in the README.
- store.png generated with Tessera's `tools/store_image.py`.

## 0.3.0
- Renamed to **Minimalistic Button** (plugin and tile).
- Long entity names now wrap to two lines when vertical room allows; when there is no room, they roll as a marquee instead of being clipped.
- Real WASM preview module for the editor, so the tile renders like on the glass instead of showing a placeholder.

## 0.2.1
- Fix: a tile whose entity was bound through `plugin_entity` now also syncs its state and toggles (fallback to `c.entity` / top-level `data`), alongside the searchable `entity` option.

## 0.2.0
- The entity is now chosen through a searchable entity option (type to search, auto-select) instead of a fixed entity list on the tile.
- Removed the state word (`on` / `off`) from the editor's preview; only the entity's name and the line are shown.

## 0.1.0
- First version: a minimalist button with the entity's name above a glowing amber underline (grey when off), 20 % inset on each side, tap to toggle.
