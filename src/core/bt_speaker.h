#ifndef bt_speaker_h
#define bt_speaker_h

#include "options.h"

#ifndef USE_BT_SPEAKER
#define USE_BT_SPEAKER false
#endif

class BtSpeaker {
  public:
    BtSpeaker() {}
    void begin();
    bool start();
    bool startOnly();  // BT-only boot mod: radio/network init nelkul
    bool stop(bool resumeRadio = true);
    bool toggle();
    bool active() const { return _active; }
    bool started() const { return _started; }
    void loop();
    void setVolume(uint8_t yoradioVolume);
    const char* name() const;
  private:
    bool _started = false;
    bool _active = false;
    uint32_t _lastInfo = 0;
};

extern BtSpeaker btSpeaker;

#endif
