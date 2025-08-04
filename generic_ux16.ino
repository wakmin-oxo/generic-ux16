// arduino-pico 4.4.4
#define SERIAL_RX_BUFFER_SIZE 256 // 希望するRXバッファサイズ
#define SERIAL_TX_BUFFER_SIZE 256 // 希望するTXバッファサイズ
#include <Arduino.h> // この行は、#defineステートメントの*後*にあること

#include <Adafruit_TinyUSB.h>
#include <Adafruit_NeoPixel.h>
#define DIN_PIN 16      // NeoPixel の出力ピン番号はGP16
#define LED_COUNT 1     // LEDの連結数
Adafruit_NeoPixel pixels(LED_COUNT, DIN_PIN, NEO_GRB + NEO_KHZ800);
void ledOn(byte r,byte g,byte b){
  pixels.clear();
  pixels.setPixelColor(0, pixels.Color(r, g, b));
  pixels.show();
}
// Tools > USB Stack -> Adafruit TinyUSB
#include <MIDI.h>
const int SysEx_Max=512;
// カスタムMIDI設定構造体を定義
namespace custom_midi_settings {
  struct Settings : public midi::DefaultSettings
  {
    static const unsigned SysExMaxSize = SysEx_Max;
    static const long BaudRate = 31250; // MIDIボーレートを定義
  };
}

Adafruit_USBD_MIDI usb_midi;
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usb_midi, USB);
MIDI_CREATE_CUSTOM_INSTANCE(HardwareSerial, Serial1, DIN, custom_midi_settings::Settings);


void setup() {
  pixels.begin();
  ledOn(0, 16, 0);
  Serial1.setFIFOSize(RX_BUFFERSIZE);

  USB.begin(MIDI_CHANNEL_OMNI);
  DIN.begin(MIDI_CHANNEL_OMNI);
  USB.turnThruOff();
  DIN.turnThruOff();
  
  USB.setHandleNoteOff(UD_NoteOff);
  USB.setHandleNoteOn(UD_NoteOn);
  USB.setHandleAfterTouchPoly(UD_PAT);
  USB.setHandleControlChange(UD_CC);
  USB.setHandleProgramChange(UD_PC);
  USB.setHandleAfterTouchChannel(UD_CAT);
  USB.setHandlePitchBend(UD_PB);
  USB.setHandleSystemExclusive(UD_SysEx);
  USB.setHandleTimeCodeQuarterFrame(UD_TCQF);
  USB.setHandleSongPosition(UD_SongPos);
  USB.setHandleSongSelect(UD_SongSel);
  USB.setHandleTuneRequest(UD_TuneReq);
  USB.setHandleClock(UD_Clock);
  USB.setHandleStart(UD_Start);
  USB.setHandleContinue(UD_Continue);
  USB.setHandleStop(UD_Stop);
  USB.setHandleActiveSensing(UD_AS);
  USB.setHandleSystemReset(UD_Reset);

  DIN.setHandleNoteOff(DU_NoteOff);
  DIN.setHandleNoteOn(DU_NoteOn);
  DIN.setHandleAfterTouchPoly(DU_PAT);
  DIN.setHandleControlChange(DU_CC);
  DIN.setHandleProgramChange(DU_PC);
  DIN.setHandleAfterTouchChannel(DU_CAT);
  DIN.setHandlePitchBend(DU_PB);
  DIN.setHandleSystemExclusive(DU_SysEx);
  DIN.setHandleTimeCodeQuarterFrame(DU_TCQF);
  DIN.setHandleSongPosition(DU_SongPos);
  DIN.setHandleSongSelect(DU_SongSel);
  DIN.setHandleTuneRequest(DU_TuneReq);
  DIN.setHandleClock(DU_Clock);
  DIN.setHandleStart(DU_Start);
  DIN.setHandleContinue(DU_Continue);
  DIN.setHandleStop(DU_Stop);
  DIN.setHandleActiveSensing(DU_AS);
  DIN.setHandleSystemReset(DU_Reset);

}


void UD_NoteOff(byte channel, byte note, byte velocity){DIN.sendNoteOff(note, velocity, channel);}
void UD_NoteOn(byte channel, byte note, byte velocity){DIN.sendNoteOn(note, velocity, channel);}
void UD_PAT(byte channel, byte note, byte pressure){DIN.sendPolyPressure(note, pressure, channel);}
void UD_CC(byte channel, byte number, byte value){DIN.sendControlChange(number, value, channel);}
void UD_PC(byte channel, byte number){DIN.sendProgramChange(number, channel);}
void UD_CAT(byte channel, byte pressure){DIN.sendAfterTouch(pressure, channel);}
void UD_PB(byte channel, int bend){DIN.sendPitchBend(bend, channel);}
void UD_SysEx(byte * array, unsigned size){DIN.sendSysEx(size, array, true);}
void UD_TCQF(byte data){DIN.sendTimeCodeQuarterFrame(data);}
void UD_SongPos(unsigned beats){DIN.sendSongPosition(beats);}
void UD_SongSel(byte songNumber){DIN.sendSongSelect(songNumber);}
void UD_TuneReq(void){DIN.sendTuneRequest();}
void UD_Clock(void){DIN.sendRealTime(midi::Clock);}
void UD_Start(void){DIN.sendRealTime(midi::Start);}
void UD_Continue(void){DIN.sendRealTime(midi::Continue);}
void UD_Stop(void){DIN.sendRealTime(midi::Stop);}
void UD_AS(void){DIN.sendRealTime(midi::ActiveSensing);}
void UD_Reset(void){DIN.sendRealTime(midi::SystemReset);}

void DU_NoteOff(byte channel, byte note, byte velocity){USB.sendNoteOff(note, velocity, channel);}
void DU_NoteOn(byte channel, byte note, byte velocity){USB.sendNoteOn(note, velocity, channel);}
void DU_PAT(byte channel, byte note, byte pressure){USB.sendPolyPressure(note, pressure, channel);}
void DU_CC(byte channel, byte number, byte value){USB.sendControlChange(number, value, channel);}
void DU_PC(byte channel, byte number){USB.sendProgramChange(number, channel);}
void DU_CAT(byte channel, byte pressure){USB.sendAfterTouch(pressure, channel);}
void DU_PB(byte channel, int bend){USB.sendPitchBend(bend, channel);}
void DU_SysEx(byte * array, unsigned size){USB.sendSysEx(size, array, true);}
void DU_TCQF(byte data){USB.sendTimeCodeQuarterFrame(data);}
void DU_SongPos(unsigned beats){USB.sendSongPosition(beats);}
void DU_SongSel(byte songNumber){USB.sendSongSelect(songNumber);}
void DU_TuneReq(void){USB.sendTuneRequest();}
void DU_Clock(void){USB.sendRealTime(midi::Clock);}
void DU_Start(void){USB.sendRealTime(midi::Start);}
void DU_Continue(void){USB.sendRealTime(midi::Continue);}
void DU_Stop(void){USB.sendRealTime(midi::Stop);}
void DU_AS(void){USB.sendRealTime(midi::ActiveSensing);}
void DU_Reset(void){USB.sendRealTime(midi::SystemReset);}

void loop() {
  USB.read();
  DIN.read();
  
}
