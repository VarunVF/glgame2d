#include "glgame2d/Mixer.hpp"

#include <memory>
#include <utility>

#include <miniaudio.h>

#include "glgame2d/logging.hpp"


namespace glgame2d {


void Sound::Deleter::operator()(ma_sound* sound) const noexcept
{
    if (ma_sound_get_engine(sound) != nullptr)
        ma_sound_uninit(sound);

    delete sound;
}

Sound::Sound(std::filesystem::path audioFilePath, std::unique_ptr<ma_sound, Deleter> resource)
    : m_Path(std::move(audioFilePath)), m_Resource(std::move(resource))
{
}

void Sound::setLooping(bool doLoop)
{
    ma_sound_set_looping(m_Resource.get(), doLoop);
}

void Sound::setVolume(float volume)
{
    ma_sound_set_volume(m_Resource.get(), volume);
}


Mixer::Mixer()
    : m_Engine(), m_IsLoaded(false)
{
    ma_result result = ma_engine_init(NULL, &m_Engine);
    if (result == MA_SUCCESS) {
        logging::info("[Mixer] Loaded miniaudio {}", ma_version_string());
        m_IsLoaded = true;
    } else {
        logging::error("[Mixer] Failed to initialise miniaudio: {}",
            ma_result_description(result));
    }
}

Mixer::~Mixer()
{
    if (m_IsLoaded)
        ma_engine_uninit(&m_Engine);
}

bool Mixer::isLoaded() const
{
    return m_IsLoaded;
}

Sound Mixer::load(std::filesystem::path audioFilePath)
{
    if (!m_IsLoaded)
        return Sound(std::move(audioFilePath), nullptr);

    std::unique_ptr<ma_sound, Sound::Deleter> soundResource(new ma_sound);

#ifdef _WIN32
    ma_result result = ma_sound_init_from_file_w(&m_Engine, audioFilePath.c_str(),
        MA_SOUND_FLAG_DECODE, NULL, NULL, soundResource.get());
#else
    ma_result result = ma_sound_init_from_file(&m_Engine, audioFilePath.c_str(),
        MA_SOUND_FLAG_DECODE, NULL, NULL, soundResource.get());
#endif  // _WIN32

    if (result == MA_SUCCESS) {
        return Sound(std::move(audioFilePath), std::move(soundResource));
    } else {
        logging::error("[Mixer] Failed to load {}: {}",
            audioFilePath.string(), ma_result_description(result));
        return Sound(std::move(audioFilePath), nullptr);
    }
}

void Mixer::play(const Sound &sound) const
{
    if (sound.isLoaded()) {
        ma_sound_start(sound.get());
    }
}


} // namespace glgame2d
