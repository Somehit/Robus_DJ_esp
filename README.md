# Robus_DJ_esp

ESP32 du robot : pont radio entre la télécommande et l'Arduino Mega (Robus_DJ), et les yeux du robot.

| Fichier | Rôle |
|---|---|
| `src/main.cpp` | Le pont : Mega -> manette, manette -> Mega, puis les yeux. Commencer ici. |
| `src/protocole-message/protocole.h/.cpp` | Format des messages (le même sur la Mega et la manette). |
| `src/radio/radio.h/.cpp` | ESP-NOW avec la manette. |
| `src/ecran-yeux/yeux.h/.cpp` | Les deux écrans ronds : yeux normaux qui clignent, yeux contents quand la musique joue. |
| `src/ecran-yeux/yeux_frames.h/.cpp` | Images des yeux, **générées** — ne pas modifier à la main. |
| `tools/png_to_frames.py` | Regénère `yeux_frames` à partir de `frames/*.png` : `python tools/png_to_frames.py frames src/ecran-yeux` |
