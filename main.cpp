#pragma once
// ============================================================
//  NakeEngine — AudioManager.h  (OpenAL / SDL_mixer)
// ============================================================
#include <string>
#include <cstdint>

namespace Nake {

class AudioManager {
public:
    static AudioManager& get();

    bool init();
    void update();
    void shutdown();

    // Sons courts (effets)
    uint32_t load_sound (const std::string& path);
    void     play_sound (uint32_t id, float volume = 1.0f, float pitch = 1.0f);
    void     stop_sound (uint32_t id);
    void     unload_sound(uint32_t id);

    // Musique de fond (streaming)
    void play_music (const std::string& path, bool loop = true, float volume = 0.8f);
    void stop_music ();
    void pause_music();
    void resume_music();
    void set_music_volume(float v);   // 0.0 – 1.0

    // Volume global
    void set_master_volume(float v);
    float master_volume() const { return m_master; }

    // Audio 3D / positionnel (optionnel)
    void set_listener(float x, float y, float z = 0.0f);
    void play_sound_at(uint32_t id, float x, float y, float z = 0.0f,
                       float volume = 1.0f, float radius = 500.0f);

private:
    AudioManager() = default;
    float m_master = 1.0f;
};

} // namespace Nake
