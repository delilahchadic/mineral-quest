#ifndef TAROT_RENDERER_H
#define TAROT_RENDERER_H

#include "raylib.h"
#include <stdbool.h>
#include "defs/types_tarot.h"
#include "registry/tarot_register.h"

// Forward declaration of your struct
// typedef struct TarotCard TarotCard;
//
// Global back sprite declaration (defined in your asset manager / main)
// extern Texture2D TAROT_BACK_SPRITE;

// Render options for isometric vs screen space
typedef enum {
    TAROT_RENDER_MODE_SCREEN_UI, // Flat UI hand/menu view
    TAROT_RENDER_MODE_WORLD_ISO  // Lying flat or standing in the isometric world
} TarotRenderMode;

// Core renderer function
void DrawTarotCard3D(const TarotCard *card, Vector2 center, float rotation, float scale, bool faceUp);
#endif
