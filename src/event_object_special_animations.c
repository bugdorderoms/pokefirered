#include "field_effect.h"
#include "field_player_avatar.h"
#include "gflib.h"
#include "global.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "event_object_special_animations.h"
#include "item.h"
#include "item_menu_icons.h"
#include "menu.h"
#include "new_menu_helpers.h"
#include "overworld.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "wild_encounter.h"

static bool32 ObjectEventAnimFunc_StandardEnd(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);

const ObjectEventAnimFunc gObjectEventAnimTable_Standard[] =
{
    ObjectEventAnimFunc_StandardEnd
};

static bool32 ObjectEventAnimFunc_StandardEnd(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    if (sprite->animEnded)
    {
        RemoveObjectEventAnim(anim);
        return TRUE;
    }
    return FALSE;
}

// -------------------------------------
// gObjectEventAnimTable_PlayerFindItem
// -------------------------------------

static bool32 ObjectEventAnimFunc_PlayerFindItem_CreateSprite(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFindItem_DestroySprite(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static u32 ShowObtainedItemDescription(u32 item, bool32 isKeyItemOrTM);

static const union AffineAnimCmd sSpriteAffineAnim_KeyItemTM[] =
{
    AFFINEANIMCMD_FRAME(0, 0, 128, 1), // Start rotated left
    AFFINEANIMCMD_FRAME(16, 16, -8, 16), // Double sprite size + rotate right
    AFFINEANIMCMD_FRAME(0, 0, -3, 8), // End at right 24
    AFFINEANIMCMD_FRAME(0, 0, 3, 16), // End at left 24
    AFFINEANIMCMD_FRAME(0, 0, -3, 16), // End at right 24
    AFFINEANIMCMD_FRAME(0, 0, 3, 16), // End at left 24
    AFFINEANIMCMD_FRAME(0, 0, -3, 8), // End at 0
    AFFINEANIMCMD_END,
};

static const union AffineAnimCmd* const sSpriteAffineAnimTable_KeyItemTM[] =
{
    sSpriteAffineAnim_KeyItemTM,
};

const ObjectEventAnimFunc gObjectEventAnimTable_PlayerFindItem[] =
{
    ObjectEventAnimFunc_PlayerFindItem_CreateSprite,
    ObjectEventAnimFunc_PlayerFindItem_DestroySprite,
    ObjectEventAnimFunc_StandardEnd
};

#define tItemId       data[0]
#define tState        data[1]

#define tItemSpriteId data[2]
#define tWindowId     data[3]

static bool32 ObjectEventAnimFunc_PlayerFindItem_CreateSprite(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    if (anim->tState == 1)
    {
        u32 windowId = 0xFF;
        u32 itemId = anim->tItemId;
        
        anim->tItemSpriteId = AddItemIconObject(ITEMICON_TAG, ITEMICON_TAG, itemId);

        if (anim->tItemSpriteId != MAX_SPRITES)
        {
            s16 x, y;
            u32 itemPocket;
            bool32 itemObtained, isKeyItemOrTM;
            struct Sprite *itemSprite = &gSprites[anim->tItemSpriteId];
            
            // Handle flash
            if (Overworld_GetFlashLevel() > 0)
                itemSprite->copyToObjWin = TRUE;
            
            itemObtained = GetSetItemObtained(itemId, FLAG_GET_OBTAINED);
            
            itemPocket = ItemId_GetPocket(itemId);
            isKeyItemOrTM = (itemPocket == POCKET_KEY_ITEMS || itemPocket == POCKET_TM_CASE);
    
            if (isKeyItemOrTM)
            {
                x = 100;
                y = 52;
                
                itemSprite->oam.affineMode = ST_OAM_AFFINE_DOUBLE;
                itemSprite->oam.matrixNum = AllocOamMatrix();
                itemSprite->affineAnims = sSpriteAffineAnimTable_KeyItemTM;
                
                StartSpriteAffineAnim(itemSprite, 0);
    
                if (!itemObtained)
                    windowId = ShowObtainedItemDescription(itemId, isKeyItemOrTM);
            }
            else
            {
                if (itemObtained)
                {
                    x = 209;
                    y = 136;
                }
                else
                {
                    x = 22;
                    y = 20;
                    
                    windowId = ShowObtainedItemDescription(itemId, isKeyItemOrTM);
                }
            }
            itemSprite->x2 = x;
            itemSprite->y2 = y;
            itemSprite->oam.priority = 0;
        }
        anim->tWindowId = windowId;
        anim->stepId++;
    }
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFindItem_DestroySprite(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    if (anim->tState == 2)
    {
        if (anim->tItemSpriteId != MAX_SPRITES)
            DestroyItemIconObj(&gSprites[anim->tItemSpriteId], ITEMICON_TAG, ITEMICON_TAG);
        
        if (anim->tWindowId != 0xFF)
        {
            ClearDialogWindowAndFrame(anim->tWindowId, TRUE);
            RemoveWindow(anim->tWindowId);
        }
        anim->stepId++;
    }
    return FALSE;
}

static u32 ShowObtainedItemDescription(u32 item, bool32 isKeyItemOrTM)
{
    struct WindowTemplate template;
    u32 textX, textY, windowId, maxChars, windowHeight, numLines;
    
    if (isKeyItemOrTM)
    {
        textX = 1;
        maxChars = 43;
    }
    else
    {
        textX = 28;
        maxChars = 39;
    }
    numLines = ReformatStringToMaxChars(ItemId_GetDescription(item), 0, maxChars, FALSE);
    
    if (numLines == 1)
    {
        textY = 4;
        windowHeight = 3;
    }
    else if (numLines >= 3)
    {
        textY = 0;
        windowHeight = 5;
    }
    else
    {
        textY = 0;
        windowHeight = 4;
    }
    template = SetWindowTemplateFields(0, 1, 1, 28, windowHeight, 14, 0x20);
    windowId = AddWindow(&template);
    FillWindowPixelBuffer(windowId, PIXEL_FILL(1));
    PutWindowTilemap(windowId);
    DrawStdFrameWithCustomTileAndPalette(windowId, FALSE, 0x214, 14);
    AddTextPrinterParameterized(windowId, 0, gStringVar4, textX, textY, 0, NULL);
    GetSetItemObtained(item, FLAG_SET_OBTAINED);
    
    return windowId;
}

#undef tItemId
#undef tState
#undef tItemSpriteId
#undef tWindowId

//-------------------------------------
// gObjectEventAnimTable_PlayerFishing
//-------------------------------------

static bool32 ObjectEventAnimFunc_PlayerFishing_Setup(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_WaitHook(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_SetupDots(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_PlayDotMinigameRound(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_TryBite(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_BiteOccours(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_WaitTimerOrAButton(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_CheckPlayDotGameAgain(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_PokemonOnHook(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_StartBattleAfterText(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_NoCatch(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_GotAway(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_WaitFrame(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_EndFishing(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_PlayerFishing_WaitText(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static void AlignFishingAnimationFrames(struct ObjectEvent *objectEvent, struct Sprite *sprite);
static bool32 DoesFishingBiteOccours(void);
static void EndFishing(struct ObjectEvent *objectEvent, struct Sprite *sprite, u32 graphicsId);

const ObjectEventAnimFunc gObjectEventAnimTable_PlayerFishing[] =
{
    ObjectEventAnimFunc_PlayerFishing_Setup,
    ObjectEventAnimFunc_PlayerFishing_WaitHook,
    ObjectEventAnimFunc_PlayerFishing_SetupDots,
    ObjectEventAnimFunc_PlayerFishing_PlayDotMinigameRound,
    ObjectEventAnimFunc_PlayerFishing_TryBite,
    ObjectEventAnimFunc_PlayerFishing_BiteOccours,
    ObjectEventAnimFunc_PlayerFishing_WaitTimerOrAButton,
    ObjectEventAnimFunc_PlayerFishing_CheckPlayDotGameAgain,
    ObjectEventAnimFunc_PlayerFishing_PokemonOnHook,
    ObjectEventAnimFunc_PlayerFishing_StartBattleAfterText,
    ObjectEventAnimFunc_PlayerFishing_NoCatch,
    ObjectEventAnimFunc_PlayerFishing_GotAway,
    ObjectEventAnimFunc_PlayerFishing_WaitFrame,
    ObjectEventAnimFunc_PlayerFishing_EndFishing,
    ObjectEventAnimFunc_PlayerFishing_WaitText,
};

#define tFishingRod        data[0]
#define tPlayerGfxId       data[1]

#define tFrameCounter      data[2]
#define tRoundsPlayed      data[3]
#define tMinRoundsRequired data[4]
#define tNumDots           data[5]
#define tDotsRequired      data[6]

static bool32 ObjectEventAnimFunc_PlayerFishing_Setup(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    const s16 arr1[] = {1, 1, 1};
    const s16 arr2[] = {1, 3, 6};
    
    anim->tRoundsPlayed = 0;
    anim->tMinRoundsRequired = arr1[anim->tFishingRod] + Random() % arr2[anim->tFishingRod];
    anim->stepId++;
    
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_WaitHook(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    AlignFishingAnimationFrames(objectEvent, sprite);

    // Wait one second
    if (++anim->tFrameCounter >= 60)
        anim->stepId++;
    
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_SetupDots(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    u32 randVal = Random() % 10;

    LoadMessageBoxAndFrameGfx(0, TRUE);
    
    anim->tFrameCounter = 0;
    anim->tNumDots = 0;
    anim->tDotsRequired = randVal + 1;
    
    if (anim->tRoundsPlayed == 0)
        anim->tDotsRequired = randVal + 4;
    
    if (anim->tDotsRequired >= 10)
        anim->tDotsRequired = 10;
    
    anim->stepId++;
    
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_PlayDotMinigameRound(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    AlignFishingAnimationFrames(objectEvent, sprite);

    if (++anim->tFrameCounter >= 20)
    {
        anim->tFrameCounter = 0;
        
        if (anim->tNumDots >= anim->tDotsRequired)
        {
            anim->stepId++;
            if (anim->tRoundsPlayed != 0)
                anim->stepId++;
            
            anim->tRoundsPlayed++;
        }
        else
        {
            AddTextPrinterParameterized(0, 2, COMPOUND_STRING("·"), anim->tNumDots * 12, 1, 0, NULL);
            anim->tNumDots++;
        }
    }
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_TryBite(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    AlignFishingAnimationFrames(objectEvent, sprite);

    if (!DoesCurrentMapHaveFishingMons() || !DoesFishingBiteOccours())
        anim->stepId = 10;
    else
    {
        StartSpriteAnim(sprite, GetFishingBiteDirectionAnimNum(GetPlayerFacingDirection()));
        anim->stepId++;
    }
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_BiteOccours(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    anim->stepId += 3;
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_WaitTimerOrAButton(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    s16 reelTimeouts[3] = {36, 33, 30};

    AlignFishingAnimationFrames(objectEvent, sprite);

    if (++anim->tFrameCounter >= reelTimeouts[anim->tFishingRod])
        anim->stepId = 11;
    else if (JOY_NEW(A_BUTTON))
        anim->stepId++;
    
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_CheckPlayDotGameAgain(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    s16 arr[][2] =
    {
        {0, 0},
        {40, 10},
        {70, 30}
    };

    AlignFishingAnimationFrames(objectEvent, sprite);
    
    anim->stepId++;
    
    if (anim->tRoundsPlayed < anim->tMinRoundsRequired)
        anim->stepId = 2;
    else if (anim->tRoundsPlayed < 2)
    {
        // probability of having to play another round
        if (arr[anim->tFishingRod][anim->tRoundsPlayed] > (Random() % 100))
            anim->stepId = 2;
    }
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_PokemonOnHook(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    AlignFishingAnimationFrames(objectEvent, sprite);
    FillWindowPixelBuffer(0, PIXEL_FILL(1));
    AddTextPrinterParameterized2(0, 2, COMPOUND_STRING("A Pokémon's on the hook!{PAUSE_UNTIL_PRESS}"), 1, 0, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
    anim->tFrameCounter = 0;
    anim->stepId++;
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_StartBattleAfterText(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    if (anim->tFrameCounter == 0)
        AlignFishingAnimationFrames(objectEvent, sprite);

    RunTextPrinters();

    if (anim->tFrameCounter == 0)
    {
        if (!IsTextPrinterActive(0))
        {
            EndFishing(objectEvent, sprite, anim->tPlayerGfxId);
            ClearDialogWindowAndFrame(0, TRUE);
            anim->tFrameCounter++;
            return FALSE;
        }
    }

    if (anim->tFrameCounter != 0)
    {
        gPlayerAvatar.preventStep = FALSE;
        ScriptContext2_Disable();
        FishingWildEncounter(anim->tFishingRod);
        RemoveObjectEventAnim(anim);
        return TRUE;
    }
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_NoCatch(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    gChainFishingStreak = 0;
    AlignFishingAnimationFrames(objectEvent, sprite);
    StartSpriteAnim(sprite, GetFishingNoCatchDirectionAnimNum(GetPlayerFacingDirection()));
    FillWindowPixelBuffer(0, PIXEL_FILL(1));
    AddTextPrinterParameterized2(0, 2, COMPOUND_STRING("Not even a nibble‥{PAUSE_UNTIL_PRESS}"), 1, NULL, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
    anim->stepId = 12;
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_GotAway(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    gChainFishingStreak = 0;
    AlignFishingAnimationFrames(objectEvent, sprite);
    StartSpriteAnim(sprite, GetFishingNoCatchDirectionAnimNum(GetPlayerFacingDirection()));
    AddTextPrinterParameterized2(0, 2, COMPOUND_STRING("It got away‥{PAUSE_UNTIL_PRESS}"), 1, NULL, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
    anim->stepId++;
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_WaitFrame(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    AlignFishingAnimationFrames(objectEvent, sprite);
    anim->stepId++;
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_EndFishing(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    AlignFishingAnimationFrames(objectEvent, sprite);
    
    if (sprite->animEnded)
    {
        EndFishing(objectEvent, sprite, anim->tPlayerGfxId);
        anim->stepId++;
    }
    return FALSE;
}

static bool32 ObjectEventAnimFunc_PlayerFishing_WaitText(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    RunTextPrinters();
    
    if (!IsTextPrinterActive(0))
    {
        gPlayerAvatar.preventStep = FALSE;
        ScriptContext2_Disable();
        UnfreezeObjectEvents();
        ClearDialogWindowAndFrame(0, TRUE);
        RemoveObjectEventAnim(anim);
        return TRUE;
    }
    else
        return FALSE;
}

static void AlignFishingAnimationFrames(struct ObjectEvent *objectEvent, struct Sprite *sprite)
{
    u32 animCmdIndex;

    AnimateSprite(sprite);
    
    sprite->x2 = 0;
    sprite->y2 = 0;
    
    animCmdIndex = sprite->animCmdIndex;
    
    if (sprite->anims[sprite->animNum][animCmdIndex].type == -1)
        animCmdIndex--;
    else
    {
        sprite->animDelayCounter++;
        
        if (sprite->anims[sprite->animNum][animCmdIndex].type == -1)
            animCmdIndex--;
    }
    
    switch (sprite->anims[sprite->animNum][animCmdIndex].type)
    {
        case 1:
        case 2:
        case 3:
            if (GetPlayerFacingDirection() == DIR_WEST)
                sprite->x2 = -8; // Only for male player
            else
                sprite->x2 = 8;
            break;
        case 5:
            sprite->y2 = -8;
            break;
        case 10:
        case 11:
            sprite->y2 = 8;
            break;
        case 13: // Female player
        case 14:
        case 15:
            sprite->x2 = 8;
            break;
    }
    
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        SetSurfBlob_PlayerOffset(objectEvent->fieldEffectSpriteId, 1, sprite->y2);
}

static bool32 DoesFishingBiteOccours(void)
{    
    if (IsMonValidSpecies(&gPlayerParty[0]))
    {
        switch (GetMonAbility(&gPlayerParty[0]))
        {
            case ABILITY_SUCTION_CUPS:
            case ABILITY_STICKY_HOLD:
                return !RandomPercentage(RNG_ABILITY_FISHING_INFLUENCE, 15);
        }
    }
    return RandomPercentage(RNG_FISHING, 50);
}

static void EndFishing(struct ObjectEvent *objectEvent, struct Sprite *sprite, u32 graphicsId)
{
    ObjectEventSetGraphicsId(objectEvent, graphicsId);
    ObjectEventTurn(objectEvent, objectEvent->movementDirection);
    
    if (TestPlayerAvatarFlags(PLAYER_AVATAR_FLAG_SURFING))
        SetSurfBlob_PlayerOffset(objectEvent->fieldEffectSpriteId, 0, 0);
    
    sprite->x2 = 0;
    sprite->y2 = 0;
}

#undef tFishingRod
#undef tPlayerGfxId
#undef tFrameCounter
#undef tRoundsPlayed
#undef tMinRoundsRequired
#undef tNumDots
#undef tDotsRequired

//--------------------------------------
// gObjectEventAnimTable_RemoveObstacle
//--------------------------------------

static bool32 ObjectEventAnimFunc_RemoveObstacle_WaitAnim(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);
static bool32 ObjectEventAnimFunc_RemoveObstacle_BlinkVisibility(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim);

const ObjectEventAnimFunc gObjectEventAnimTable_RemoveObstacle[] =
{
    ObjectEventAnimFunc_RemoveObstacle_WaitAnim,
    ObjectEventAnimFunc_RemoveObstacle_BlinkVisibility,
};

#define tDelay data[0]

static bool32 ObjectEventAnimFunc_RemoveObstacle_WaitAnim(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    if (sprite->animEnded)
        anim->stepId++;
    return FALSE;
}

static bool32 ObjectEventAnimFunc_RemoveObstacle_BlinkVisibility(struct ObjectEvent *objectEvent, struct Sprite *sprite, struct ObjectEventAnim *anim)
{
    objectEvent->invisible ^= TRUE;
    
    if (++anim->tDelay == 32)
    {
        objectEvent->invisible = TRUE;
        RemoveObjectEventAnim(anim);
        return TRUE;
    }
    else
        return FALSE;
}

#undef tDelay
