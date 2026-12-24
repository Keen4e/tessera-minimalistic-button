# Changelog

## 0.3.0
- Renamed to **Minimalistic Button** (plugin and tile).
- Long entity names now wrap to two lines when vertical room allows; when there is no room, they roll as a marquee instead of being clipped.
- Real WASM preview module for the editor, so the tile renders like on the glass instead of showing a placeholder.

## 0.2.1
- Fix: a tile whose entity was bound through `plugin_entity` now also syncs its state and toggles (fallback to `c.entity` / top-level `data`), alongside the searchable `entity` option.

## 0.2.0
- Entität wird jetzt über eine durchsuchbare Entitäts-Option gewählt (tippen, suchen, automatisch auswählen) statt über eine feste Entitätsliste der Kachel.
- Der Zustandstext (`on` / `off`) ist aus der Editor-Vorschau entfernt; angezeigt werden nur der Entitätsname und die Linie.

## 0.1.0
- First version: a minimalist button with the entity's name above a glowing amber underline (grey when off), 20 % inset on each side, tap to toggle.
