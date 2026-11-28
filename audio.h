#ifndef HEIST_AUDIO_H
#define HEIST_AUDIO_H
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <fstream>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif
#include <string>
#include <iostream>
#ifdef _WIN32
inline bool audioCommand(const std::string& cmd) {
    MCIERROR err = mciSendStringA(cmd.c_str(), NULL, 0, NULL);
    if (!err) return true;
    char msg[256] = {};
    mciGetErrorStringA(err, msg, sizeof(msg));
    std::cerr << "\n[AUDIO] " << cmd << ": " << msg << '\n';
    return false;
}
#endif
inline void stopEffect() {
#ifdef _WIN32
    mciSendStringA("close heistfx", NULL, 0, NULL);
#endif
}
inline void playEffect(const char* name) {
#ifdef _WIN32
    stopEffect();
    std::string cmd = std::string("open \"audio\\") + name + ".wav\" type waveaudio alias heistfx";
    if (audioCommand(cmd)) audioCommand("play heistfx from 0");
#else
    (void)name;
#endif
}
class BackgroundAudio {
    bool playing;
public:
    BackgroundAudio() : playing(false) {
#ifdef _WIN32
        playing = PlaySoundA("audio\\intro.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP | SND_NODEFAULT) != FALSE;
        if (!playing) std::cerr << "[AUDIO] Cannot play audio\\intro.wav\n";
#endif
    }
    ~BackgroundAudio() {
        stopEffect();
#ifdef _WIN32
        if (playing) PlaySoundA(NULL, NULL, 0);
#endif
    }
};
#endif
