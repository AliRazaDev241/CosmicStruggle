#include "Animator.hpp"
#include <cstdio>
#include <functional>

// ---- Lifecycle ----

Animator::~Animator() {
    UnloadFrames();
}

Animator::Animator(Animator&& o) noexcept
    : frames(std::move(o.frames))
    , activeClip(std::move(o.activeClip))
    , activeState(std::move(o.activeState))
    , currentFrame(o.currentFrame)
    , accumulator(o.accumulator)
    , done(o.done)
{
    o.frames.clear(); // prevent double-unload in o's destructor
}

Animator& Animator::operator=(Animator&& o) noexcept {
    if (this != &o) {
        UnloadFrames();
        frames       = std::move(o.frames);
        activeClip   = std::move(o.activeClip);
        activeState  = std::move(o.activeState);
        currentFrame = o.currentFrame;
        accumulator  = o.accumulator;
        done         = o.done;
        o.frames.clear();
    }
    return *this;
}

void Animator::UnloadFrames() {
    for (auto& tex : frames) {
        if (tex.id != 0) UnloadTexture(tex);
    }
    frames.clear();
}

// ---- SetState ----

void Animator::SetState(const std::string& stateKey, const AnimationClip& clip) {
    // Always reset — even if stateKey == activeState — so Respawn starts from frame 1.
    UnloadFrames();
    activeState  = stateKey;
    activeClip   = clip;
    currentFrame = 0;
    accumulator  = 0.0f;
    done         = false;

    frames.reserve(clip.frameCount);
    for (int i = 1; i <= clip.frameCount; ++i) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%04d", i);
        std::string path = clip.folder + "/frame_" + buf + ".png";

        Texture2D tex = { 0 }; // id==0 signals "missing" to Draw()
        if (FileExists(path.c_str())) {
            tex = LoadTexture(path.c_str());
        }
        frames.push_back(tex);
    }
}

// ---- Update ----

void Animator::Update(float dt) {
    if (done || frames.empty()) return;

    accumulator += dt;
    while (accumulator >= activeClip.frameDurationSeconds) {
        accumulator -= activeClip.frameDurationSeconds;
        if (currentFrame < (int)frames.size() - 1) {
            ++currentFrame;
        } else {
            if (activeClip.loop) {
                currentFrame = 0;
            } else {
                done = true;
                return;
            }
        }
    }
}

// ---- Draw ----

void Animator::Draw(Rectangle dest, float rotation, Color tint,
                    const std::string& fallbackLabel) const {
    // Lambda so both missing-frame paths share the same fallback rendering.
    auto drawFallback = [&]() {
        DrawRectangleRec(dest, FallbackColor(fallbackLabel));
        // Label positioned top-left of the rect; 10px font is legible at 64px+ sizes.
        DrawText(fallbackLabel.c_str(), (int)dest.x + 4, (int)dest.y + 4, 10, BLACK);
    };

    if (frames.empty()) {
        drawFallback(); // SetState never called
        return;
    }

    const Texture2D& tex = frames[currentFrame];
    if (tex.id == 0) {
        drawFallback(); // frame file was missing at SetState time
    } else {
        Rectangle src    = { 0, 0, (float)tex.width, (float)tex.height };
        Vector2   origin = { dest.width / 2.0f, dest.height / 2.0f };
        DrawTexturePro(tex, src, dest, origin, rotation, tint);
    }
}

// ---- Accessors ----

bool Animator::IsDone() const {
    return done;
}

Vector2 Animator::CurrentFrameSize() const {
    if (!frames.empty() && frames[currentFrame].id != 0) {
        return { (float)frames[currentFrame].width, (float)frames[currentFrame].height };
    }
    return { 64.0f, 64.0f }; // fallback matches placeholder PNG size
}

// ---- Helpers ----

// Hash the label string into a pastel RGB value (120–247 per channel),
// so the fallback color is unique per entity/state and readable against black text.
Color Animator::FallbackColor(const std::string& label) {
    std::hash<std::string> h;
    size_t v = h(label);
    return Color{
        (unsigned char)(120 + (v         & 0x7Fu)),
        (unsigned char)(120 + ((v >>  8) & 0x7Fu)),
        (unsigned char)(120 + ((v >> 16) & 0x7Fu)),
        255
    };
}
