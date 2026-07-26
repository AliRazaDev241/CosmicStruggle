#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include "../data/AnimationClip.hpp"

// Generic animation driver owned by Enemy, Player, and Weapon.
// Loads numbered frame PNGs (frame_0001.png … frame_NNNN.png) for one
// folder at a time. Missing frame files draw a labeled placeholder rectangle
// instead of crashing — gameplay/animation logic can be tested before real art exists.
//
// Usage:
//   animator.SetState("idle", clip);   // load frames, reset to frame 0
//   animator.Update(dt);               // call every frame
//   animator.Draw(dest, rotation, WHITE, "frog/idle");
class Animator {
public:
    Animator() = default;
    ~Animator();

    // Non-copyable (owns Texture2D resources).
    Animator(const Animator&)            = delete;
    Animator& operator=(const Animator&) = delete;

    // Movable — allows Enemy/Player to live in std::vector if needed later.
    Animator(Animator&&) noexcept;
    Animator& operator=(Animator&&) noexcept;

    // Load a new clip. ALWAYS resets currentFrame = 0 and accumulator = 0,
    // even when called with the same state that is already active.
    // This is the correct path for Respawn / restart — never skip this call.
    void SetState(const std::string& stateKey, const AnimationClip& clip);

    // Advance animation timer. Call once per frame with GetFrameTime().
    void Update(float dt);

    // Draw current frame into dest, rotated about its centre, with tint.
    // fallbackLabel: drawn as text when the frame file is missing.
    // Convention: pass "id/state" (e.g. "frog/idle") — maps directly to the
    // frame folder path for easy debugging.
    void Draw(Rectangle dest, float rotation, Color tint,
              const std::string& fallbackLabel) const;

    // True once a non-looping clip has displayed its last frame.
    bool IsDone() const;

    // Returns the pixel dimensions of the current frame texture.
    // Falls back to {64, 64} when the frame is missing (placeholder size).
    // Use this to size the dest rect passed to Draw() so it matches the actual art.
    Vector2 CurrentFrameSize() const;

    const std::string& ActiveState() const { return activeState; }

private:
    void         UnloadFrames();
    static Color FallbackColor(const std::string& label); // hash-derived pastel

    std::vector<Texture2D> frames;       // parallel to clip frames; id==0 → missing
    AnimationClip          activeClip;
    std::string            activeState;
    int                    currentFrame = 0;
    float                  accumulator  = 0.0f;
    bool                   done         = false;
};
