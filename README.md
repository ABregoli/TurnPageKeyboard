# Pedaliera Bluetooth ESP32 per iPad

Questo progetto utilizza un ESP32 per creare una pedaliera Bluetooth che invia comandi da tastiera a un iPad (o altri dispositivi compatibili BLE).

## 📌 Descrizione

La pedaliera è composta da due pulsanti:

- **Pulsante UP**
- **Pulsante DOWN**

Quando premuti, inviano combinazioni di tasti tramite Bluetooth Low Energy (BLE), simulando una tastiera.

Il dispositivo viene riconosciuto come:

- **Nome:** DIX-PAD
- **Tipo:** Tastiera Bluetooth

## ⚙️ Hardware richiesto

- ESP32 con Bluetooth LE
- 2 pulsanti
- Display OLED SSD1306 128x32 I2C (indirizzo `0x3C`)
- Cavi di collegamento

### Collegamenti

| Componente     | Pin ESP32 |
|----------------|----------|
| Pulsante UP    | GPIO 1   |
| Pulsante DOWN  | GPIO 0   |
| OLED SDA       | GPIO 8   |
| OLED SCL       | GPIO 9   |

I pulsanti vanno collegati **tra GPIO e GND**: il pull-up interno è già attivo e non servono resistenze.

Se invece i pulsanti sono collegati tra GPIO e 3V3, come in `Sketch.pdf`, modifica questa riga in `TurnPageKeyboard.ino`:

```cpp
#define BUTTON_PRESSED HIGH
```

## 🚀 Funzionamento

- Il display mostra le scritte **DW** e **UP** e l'icona Bluetooth, che cambia quando il dispositivo è connesso
- I comandi vengono inviati solo quando il dispositivo è **connesso via Bluetooth**

### Comandi inviati

| Pulsante | Azione |
|----------|--------|
| UP       | `ALT + Freccia SU` |
| DOWN     | `ALT + Freccia GIÙ` |

Questi comandi possono essere usati, ad esempio, per:

- Cambiare slide (presentazioni)
- Scorrere contenuti
- Controllare app musicali o PDF

## 🧠 Logica del codice

I pulsanti vengono letti a ogni ciclo e un nuovo stato è accettato solo se resta stabile per 25 ms (`Button.h`).

Questo garantisce che ogni pressione generi un solo comando, anche tenendo il pedale premuto a lungo.

## 🔧 Librerie utilizzate

- `Arduino.h`
- `HijelHID_BLEKeyboard` (richiede `NimBLE-Arduino`)
- `Adafruit GFX Library`
- `Adafruit SSD1306`

## 📲 Connessione

1. Accendere l’ESP32
2. Aprire le impostazioni Bluetooth su iPad
3. Cercare **"DIX-PAD"**
4. Connettersi

## 🐞 Debug (opzionale)

Il debug seriale (115200 baud) è attivo. Per disabilitarlo, commenta questa riga in `TurnPageKeyboard.ino`:

```cpp
#define _DEBUG
```

## 🕰️ Prima versione

`pedalieraIpad.ino` è la prima versione, senza display. Usa collegamenti diversi: UP su GPIO 4, DOWN su GPIO 3, LED di stato su GPIO 8.
