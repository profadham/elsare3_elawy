#pragma once

enum class Sound { Footstep, Interaction, Light, Room, Horror, Count };

class AudioManager
{
    static constexpr int soundCount = static_cast<int>(Sound::Count);
    bool loaded[soundCount]{};

public:
    AudioManager();
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void play(Sound sound);
};
