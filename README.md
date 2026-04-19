# Pedaliera Bluetooth ESP32 per iPad

Questo progetto utilizza un ESP32 per creare una pedaliera Bluetooth che invia comandi da tastiera a un iPad (o altri dispositivi compatibili BLE).

## 📌 Descrizione

La pedaliera è composta da due pulsanti:

- **Pulsante UP**
- **Pulsante DOWN**

Quando premuti, inviano combinazioni di tasti tramite Bluetooth Low Energy (BLE), simulando una tastiera.

Il dispositivo viene riconosciuto come:

- **Nome:** Pedaliera DIX
- **Tipo:** Tastiera Bluetooth

## ⚙️ Hardware richiesto

- ESP32
- 2 pulsanti (collegati a GND con pull-up interno)
- 1 LED di stato
- Cavi di collegamento

### Collegamenti

| Componente     | Pin ESP32 |
|----------------|----------|
| Pulsante UP    | GPIO 4   |
| Pulsante DOWN  | GPIO 3   |
| LED            | GPIO 8   |

## 🚀 Funzionamento

- Quando il dispositivo è **connesso via Bluetooth**:
  - Il LED si spegne
  - I pulsanti inviano comandi

- Quando **non è connesso**:
  - Il LED resta acceso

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

Il firmware utilizza una semplice macchina a stati per evitare input multipli non voluti:

- **Stato 0:** Attesa input
- **Stato 1 / 4:** Gestione pressione e rilascio pulsanti

Questo garantisce che ogni pressione generi un solo comando.

## 🔧 Librerie utilizzate

- `Arduino.h`
- `HijelHID_BLEKeyboard`

## 📲 Connessione

1. Accendere l’ESP32
2. Aprire le impostazioni Bluetooth su iPad
3. Cercare **"Pedaliera DIX"**
4. Connettersi

## 🐞 Debug (opzionale)

Per abilitare il debug seriale:

```cpp
#define _DEBUG