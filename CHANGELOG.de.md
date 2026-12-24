# Changelog

## 0.3.0
- Umbenennung in **Minimalistic Button** (Plugin und Kachel).
- Lange Entitätsnamen werden jetzt bei vorhandener Höhe zweizeilig umgebrochen; ohne Platz läuft der Text als Laufschrift statt abgeschnitten zu werden.
- Echtes WASM-Vorschaumodul für den Editor, damit die Kachel wie auf dem Display gezeichnet wird statt nur ein Platzhalter-Symbol zu zeigen.

## 0.2.1
- Fix: Kacheln, deren Entität über `plugin_entity` gebunden ist, synchronisieren jetzt ebenfalls den Zustand und schalten (Fallback auf `c.entity` / Top-Level-`data`), zusätzlich zur durchsuchbaren `entity`-Option.

## 0.2.0
- Entität wird jetzt über eine durchsuchbare Entitäts-Option gewählt (tippen, suchen, automatisch auswählen) statt über eine feste Entitätsliste der Kachel.
- Der Zustandstext (`on` / `off`) ist aus der Editor-Vorschau entfernt; angezeigt werden nur der Entitätsname und die Linie.

## 0.1.0
- Erste Version: minimalistischer Knopf mit dem Entitätsnamen über einer gelb leuchtenden Unterstreichung (grau bei Aus), 20 % Abstand zu jeder Seite, per Tippen schaltbar.
