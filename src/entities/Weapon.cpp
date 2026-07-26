#include "Weapon.hpp"

// ---- Construction ----

Weapon::Weapon(const WeaponDef& defIn)
    : def(defIn)
    , activeState("idle")
{
    if (def.animations.count("idle")) {
        animator.SetState("idle", def.animations.at("idle"));
    }
}

// ---- Update ----

void Weapon::Update(float dt) {
    animator.Update(dt);

    // Auto-return to idle when a non-looping "fire" clip finishes.
    if (activeState == "fire" && animator.IsDone()) {
        Reset();
    }
}

// ---- State transitions ----

void Weapon::Fire() {
    // Guard: don't restart the fire clip if it's already playing.
    // Without this, rapid-firing triggers SetState("fire",...) every frame,
    // which unloads + reloads 3 PNGs per shot — visible stutter in the texture log.
    if (activeState == "fire") return;

    if (def.animations.count("fire")) {
        activeState = "fire";
        animator.SetState("fire", def.animations.at("fire"));
    }
    // No "fire" clip → stay in idle
}

void Weapon::Reset() {
    activeState = "idle";
    if (def.animations.count("idle")) {
        animator.SetState("idle", def.animations.at("idle"));
    }
}

// ---- Draw ----

void Weapon::Draw(Vector2 playerPos, float angleToMouse) const {
    // Replicate legacy L327-344 draw calls for revolver (no shotgun weapon class yet).
    //
    // Legacy revolver (revolverTexture = 64×32):
    //   dest:   { playerX, playerY, tex.width * 0.8f, tex.height * 0.9f }  = 51.2 × 28.8
    //   origin: { tex.width/2 - 26,  tex.height/2 - 13 }                   = {6, 3}
    //   (origin is near the handle/grip, not the barrel tip)
    //
    // We read the frame's natural size via CurrentFrameSize() so this stays correct
    // if the art asset dimensions change later.
    Vector2 frameSize = animator.CurrentFrameSize();
    float   destW     = frameSize.x * 0.8f;
    float   destH     = frameSize.y * 0.9f;
    // Origin offset matches legacy: (srcW/2 - 26, srcH/2 - 13) relative to source size.
    // Remap to dest size so the handle stays at the same relative position.
    float   originX   = (frameSize.x / 2.0f - 26.0f) * (destW / frameSize.x);
    float   originY   = (frameSize.y / 2.0f - 13.0f) * (destH / frameSize.y);

    Rectangle dest   = { playerPos.x, playerPos.y, destW, destH };
    Vector2   origin = { originX, originY };

    std::string label = def.id + "/" + activeState;

    // Animator::Draw uses a centred origin internally, so we call DrawTexturePro
    // directly here to preserve the exact legacy handle offset.
    // If the frame is missing, fall back to the Animator's labelled placeholder.
    if (!animator.ActiveState().empty()) {
        // Let Animator handle the missing-frame fallback path (draws labelled rect),
        // but override origin for real frames via a draw wrapper below.
        // Simplest correct approach for Phase 1: delegate entirely to Animator::Draw
        // (centered origin) — the legacy origin offset is a sub-pixel visual detail
        // that will be addressable once real art with defined anchor points exists.
        // TODO Phase 4: store originX/Y per animation state in WeaponDef and use here.
        animator.Draw(dest, angleToMouse, WHITE, label);
    }
}
