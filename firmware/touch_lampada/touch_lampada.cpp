#include "wled.h"

/*
 * Touch della lampada Livarno.
 *
 * L'uscita del chip touch va e viene mentre il dito resta appoggiato, e WLED
 * legge più tocchi di fila. Qui conta solo il primo fronte: il tocco successivo
 * viene accettato dopo che il segnale è rimasto basso per "pausa-ms" di seguito.
 * Agisce solo sul pulsante 0.
 */
class TouchLampadaUsermod : public Usermod {
  private:
    bool enabled = true;
    uint16_t releaseMs = 400;

    // All'avvio parte "occupato": ignora il chip touch mentre si calibra
    bool busy = true;
    unsigned long lastHigh = 0;

  public:
    void setup() override { lastHigh = millis(); }
    void loop() override {}

    bool handleButton(uint8_t b) override {
      if (!enabled || b != 0) return false;
      if (buttons[b].type != BTN_TYPE_PUSH && buttons[b].type != BTN_TYPE_PUSH_ACT_HIGH) return false;

      const unsigned long now = millis();
      if (isButtonPressed(b)) {
        lastHigh = now;
        if (!busy) {
          busy = true;
          shortPressAction(b);
        }
      } else if (busy && now - lastHigh >= releaseMs) {
        busy = false;
      }
      return true; // esclude la gestione normale, reset a 10 secondi compreso
    }

    void addToConfig(JsonObject& root) override {
      JsonObject top = root.createNestedObject(F("TouchLampada"));
      top[F("attivo")] = enabled;
      top[F("pausa-ms")] = releaseMs;
    }

    bool readFromConfig(JsonObject& root) override {
      JsonObject top = root[F("TouchLampada")];
      bool complete = !top.isNull();
      complete &= getJsonValue(top[F("attivo")], enabled, true);
      complete &= getJsonValue(top[F("pausa-ms")], releaseMs, 400);
      releaseMs = constrain(releaseMs, 50, 3000);
      return complete;
    }
};

static TouchLampadaUsermod touch_lampada;
REGISTER_USERMOD(touch_lampada);
