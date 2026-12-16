#include "AudioManager.h"
#include <windows.h>
#include <mmsystem.h>
#include <iostream>
#include <string>

#pragma comment(lib, "winmm.lib")

namespace {
    const wchar_t* names[] = {L"footstep", L"interaction", L"light", L"room", L"horror"};

    bool runCommand(const std::wstring& command)
    {
        MCIERROR error = mciSendStringW(command.c_str(), nullptr, 0, nullptr);
        if (!error) return true;
        wchar_t message[256]{};
        mciGetErrorStringW(error, message, 256);
        std::wcerr << L"Audio: " << command << L" - " << message << L'\n';
        return false;
    }
}

AudioManager::AudioManager()
{
    static_assert(sizeof(names) / sizeof(names[0]) == soundCount);
    for (int i = 0; i < soundCount; ++i) {
        std::wstring name = names[i];
        loaded[i] = runCommand(L"open \"audio\\" + name + L".wav\" type waveaudio alias " + name);
    }
}

void AudioManager::play(Sound sound)
{
    int i = static_cast<int>(sound);
    if (i >= 0 && i < soundCount && loaded[i])
        runCommand(std::wstring(L"play ") + names[i] + L" from 0");
}

AudioManager::~AudioManager()
{
    for (int i = 0; i < soundCount; ++i)
        if (loaded[i]) runCommand(std::wstring(L"close ") + names[i]);
}
