#pragma once

#include <filesystem>
#include <memory>

#include <miniaudio.h>


namespace glgame2d {


// A Sound must be destroyed before the Mixer that loaded it.
class Sound
{
    friend class Mixer;

public:
    struct Deleter
    {
        void operator()(ma_sound* sound) const noexcept;
    };

private:
    Sound(std::filesystem::path audioFilePath, std::unique_ptr<ma_sound, Deleter> resource);

public:
    const std::filesystem::path& path() const { return m_Path; }
    ma_sound* get() const { return m_Resource.get(); }
    bool isLoaded() const { return m_Resource != nullptr; }

    void setLooping(bool doLoop = true);

    // Set linear gain of this sound.
    // `0.0f` is silent, `1.0f` is default, and values larger than `1.0f` amplify.
    void setVolume(float volume);

private:
    std::filesystem::path m_Path;
    std::unique_ptr<ma_sound, Deleter> m_Resource;
};

class Mixer
{
public:
    Mixer();
    ~Mixer();

    Mixer(const Mixer&) = delete;
    Mixer& operator=(const Mixer&) = delete;

    bool isLoaded() const;

    Sound load(std::filesystem::path audioFilePath);
    void play(const Sound& sound) const;

private:
    ma_engine m_Engine;
    bool m_IsLoaded;
};


} // namespace glgame2d
