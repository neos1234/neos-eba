# Bosch eBike for Tessera

Tessera tile for displaying entities from the `ha-bosch-ebike` Home Assistant integration.

## Displayed values
- Battery state of charge
- Odometer
- Bike connection state
- Charger connection state
- Last-seen value

Read-only: this plugin does not establish a Bluetooth connection to the bike.

## Setup
1. Add the plugin to a Tessera screen.
2. Place **Bike status** from the Plugins tile group.
3. In the tile inspector, select the five matching entities from Home Assistant.
4. Save and build the screen.

Entity IDs differ between installations; select the actual entities in your HA instance.

## Compatibility
Uses Tessera plugin API 0.15 (entity options). The screen must run a Tessera core supporting this API.
The JC4827W543 firmware in the Bosch repository is a separate ESPHome dashboard, not Tessera firmware.

Before publishing, replace `your-github-name` in `tessera-plugin.yaml`.
