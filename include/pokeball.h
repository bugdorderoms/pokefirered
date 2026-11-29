#ifndef GUARD_POKEBALL_H
#define GUARD_POKEBALL_H

#include "global.h"

#define POKEBALL_PLAYER_SENDOUT     0xFF
#define POKEBALL_OPPONENT_SENDOUT   0xFE

// Special pokeballs
#define DYNAMAX_BALL (POKE_BALL_ITEMS_END + 1)

#define NUM_POKE_BALL_GRAPHICS DYNAMAX_BALL

#define ITEM_TO_BALL(itemId) (itemId - 1)

void LoadBallGfx(u32 ballId);
void FreeBallGfx(u32 ballId);
u32 CreateBallSprite(u32 ballId, s16 x, s16 y, u32 subpriority);
void DoPokeballSendOutAnimation(u32 battlerId, u32 kindOfThrow);
u32 GetBattlerPokeballItemId(u32 battlerId);
void CreatePokeballSpriteToReleaseMon(u32 monSpriteId, u32 battlerId, u32 x, u32 y, u32 oamPriority, u32 subpriortiy, u32 g, u32 h);
u32 CreateTradePokeballSprite(u32 monSpriteId, u32 battlerId, u32 x, u32 y, u32 oamPriority, u32 subpriortiy, u32 g, u32 h);
u32 LaunchBallStarsTask(u8 x, u8 y, u32 priority, u32 subpriority, u32 ballId);
u32 LaunchBallFadeMonTask(bool32 unFadeLater, u32 battlerId, u32 arg2, u32 ballId);
void CreateStarsWhenBallClicks(struct Sprite *sprite);
const u32 *GetPartyMenuPokeballIconGfx(u32 ballId);
u32 GetPartyMenuPokeballIconPaletteIndex(u32 ballId);

#endif // GUARD_POKEBALL_H
