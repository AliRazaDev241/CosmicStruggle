#include "AudioManager.hpp"
#include <cstdlib>

namespace AudioManager {

    void PlayVariant(Sound sound, float pitchRangeMin, float pitchRangeMax) {
        // Linear interpolation between min and max using rand().
        // rand() is already seeded in main.cpp via the legacy srand(time(0)) calls,
        // so no additional seeding is needed here.
        float t     = (float)rand() / (float)RAND_MAX;
        float pitch = pitchRangeMin + t * (pitchRangeMax - pitchRangeMin);
        SetSoundPitch(sound, pitch);
        PlaySound(sound);
    }

} // namespace AudioManager
