#pragma once
#include <raylib.h>

// Minimal audio event layer — architecture.md §audio/AudioManager.
//
// Phase 1 scope: pitch-randomized single-sound playback only.
// Multiple sound-file variants per event (for variety with real assets) are
// deferred to Phase 4 — not worth scaffolding before real audio exists.
namespace AudioManager {

    // Play sound with a randomized pitch in [pitchRangeMin, pitchRangeMax].
    // This breaks up the "same pitch every fire" artifact without needing
    // additional audio assets.
    // SetSoundPitch is persistent on the Sound object — reset to 1.0 is not
    // required between calls since we always overwrite before playing.
    void PlayVariant(Sound sound,
                     float pitchRangeMin = 0.9f,
                     float pitchRangeMax = 1.1f);

} // namespace AudioManager
