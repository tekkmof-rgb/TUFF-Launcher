# TUFF Desktop scope — v0.3.0

## Visual direction
Use the approved second concept: near-black purple glass panels, vivid violet edge lighting, TUFF crown mark, large system metric cards, compact left navigation, and distinct Games / Music / Weather / Yandex Maps panels. Keep the layout responsive and avoid fabricated telemetry.

## Requested Windows desktop features
- Floating adaptive Dynamic Island, intended to stay above normal windows.
- Yandex Music embedded in the app and Island media controls.
- Yandex Maps embedded in the app with address search and routes.
- Weather forecast and Island weather summary.
- Game launcher, CPU/GPU/RAM monitoring, RU/EN localization, animations and personalization.

## Excluded
AI features and Minecraft integration.

## Accuracy policy
Never display invented sensor values. Unsupported CPU/GPU telemetry must be shown as unavailable. The current build has real CPU and RAM values; GPU and temperature values remain unavailable until their backends are implemented. The floating Island currently provides the UI shell; media-session and live-weather integrations remain to be implemented.
