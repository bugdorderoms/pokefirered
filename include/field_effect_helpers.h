#ifndef GUARD_FIELD_EFFECT_HELPERS_H
#define GUARD_FIELD_EFFECT_HELPERS_H

#include "global.h"

enum
{
    REFLECTION_TYPE_WATER,
    REFLECTION_TYPE_ICE,
    NUM_REFLECTION_TYPES
};

void StartEscalatorWarp(u32 metatileBehavior, u32 priority);
u32 CreateWarpArrowSprite(void);
void ShowWarpArrowSprite(u32 spriteId, u32 direction, s16 x, s16 y);
void CreateReflectionEffectSprites(void);
void SetUpReflection(struct ObjectEvent * objectEvent, struct Sprite * sprite, u32 reflectionType);
void CreateTeleportFieldEffectTask(void);
void StartEscapeRopeFieldEffect(void);
void SetUpShadow(u32 objectEventId, struct ObjectEvent *objectEvent);

#endif //GUARD_FIELD_EFFECT_HELPERS_H
