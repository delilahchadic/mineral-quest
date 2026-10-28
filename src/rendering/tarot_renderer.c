#include "tarot_renderer.h"
#include "raylib.h"
#include <math.h>

extern Texture2D TAROT_BACK_SPRITE;

void DrawTarotCard3D(const TarotCard *card, Vector2 basePos, float rotation, float scale, bool faceUp) {
    if (!card) return;

    float cosVal = cosf(rotation);
    bool showFront = (cosVal >= 0.0f);

    Texture2D activeTexture = showFront
        ? (faceUp ? card->sprite : TAROT_BACK_SPRITE)
        : (faceUp ? TAROT_BACK_SPRITE : card->sprite);

    if (activeTexture.id == 0) {
        activeTexture = card->sprite;
        if (activeTexture.id == 0) return;
    }

    // Target height normalized to 48px
    float targetHeight = 20.0f * scale;
    float aspectRatio = (float)activeTexture.width / (float)activeTexture.height;
    float targetWidth = targetHeight * aspectRatio;

    float currentWidth = targetWidth * fabsf(cosVal);
    if (currentWidth < 1.0f) currentWidth = 1.0f;

    Rectangle source = { 0.0f, 0.0f, (float)activeTexture.width, (float)activeTexture.height };

    // FIX: basePos is already the bottom-center anchor (position.y),
    // so we subtract targetHeight to make it stand upright from the base.
    Rectangle dest = {
        basePos.x,
        basePos.y - targetHeight,
        currentWidth,
        targetHeight
    };

    Vector2 origin = { currentWidth * 0.5f, 0.0f };

    DrawTexturePro(activeTexture, source, dest, origin, 0.0f, WHITE);
}
