# Minimalistic Button

Ein minimalistischer Knopf für Schalter, Lichter, Input-Booleans und Ventilatoren: statt eines großen Icons steht nur der Name der Entität über einer dünnen Linie. Ist die Entität an, leuchtet die Linie gelb/bernstein (`theme::MARK_AMBER`); ist sie aus, ist die Linie grau (`theme::SUBTLE`). Standardmäßig hat die Linie 20 % Abstand zu jeder Seite; ein Tippen schaltet die Entität. Ein Zustandswort (`on`/`off`) wird nirgends angezeigt.

## Einrichtung

1. Das Plugin in Tessera zu einem Bildschirm hinzufügen. Der Bildschirm wird einmal gebaut.
2. Im Layout die Kachel **Minimalistic Button** aus der Plugins-Gruppe platzieren.
3. Im Inspektor ins Feld **Entität** tippen, um einen Schalter, ein Licht, einen Input-Boolean oder einen Ventilator zu suchen und automatisch auszuwählen. Optional den angezeigten Text überschreiben oder den Randabstand ändern (Standard 20 %).

## Getestet auf

- Guition ESP32-S3-4848S040, 4,0 Zoll, 480 × 480 px, 3 × 5-Raster (Firmware 0.78.0 / 0.79.0) — fünf Panels im täglichen Betrieb (Bad, Schlafzimmer, Küche, Wohnzimmer, Terrasse), insgesamt 50 Kacheln.

## Gut zu wissen

- Angezeigt wird der Friendly Name der Entität aus Home Assistant; als Fallback dient der Kachelname.
- Die Schriftgröße passt sich automatisch an; reicht das nicht, wird der Name bei vorhandener Höhe zweizeilig umgebrochen, sonst als Laufschrift gezeigt.
- Die Farben folgen den Theme-Rollen und funktionieren sowohl im hellen als auch im dunklen Look.
