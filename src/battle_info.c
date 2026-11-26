// Credits: Flash1Lucky, Alex and Blackuser
#include "battle_anim.h"
#include "battle_info.h"
#include "battle_interface.h"
#include "battle_main.h"
#include "battle_util.h"
#include "gflib.h"
#include "global.h"
#include "graphics.h"
#include "item.h"
#include "menu.h"
#include "menu_helpers.h"
#include "new_menu_helpers.h"
#include "party_menu.h"
#include "pokemon_icon.h"
#include "reshow_battle_screen.h"
#include "scanline_effect.h"
#include "text_window.h"
#include "constants/battle.h"
#include "constants/battle_info.h"
#include "constants/songs.h"

// Sprite tags
enum
{
    // Gfx tags
    B_INFO_HP_BAR_TILE_TAG_BASE,
    B_INFO_HP_BAR_ENDCAP_TAG = B_INFO_HP_BAR_TILE_TAG_BASE + MAX_BATTLERS_COUNT,
    B_INFO_DETAIL_EFFECTS_SCROLLBAR_TILE_TAG,
    // Palette tags
    B_INFO_HP_BAR_PAL_TAG,
    B_INFO_DETAIL_EFFECTS_SCROLLBAR_PAL_TAG
};

struct BattleInfo
{
    u8 label;
    u8 durationRemaining;
    u8 baseTotalDuration;
    u8 setterSide;
    u8 stackCount:4;
    u8 durationKnown:1;
    u8 unused:3;
};

struct BattleInfoSprites
{
    u8 hpBarSpriteId;
    u8 monIconSpriteId;
    u8 gimmickSpriteId;
    u8 statusSpriteId;
};

struct BattleInfoCard
{
    u8 battler;
    bool8 isActive;
    struct BattleInfoSprites sprites;
    s16 x;
    s16 y;
};

struct OverviewPage
{
    u8 selectedCard;
    struct BattleInfoCard cards[MAX_BATTLERS_COUNT];
};

struct DetailPage
{
    struct BattleInfo activeEffects[64];
    u8 activeEffectsCount;
    u8 effectsCursor;
    u8 effectsScrollbarSpriteId;
    u16 effectsScroll;
    struct BattleInfoSprites sprites;
};

struct BattleInfoMenuData
{
    u8 menuState;
    u8 page;
    struct OverviewPage overviewPage;
    struct DetailPage detailPage;
    u16 bg0Tilemap[BG_SCREEN_SIZE];
    u16 bg1Tilemap[BG_SCREEN_SIZE];
};

struct DisplayTimer
{
    s8 baseTotal;
    s8 extendedTotal;
    s8 remaining;
};

struct Durations
{
    u8 total;
    u8 remaining;
};

static void CB2_BattleInfoMenu(void);
static void Task_BattleInfoLoadPage(u32 taskId);
static void Task_BattleMenuStatus_HandleInput(u32 taskId);
static void BattleInfoInitBgs(void);
static u32 GetSelectedBattler(void);
static struct Pokemon *BattleInfoGetBattlerPartyMon(u32 battlerId);
static void PrintTextOnWindow(u32 windowId, u32 fontId, u32 x, u32 y, const u8 *colors, const u8 *text);
static const u8 *GetSideTrainerName(u32 side);
static const u8 *GetTrainerNameForBattler(u32 battler);
static u32 MakeEven(u32 value);
static u32 PixelsToTiles(u32 width);
static void SetBgTile(s32 x, u32 y, u32 tileNum);
static void FillBgRect(u32 x, u32 y, u32 width, u32 height, u32 tileNum);
static void DrawHeaderBoxRow(u32 cornerLeftTile, u32 fillTile, u32 cornerRightTile, s32 x, u32 y, u32 width);
static void CycleToPreviousBattler(void);
static void CycleToNextBattler(void);
static void CycleToBattlerAtTop(void);
static void CycleToBattlerAtBottom(void);
static void BattleInfoLoadSpritesGfx(void);
static void BattleInfoDestroySprite(u8 *spriteId);
static u32 BattleInfoCreateGimmickIndicator(u32 battler, s16 x, s16 y);
static void BattleInfoUpdateGimmickIndicator(u32 battler, u32 gimmickSpriteId);
static u32 BattleInfoCreateMonIcon(struct Pokemon *mon, s16 x, s16 y);
static void BattleInfoDestroyMonIcon(u8 *iconSpriteId);
static u32 BattleInfoCreateAilmentStatusIcon(u32 battler, s16 x, s16 y);
static void BattleInfoUpdateAilmentStatusIcon(u32 battler, s16 x, s16 y, u8 *dst);
static u32 BattleInfoCreateHpBarSprite(u32 tileTag, s16 x, s16 y, u32 numSegments);
static void CreateHpBarEndCapSprites(struct Sprite *hpBarSprite);
static void BattleInfoUpdateHpBarSprite(u32 battler, u32 hpBarSpriteId);
static void BattleInfoResetSpriteIds(void);
static void DestroyAllBattleInfoSprites(struct BattleInfoSprites *sprites);
static void Overview_Enter(void);
static void Overview_HandleInput(u32 taskId);
static void Overview_Exit(void);
static void Overview_CreateWindows(void);
static void Overview_InitCardValues(void);
static void Overview_DrawCards(void);
static void Overview_DrawCard(struct BattleInfoCard *card);
static void Overview_PrintMonAndGender(struct BattleInfoCard *card, struct Pokemon *mon);
static void Overview_CreateGimmickIndicator(struct BattleInfoCard *card);
static void Overview_CreateMonAndStatusIcon(struct BattleInfoCard *card, struct Pokemon *mon);
static void Overview_CreateHpBar(struct BattleInfoCard *card);
static void Overview_ComputeTrainerNameBoxLayout(u32 labelWidth, u32 centerRow, u32 *outTextLenTiles, u32 *outHeaderX, u32 *outHeaderWidth);
static void Overview_DrawStatusCard(u32 battler, u32 x, u32 y, bool32 isSelected);
static void Overview_DrawBackground(void);
static void Overview_DrawTrainerNameBox(u32 side);
static void Overview_DrawCardBackground(const struct BattleInfoCard *card, bool32 isSelected);
static void Overview_UpdateCardSelectionHighlight(u32 oldSelectedIndex);
static void Overview_UpdateOldSelectedCard(u32 oldSelectedIndex);
static void Overview_UpdateNewSelectedCard(void);
static void Overview_DrawNameBoxes(void);
static void Overview_DrawLabels(void);
static void Overview_DrawTrainerLabels(u32 side);
static void Overview_DrawMultiTrainerLabels(u32 side);
static void Overview_DrawMultiTrainerNameBoxes(u32 side);
static void Overview_ComputeHeaderBoxAtCard(const struct BattleInfoCard *card, const u8 *label, u32 *outHeaderX, u32 *outWidth);
static void Overview_DrawHeaderBoxWidth(s32 x, u32 y, u32 width, u32 side);
static void Overview_MoveCursor(u32 direction);
static void Detail_Enter(void);
static void Detail_HandleInput(u32 taskId);
static void Detail_Exit(void);
static void Detail_CreateWindows(void);
static void Detail_DrawLRButtonWindows(void);
static void Detail_DrawStatLabels(void);
static void Detail_RefreshSelectedBattler(u32 battler);
static void Detail_DrawBoxRow(u32 battler);
static void Detail_RefreshHeader(u32 battler);
static void Detail_RefreshMonTypes(u32 battler);
static void Detail_PrintMonName(u32 windowId, struct Pokemon *mon, u32 levelX);
static u32 Detail_DisplayMonGender(u32 windowId, struct Pokemon *mon);
static u32 Detail_DisplayMonLevel(u32 windowId, struct Pokemon *mon, u32 genderX);
static void Detail_RefreshItemAbilityWindow(u32 battler);
static void Detail_PrintHeldItemText(u32 windowId, u32 battlerId);
static void Detail_PrintAbilityText(u32 windowId, u32 battlerId);
static void Detail_RefreshStatPips(u32 battler);
static void Detail_RefreshIcon(u32 battler);
static void Detail_CreateHpBar(u32 battler);
static void Detail_RefreshHpBar(u32 battler);
static void Detail_CreateGimmickIndicator(u32 battler);
static void Detail_RefreshStatusIcon(u32 battler);
static void Detail_RefreshGimmickIndicator(u32 battler);
static void Detail_InitEffectsList(u32 battler);
static void Detail_CycleBattler(s32 direction);
static bool32 Detail_TryMoveEffectCursor(s32 direction);
static void Detail_RefreshEffectsSection(void);
static void Detail_RefreshEffectsWindow(void);
static void Detail_RefreshDescriptionWindow(void);
static void Detail_RefreshEffectsScrollbar(void);
static void Detail_UpdateScrollbarLane(bool32 hasScrollbar);
static void Detail_BuildActiveEffectsForBattler(u32 battler);
static void TryAddActiveStatus(u32 label, u32 timerOrFlag, u32 side);
static void TryAddActiveStatusTimer(u32 label, u32 remaining, u32 baseTotal, u32 side);
static void TryAddActiveStatusInternal(u32 label, u32 timerOrFlag, u32 baseTotal, u32 side, bool32 isTimer);
static void SetRemainingDuration(struct DisplayTimer *timer);
static u32 GetStatusEffectFromWeather(void);
static void TryAddActiveWeather(u32 label, u32 side);
static u32 GetStatusEffectFromTerrain(void);
static void TryAddActiveTerrain(u32 label, u32 side);
static void TryAddActiveFieldStatus(u32 label, u32 fieldStatus, u32 timer, u32 totalTimer, u32 side);
static void TryAddActiveScreen(u32 label, u32 sideStatus, u32 remaining, u32 extendedTotal, u32 side);
static void TryAddActiveSideStatus(u32 label, u32 sideStatus, u32 timer, u32 totalTimer, u32 side);
static void TryAddActiveQueuedStatus(u32 label, u32 id, u32 timer, u32 totalTimer, u32 side);
static void TryAddActiveThirdType(u32 battler, u32 side);

static EWRAM_DATA struct BattleInfoMenuData *sBattleInfoData = NULL;

static const u32 sBattleInfoMenuBgTiles[] = INCBIN_U32("graphics/battle_interface/battle_info/menu.4bpp");
static const u16 sBattleInfoMenuBgPalette[] = INCBIN_U16("graphics/battle_interface/battle_info/menu.gbapal");
static const u16 sBattleInfoMenuDetailsBaseTilemap[] = INCBIN_U16("graphics/battle_interface/battle_info/active_battlers_details.bin");
static const u16 sBattleInfoMenuOverviewBaseTilemap[] = INCBIN_U16("graphics/battle_interface/battle_info/active_battlers_overview.bin");

static const u8 sBattleInfoHpBarEndcapGfx[] = INCBIN_U8("graphics/battle_interface/battle_info/hpbar_endcap.4bpp");
static const u8 sBattleInfoDetailEffectsScrollbarGfx[] = INCBIN_U8("graphics/battle_interface/battle_info/scrollbar.4bpp");
static const u16 sBattleInfoDetailEffectsScrollbarPal[] = INCBIN_U16("graphics/battle_interface/battle_info/scrollbar.gbapal");
static const u8 sBattleInfoDetailStatPipGfx[] = INCBIN_U8("graphics/battle_interface/battle_info/stat_slot_indicators.4bpp");

static const u8 sTextColor_BattleInfo_Default[] = {0, 1, 2};
static const u8 sTextColor_BattleInfo_Male[] = {0, 8, 9};
static const u8 sTextColor_BattleInfo_Female[] = {0, 4, 5};

static const u8 *const sBattleInfoDetailStatLabels[NUM_BATTLE_STATS - 1] =
{
    COMPOUND_STRING("Attack"),
    COMPOUND_STRING("Defense"),
    COMPOUND_STRING("Sp. Atk"),
    COMPOUND_STRING("Sp. Def"),
    COMPOUND_STRING("Speed"),
    COMPOUND_STRING("Accuracy"),
    COMPOUND_STRING("Evasion"),
};

static const u8 sBattleInfoDetailStatIds[NUM_BATTLE_STATS - 1] =
{
    STAT_ATK,
    STAT_DEF,
    STAT_SPATK,
    STAT_SPDEF,
    STAT_SPEED,
    STAT_ACC,
    STAT_EVASION,
};

static const struct SpriteSheet sSpriteSheet_BattleInfoHpBarEndcap =
{
    sBattleInfoHpBarEndcapGfx, sizeof(sBattleInfoHpBarEndcapGfx), B_INFO_HP_BAR_ENDCAP_TAG
};

static const struct SpritePalette sSpritePalette_BattleInfoHpBar =
{
    gBattleInterface_BallDisplayPal, B_INFO_HP_BAR_PAL_TAG
};

static const struct SpriteSheet sSpriteSheet_BattleInfoDetailEffectsScrollbar =
{
    sBattleInfoDetailEffectsScrollbarGfx, sizeof(sBattleInfoDetailEffectsScrollbarGfx), B_INFO_DETAIL_EFFECTS_SCROLLBAR_TILE_TAG
};

static const struct SpritePalette sSpritePalette_BattleInfoDetailEffectsScrollbar =
{
    sBattleInfoDetailEffectsScrollbarPal, B_INFO_DETAIL_EFFECTS_SCROLLBAR_PAL_TAG
};

static const struct OamData sOamData_BattleInfoHpBar =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(32x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoHpBar =
{
    .tileTag = B_INFO_HP_BAR_TILE_TAG_BASE,
    .paletteTag = B_INFO_HP_BAR_PAL_TAG,
    .oam = &sOamData_BattleInfoHpBar,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct Subsprite sBattleInfoHpBarSubsprites[] =
{
    {
        .x = -16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 0,
        .priority = 0
    },
    {
        .x = 16,
        .y = 0,
        .shape = SPRITE_SHAPE(32x8),
        .size = SPRITE_SIZE(32x8),
        .tileOffset = 4,
        .priority = 0
    }
};

static const struct SubspriteTable sBattleInfoHpBarSubspriteTable[] =
{
    {ARRAY_COUNT(sBattleInfoHpBarSubsprites), sBattleInfoHpBarSubsprites}
};

static const struct OamData sOamData_BattleInfoHpBarEndcap =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_LeftEndcap[] = {
    ANIMCMD_FRAME(0, 0, .hFlip = FALSE),
    ANIMCMD_END
};

static const union AnimCmd sAnim_RightEndcap[] = {
    ANIMCMD_FRAME(0, 0, .hFlip = TRUE),
    ANIMCMD_END
};

static const union AnimCmd *const sHpBarEndcapAnimTable[] = {
    sAnim_LeftEndcap,
    sAnim_RightEndcap,
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoHpBarEndcap =
{
    .tileTag = B_INFO_HP_BAR_ENDCAP_TAG,
    .paletteTag = B_INFO_HP_BAR_PAL_TAG,
    .oam = &sOamData_BattleInfoHpBarEndcap,
    .anims = sHpBarEndcapAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy
};

static const struct OamData sOamData_BattleInfoDetailEffectsScrollbar =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(8x8),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(8x8),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_BattleInfoDetailEffectsScrollbar =
{
    .tileTag = B_INFO_DETAIL_EFFECTS_SCROLLBAR_TILE_TAG,
    .paletteTag = B_INFO_DETAIL_EFFECTS_SCROLLBAR_PAL_TAG,
    .oam = &sOamData_BattleInfoDetailEffectsScrollbar,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct BgTemplate sBattleInfoMenuBgTemplates[] =
{
    [B_INFO_TEXT_BG] = {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0,
    },
    [B_INFO_BACKDROP_BG] = {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 30,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0,
    },
};

static const struct WindowTemplate sBattleInfoMenuWindowTemplates[B_INFO_OVERVIEW_WIN_COUNT + 1] =
{
    [B_INFO_OVERVIEW_WIN_LABEL_TOP] = {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 0,
        .tilemapTop = B_INFO_LABEL_TOP_Y,
        .width = B_INFO_LABEL_WIDTH,
        .height = B_INFO_LABEL_HEIGHT,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    [B_INFO_OVERVIEW_WIN_LABEL_BOTTOM] = {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 0,
        .tilemapTop = B_INFO_LABEL_BOTTOM_Y,
        .width = B_INFO_LABEL_WIDTH,
        .height = B_INFO_LABEL_HEIGHT,
        .paletteNum = 15,
        .baseBlock = 1 + B_INFO_LABEL_SIZE,
    },
    [B_INFO_OVERVIEW_WIN_COUNT] = DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sBattleInfoDetailWindowTemplates[WIN_DETAIL_COUNT + 1] =
{
    [WIN_DETAIL_HEADER] = {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 1,
        .tilemapTop = 0,
        .width = 15,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    [WIN_DETAIL_TYPES] =
    {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 1,
        .tilemapTop = 2,
        .width = 15,
        .height = 2,
        .paletteNum = 13,
        .baseBlock = 31,
    },
    [WIN_DETAIL_ITEM_ABILITY] = {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 7,
        .tilemapTop = 4,
        .width = 9,
        .height = 6,
        .paletteNum = 15,
        .baseBlock = 61,
    },
    [WIN_DETAIL_STAT_LABELS] = {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 1,
        .tilemapTop = 11,
        .width = 6,
        .height = 9,
        .paletteNum = 15,
        .baseBlock = 115,
    },
    [WIN_DETAIL_STATS] =
    {
        .bg = B_INFO_TEXT_BG,
        .tilemapLeft = 8,
        .tilemapTop = 11,
        .width = 6,
        .height = 9,
        .paletteNum = 15,
        .baseBlock = 169,
    },
    [WIN_DETAIL_EFFECTS] = {
        .bg = 0,
        .tilemapLeft = 16,
        .tilemapTop = 0,
        .width = 13,
        .height = 12,
        .paletteNum = 15,
        .baseBlock = 223,
    },
    [WIN_DETAIL_DESCRIPTION] = {
        .bg = 0,
        .tilemapLeft = 16,
        .tilemapTop = 12,
        .width = 13,
        .height = 8,
        .paletteNum = 15,
        .baseBlock = 379,
    },
    [WIN_DETAIL_COUNT] = DUMMY_WIN_TEMPLATE
};

struct
{
    void (*enter)(void);
    TaskFunc handleInput;
    void (*exit)(void);
} static const sBattleInfoPageHandlers[] =
{
    [B_INFO_PAGE_OVERVIEW] =
    {
        .enter = Overview_Enter,
        .handleInput = Overview_HandleInput,
        .exit = Overview_Exit
    },
    [B_INFO_PAGE_DETAIL] =
    {
        .enter = Detail_Enter,
        .handleInput = Detail_HandleInput,
        .exit = Detail_Exit
    }
};

struct
{
    const u8 *name;
    const u8 *description;
} static const sBattleInfoEffects[INFO_COUNT] =
{
    [INFO_HARSH_SUNLIGHT] =
    {
        COMPOUND_STRING("Harsh Sunlight"),
        COMPOUND_STRING("Boosts the damage dealt by Fire-type moves by 50% and halves the damage dealt by Water-type moves.")
    },
    [INFO_RAIN] =
    {
        COMPOUND_STRING("Rain"),
        COMPOUND_STRING("Boosts the damage dealt by Water-type moves by 50% and halves the damage dealt by Fire-type moves.")
    },
    [INFO_SANDSTORM] =
    {
        COMPOUND_STRING("Sandstorm"),
        COMPOUND_STRING("Pokémon that are not Rock, Ground, or Steel types take damage equal to 1/16 of their max HP at the end of every turn. Boosts the Sp. Def stats of Rock-type Pokémon by 50%.")
    },
    [INFO_SNOW] =
    {
        COMPOUND_STRING("Snow"),
        COMPOUND_STRING("Boosts the Defense stats of Ice-type Pokémon by 50%.")
    },
    [INFO_ELECTRIC_TERRAIN] =
    {
        COMPOUND_STRING("Electric Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Electric-type moves boosted by 30% and they cannot fall asleep.")
    },
    [INFO_GRASSY_TERRAIN] =
    {
        COMPOUND_STRING("Grassy Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Grass-type moves boosted by 30% and they have 1/16 of their max HP restored at the end of every turn.")
    },
    [INFO_MISTY_TERRAIN] =
    {
        COMPOUND_STRING("Misty Terrain"),
        COMPOUND_STRING("Halves the damage dealt by Dragon-type moves used against Pokémon on the ground. Pokémon on the ground are also immune to status conditions and cannot become confused.")
    },
    [INFO_TRICK_ROOM] =
    {
        COMPOUND_STRING("Trick Room"),
        COMPOUND_STRING("Pokémon with lower Speed stats move first.")
    },
    [INFO_MAGIC_ROOM] =
    {
        COMPOUND_STRING("Magic Room"),
        COMPOUND_STRING("Most held items do not work.")
    },
    [INFO_WONDER_ROOM] =
    {
        COMPOUND_STRING("Wonder Room"),
        COMPOUND_STRING("Pokémon's Defense and Sp. Def stats are swapped.")
    },
    [INFO_CRITICAL_HIT_BOOST] =
    {
        COMPOUND_STRING("Critical Hit Boost"),
        COMPOUND_STRING("The Pokémon's attacks are more likely to be critical hits.")
    },
    [INFO_CONFUSION] =
    {
        COMPOUND_STRING("Confused"),
        COMPOUND_STRING("For 1-4 turns, the Pokémon has a 1-in-3 chance of hurting itself.")
    },
    [INFO_INFATUATION] =
    {
        COMPOUND_STRING("Infatuation"),
        COMPOUND_STRING("The Pokémon has a 50% chance of being unable to use its moves while the Pokémon that gave it the Infatuated status is on the field.")
    },
    [INFO_NIGHTMARE] =
    {
        COMPOUND_STRING("Nightmare"),
        COMPOUND_STRING("The Pokémon will lose HP each turn as long as it is sleeping.")
    },
    [INFO_DROWSY] =
    {
        COMPOUND_STRING("Drowsy"),
        COMPOUND_STRING("The Pokémon will fall asleep at the end of the next turn after becoming drowsy.")
    },
    [INFO_ENCORE] =
    {
        COMPOUND_STRING("Encore"),
        COMPOUND_STRING("The Pokémon can only use its last move.")
    },
    [INFO_NO_ABILITY] =
    {
        COMPOUND_STRING("No Ability"),
        COMPOUND_STRING("The Pokémon's Ability loses its effect.")
    },
    [INFO_TORMENT] =
    {
        COMPOUND_STRING("Unable to Repeat"),
        COMPOUND_STRING("The Pokémon cannot use the same move twice in a row.")
    },
    [INFO_TAILWIND] =
    {
        COMPOUND_STRING("Tailwind"),
        COMPOUND_STRING("Doubles the Pokémon's Speed stat.")
    },
    [INFO_LUCKY_CHANT] =
    {
        COMPOUND_STRING("Lucky Chant"),
        COMPOUND_STRING("The opponent's moves won't result in a critical hit.")
    },
    [INFO_GRUDGE] =
    {
        COMPOUND_STRING("Grudge"),
        COMPOUND_STRING("If the Pokémon faints as a result of a move, the PP of that move will be reduced to 0.")
    },
    [INFO_HEALING_PREVENTED] =
    {
        COMPOUND_STRING("Healing Prevented"),
        COMPOUND_STRING("The Pokémon is unable to restore HP through moves, Abilities, or held items.")
    },
    [INFO_IDENTIFIED] =
    {
        COMPOUND_STRING("Identified"),
        COMPOUND_STRING("The Pokémon will be hit by certain moves that usually wouldn't affect it. If the Pokémon's evasiveness has been boosted, the benefits will be ignored when it is attacked.")
    },
    [INFO_MOVE_DISABLED] =
    {
        COMPOUND_STRING("Move Disabled"),
        COMPOUND_STRING("A move cannot be used.")
    },
    [INFO_CANT_ESCAPE] =
    {
        COMPOUND_STRING("Can't Escape"),
        COMPOUND_STRING("The Pokémon cannot be switched out of battle.")
    },
    [INFO_LOCK_ON] =
    {
        COMPOUND_STRING("Lock-On"),
        COMPOUND_STRING("On the next turn after gaining the Locked On status, the Pokémon's move will not miss if targeting the Pokémon that was locked onto.")
    },
    [INFO_EMBARGO] =
    {
        COMPOUND_STRING("Embargo"),
        COMPOUND_STRING("The Pokémon cannot use its held item and no items can be used on it.")
    },
    [INFO_CHARGE] =
    {
        COMPOUND_STRING("Electric Boost"),
        COMPOUND_STRING("The power of the next Electric-type move used by the Pokémon will be doubled.")
    },
    [INFO_GRAVITY] =
    {
        COMPOUND_STRING("Gravity"),
        COMPOUND_STRING("Boosts the accuracy of moves by 67%. Pokémon such as Flying types or ones with the Levitate Ability become grounded. Moves that involve flying or leaping cannot be used.")
    },
    [INFO_MIST] =
    {
        COMPOUND_STRING("Mist"),
        COMPOUND_STRING("The Pokémon's stats won't be lowered.")
    },
    [INFO_SAFEGUARD] =
    {
        COMPOUND_STRING("Safeguard"),
        COMPOUND_STRING("The Pokémon is immune to status conditions and cannot become confused.")
    },
    [INFO_STEALTH_ROCK] =
    {
        COMPOUND_STRING("Stealth Rock"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage equal to 1/8 of their max HP. This damage differs depending on the Pokémon's type matchup with the Rock type.")
    },
    [INFO_STOCKPILING] =
    {
        COMPOUND_STRING("Stockpiling"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def stats are boosted by 1 stage for each time it has used Stockpile.")
    },
    [INFO_TAUNT] =
    {
        COMPOUND_STRING("Taunted"),
        COMPOUND_STRING("The Pokémon can use only attacks.")
    },
    [INFO_TELEKINESIS] =
    {
        COMPOUND_STRING("Telekinesis"),
        COMPOUND_STRING("Moves used against the Pokémon will hit without fail, except for one-hit KO moves. Also, Ground-type moves won't hit the Pokémon.")
    },
    [INFO_MAGNET_RISE] =
    {
        COMPOUND_STRING("Magnet Rise"),
        COMPOUND_STRING("The Pokémon floats off the ground, making it immune to Ground-type moves, as well as the Spikes, Toxic Spikes, and Sticky Web statuses.")
    },
    [INFO_TOXIC_SPIKES] =
    {
        COMPOUND_STRING("Toxic Spikes"),
        COMPOUND_STRING("Pokémon that switch into battle will be poisoned or, if 2 layers of Toxic Spikes are set, badly poisoned. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_MUD_SPORT] =
    {
        COMPOUND_STRING("Mud Sport"),
        COMPOUND_STRING("The power of Electric-type moves will be halved.")
    },
    [INFO_WISH] =
    {
        COMPOUND_STRING("Wish"),
        COMPOUND_STRING("At the end of the next turn after the Wish status is activated, the HP of the Pokémon in the affected spot will be restored by 1/2 of the max HP of the Pokémon that caused the status.")
    },
    [INFO_STICKY_WEB] =
    {
        COMPOUND_STRING("Sticky Web"),
        COMPOUND_STRING("Pokémon that switch into battle will have their Speed stats lowered by 1 stage. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_INGRAIN] =
    {
        COMPOUND_STRING("Ingrained"),
        COMPOUND_STRING("The Pokémon gains 1/16 of its max HP at the end of every turn. It becames rooted on the ground and cannot be switched out.")
    },
    [INFO_CURSE] =
    {
        COMPOUND_STRING("Cursed"),
        COMPOUND_STRING("The Pokémon loses 1/4 of its max HP at the end of every turn.")
    },
    [INFO_TRICK_OR_TREAT] =
    {
        COMPOUND_STRING("Trick-or-Treating"),
        COMPOUND_STRING("The Pokémon gains the Ghost type.")
    },
    [INFO_LIGHT_SCREEN] =
    {
        COMPOUND_STRING("Light Screen"),
        COMPOUND_STRING("Halves the damage taken from special moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_REFLECT] =
    {
        COMPOUND_STRING("Reflect"),
        COMPOUND_STRING("Halves the damage taken from physical moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_IMPRISON] =
    {
        COMPOUND_STRING("Sealing Off"),
        COMPOUND_STRING("Any moves known by the Pokémon that caused this status cannot be used by its opponents.")
    },
    [INFO_PERISHING] =
    {
        COMPOUND_STRING("Perishing"),
        COMPOUND_STRING("The Pokémon will faint 3 turns after gaining the Perishing status.")
    },
    [INFO_SPIKES] =
    {
        COMPOUND_STRING("Spikes"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage equal to 1/8 of their max HP. This damage will increase if 2 layers of Spikes are set, and again if 3 layers are set. Pokémon such as Flying types or ones with the Levitate Ability are unaffected.")
    },
    [INFO_WATER_SPORT] =
    {
        COMPOUND_STRING("Water Sport"),
        COMPOUND_STRING("The power of Fire-type moves will be halved.")
    },
    [INFO_DESTINY_BOND] =
    {
        COMPOUND_STRING("Destiny Bound"),
        COMPOUND_STRING("If the Pokémon is knocked out by an opponent, that opponent will also be knocked out.")
    },
    [INFO_FORESTS_CURSE] =
    {
        COMPOUND_STRING("Forest's Curse"),
        COMPOUND_STRING("The Pokémon gains the Grass type.")
    },
    [INFO_LEECH_SEED] =
    {
        COMPOUND_STRING("Leech Seeded"),
        COMPOUND_STRING("The Pokémon takes damage equal to 1/8 of its max HP at the end of every turn. Whichever Pokémon is in the spot of the Pokémon that caused the Leech Seeded status has its HP restored by the same amount.")
    },
    [INFO_BOUND] =
    {
        COMPOUND_STRING("Bound"),
        COMPOUND_STRING("For 4-5 turns, the Pokémon takes damage equal to 1/8 of its max HP at the end of every turn. It cannot be switched out of battle.")
    },
    [INFO_BIDE] =
    {
        COMPOUND_STRING("Bide"),
        COMPOUND_STRING("The Pokémon endures attacks for two turns, then strikes back to inflict double the damage it has taken.")
    },
    [INFO_RAMPAGING] =
    {
        COMPOUND_STRING("Rampaging"),
        COMPOUND_STRING("For 2-3 turns, the Pokémon continues its attack and is unable to take any other actions. After that, it becomes confused.")
    },
    [INFO_FUTURE_ATTACK] =
    {
        COMPOUND_STRING("Future Attack"),
        COMPOUND_STRING("The Pokémon in the targeted spot will take damage 2 turns after the Future Attack status is activated.")
    },
    [INFO_UPROAR] =
    {
        COMPOUND_STRING("Uproar"),
        COMPOUND_STRING("For 3 turns, the Pokémon continues its attack and is unable to take any other actions. During this time, no Pokémon on the field can fall asleep.")
    },
    [INFO_AQUA_RING] =
    {
        COMPOUND_STRING("Aqua Ring"),
        COMPOUND_STRING("The Pokémon has 1/16 of its max HP restored at the end of every turn.")
    },
    [INFO_AUTOTOMIZE] =
    {
        COMPOUND_STRING("Autotomize"),
        COMPOUND_STRING("The Pokémon's weight is reduced, and its Speed is sharply increased.")
    },
    [INFO_SMACK_DOWN] =
    {
        COMPOUND_STRING("Landed"),
        COMPOUND_STRING("The Pokémon is now grounded and can be affected by Ground-type moves.")
    },
    [INFO_FAIRY_LOCK] =
    {
        COMPOUND_STRING("Fairy Locked"),
        COMPOUND_STRING("No Pokémon on the field can be switched out of battle until the end of the next turn after the Fairy Locked status is activated.")
    },
    [INFO_RAINBOW] =
    {
        COMPOUND_STRING("Rainbow"),
        COMPOUND_STRING("The additional effects of moves are more likely to occur.")
    },
    [INFO_SWAMP] =
    {
        COMPOUND_STRING("Swamp"),
        COMPOUND_STRING("Speed is reduced by 75% in swampy conditions.")
    },
    [INFO_SEA_OF_FIRE] =
    {
        COMPOUND_STRING("Sea of Fire"),
        COMPOUND_STRING("Pokémon that are not Fire types will take damage every turn.")
    },
    [INFO_EXTREMELY_HARSH_SUNLIGHT] =
    {
        COMPOUND_STRING("Extremely Harsh Sunlight"),
        COMPOUND_STRING("Boosts the power of Fire-type moves and protects Pokémon from Water-type moves.")
    },
    [INFO_HEAVY_RAIN] =
    {
        COMPOUND_STRING("Heavy Rain"),
        COMPOUND_STRING("Boosts the power of Water-type moves and protects Pokémon from Fire-type moves.")
    },
    [INFO_STRONG_WINDS] =
    {
        COMPOUND_STRING("Strong Winds"),
        COMPOUND_STRING("The power of moves that are super effective against Flying-type Pokémon is decreased.")
    },
    [INFO_PSYCHIC_TERRAIN] =
    {
        COMPOUND_STRING("Psychic Terrain"),
        COMPOUND_STRING("Pokémon on the ground have the power of their Psychic-type moves boosted by 30% and they are immune to priority moves.")
    },
    [INFO_THROAT_CHOP] =
    {
        COMPOUND_STRING("Throat Chopped"),
        COMPOUND_STRING("The Pokémon cannot use any sound-based moves for 2 turns.")
    },
    [INFO_AURORA_VEIL] =
    {
        COMPOUND_STRING("Aurora Veil"),
        COMPOUND_STRING("Halves the damage taken from physical and special moves. In Double Battles, this damage is reduced by 1/3 instead.")
    },
    [INFO_LASER_FOCUS] =
    {
        COMPOUND_STRING("Laser Focus"),
        COMPOUND_STRING("The next move used will always result in a critical hit.")
    },
    [INFO_TAR_SHOT] =
    {
        COMPOUND_STRING("Tar Shot"),
        COMPOUND_STRING("The Pokémon has been made weaker to Fire-type moves.")
    },
    [INFO_OCTOLOCK] =
    {
        COMPOUND_STRING("Octolock"),
        COMPOUND_STRING("The Pokémon's Defense and Sp. Def are both lowered with each passing turn.")
    },
    [INFO_WIDE_OPEN] =
    {
        COMPOUND_STRING("Wide Open"),
        COMPOUND_STRING("Opponents' moves will not miss the Pokémon and will deal double damage.")
    },
    // G-Max effects
    [INFO_G_MAX_WILDFIRE] =
    {
        COMPOUND_STRING("G-Max Wildfire"),
        COMPOUND_STRING("Pokémon that are not Fire types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_VOLCALITH] =
    {
        COMPOUND_STRING("G-Max Volcalith"),
        COMPOUND_STRING("Pokémon that are not Rock types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_STEELSURGE] =
    {
        COMPOUND_STRING("G-Max Steelsurge"),
        COMPOUND_STRING("Pokémon that switch into battle will take damage.")
    },
    [INFO_G_MAX_VINE_LASH] =
    {
        COMPOUND_STRING("G-Max Vine Lash"),
        COMPOUND_STRING("Pokémon that are not Grass types will take damage every turn for four turns.")
    },
    [INFO_G_MAX_CANNONADE] =
    {
        COMPOUND_STRING("G-Max Cannonade"),
        COMPOUND_STRING("Pokémon that are not Water types will take damage every turn for four turns.")
    },
    [INFO_FOG] =
    {
        COMPOUND_STRING("Fog"),
        COMPOUND_STRING("All moves are less accurate, apart from moves that are always sure to hit.")
    },
    [INFO_SALT_CURE] =
    {
        COMPOUND_STRING("Salt Cured"),
        COMPOUND_STRING("The Pokémon takes damage equal to 1/16 of its max HP at the end of every turn. If the Pokémon is a Steel type or Water type, it takes damage equal to 1/8 of its max HP instead.")
    },
    [INFO_SYRUPY] =
    {
        COMPOUND_STRING("Syrupy"),
        COMPOUND_STRING("The Pokémon's Speed stat is lowered by 1 stage at the end of every turn.")
    },
    [INFO_RECHARGING] =
    {
        COMPOUND_STRING("Recharging"),
        COMPOUND_STRING("The Pokémon cannot take any actions for 1 turn.")
    },
    [INFO_CHARGING] =
    {
        COMPOUND_STRING("Charging"),
        COMPOUND_STRING("The Pokémon spends 1 turn charging before using a move.")
    },
    [INFO_SKY_HIGH] =
    {
        COMPOUND_STRING("Sky-High"), // Fly, Bounce, Sky Drop
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, excluding moves such as Thunder, Hurricane, and Smack Down. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_SUBMERGED] =
    {
        COMPOUND_STRING("Submerged"), // Dive
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, but Surf and Whirlpool will hit and will deal double damage. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_UNDERGROUND] =
    {
        COMPOUND_STRING("Underground"), // Dig
        COMPOUND_STRING("The Pokémon cannot be hit by most moves, but Earthquake will hit and will deal double damage. The Pokémon is also unaffected by the terrain.")
    },
    [INFO_CONCEALED] =
    {
        COMPOUND_STRING("Concealed"), // Shadow Force, Phantom Force
        COMPOUND_STRING("The Pokémon cannot be hit by moves and is unaffected by the terrain.")
    },
    [INFO_MINIMIZED] =
    {
        COMPOUND_STRING("Minimized"),
        COMPOUND_STRING("Moves such as Supercell Slam, Body Slam, Dragon Rush, Flying Press, Heat Crash, and Heavy Slam will not miss the Pokémon and will deal double damage.")
    },
    [INFO_ATK_DEF_SWAPPED] =
    {
        COMPOUND_STRING("Atk/Def Swapped"), // Power Trick
        COMPOUND_STRING("The Pokémon's Attack and Defense stats are swapped.")
    },
    [INFO_FLASH_FIRE] =
    {
        COMPOUND_STRING("Flash Fire"),
        COMPOUND_STRING("Boosts the power of the Pokémon's Fire-type moves by 50%.")
    },
    [INFO_MICLE_BERRY] =
    {
        COMPOUND_STRING("Micle Berry"),
        COMPOUND_STRING("Boosts the accuracy of the Pokémon's next move by 20%.")
    },
};

////////////////////
// INITIALIZATION //
////////////////////

void CB2_BattleInfoFromBattle(void)
{
    sBattleInfoData = AllocZeroed(sizeof(struct BattleInfoMenuData));
    
    if (sBattleInfoData == NULL)
        SetMainCallback2(ReshowBattleScreenAfterMenu);
    else
    {
        sBattleInfoData->menuState = B_INFO_STATE_ENTER_PAGE;
        sBattleInfoData->page = B_INFO_PAGE_OVERVIEW;
        
        SetMainCallback2(CB2_BattleInfoMenu);
    }
}

static void BattleInfoVBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void BattleInfoMainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void CB2_BattleInfoMenu(void)
{
    switch (gMain.state)
    {
        case 0:
            SetVBlankHBlankCallbacksToNull();
            ClearScheduledBgCopiesToVram();
            gMain.state++;
            break;
        case 1:
            ScanlineEffect_Stop();
            FreeAllSpritePalettes();
            ResetPaletteFade();
            ResetSpriteData();
            ResetTasks();
            BattleInfoResetSpriteIds();
            gPaletteFade.bufferTransferDisabled = TRUE;
            gMain.state++;
            break;
        case 2:
            BattleInfoInitBgs();
            gMain.state++;
            break;
        case 3:
            DeactivateAllTextPrinters();
            BattleInfoLoadSpritesGfx();
            gMain.state++;
            break;
        case 4:
            BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            gPaletteFade.bufferTransferDisabled = FALSE;
            gMain.state++;
            break;
        case 5:
            CreateTask(Task_BattleInfoLoadPage, 0);
            
            SetVBlankCallback(BattleInfoVBlankCB);
            SetMainCallback2(BattleInfoMainCB);
            break;
    }
}

static void BattleInfoInitBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetBgsAndClearDma3BusyFlags(FALSE);
    
    CpuFill16(0, (void *)BG_CHAR_ADDR(0), BG_CHAR_SIZE);
    CpuFill16(0, (void *)BG_CHAR_ADDR(2), BG_CHAR_SIZE);
    CpuFill16(0, (void *)BG_CHAR_ADDR(3), BG_CHAR_SIZE);

    InitBgsFromTemplates(0, sBattleInfoMenuBgTemplates, ARRAY_COUNT(sBattleInfoMenuBgTemplates));
    
    SetBgTilemapBuffer(B_INFO_TEXT_BG, sBattleInfoData->bg0Tilemap);
    SetBgTilemapBuffer(B_INFO_BACKDROP_BG, sBattleInfoData->bg1Tilemap);
    
    FillBgTilemapBufferRect(B_INFO_TEXT_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    FillBgTilemapBufferRect(B_INFO_BACKDROP_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);

    ResetAllBgsPos();
    
    LoadBgTiles(B_INFO_BACKDROP_BG, sBattleInfoMenuBgTiles, sizeof(sBattleInfoMenuBgTiles), 0);
    LoadPalette(sBattleInfoMenuBgPalette, 0x00, sizeof(sBattleInfoMenuBgPalette));
    LoadPalette(stdpal_get(0), 0xF0, 0x20);
    ListMenuLoadStdPalAt(0xD0, 1);

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    
    ShowBg(B_INFO_BACKDROP_BG);
    ShowBg(B_INFO_TEXT_BG);
}

static void BattleInfoClearPage(u32 page)
{
    sBattleInfoPageHandlers[page].exit();
    FreeAllWindowBuffers();
}

static void Task_BattleInfoLoadPage(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        switch (sBattleInfoData->menuState)
        {
            case B_INFO_STATE_CLEAR_PAGE:
                BattleInfoClearPage(sBattleInfoData->page ^ 1); // Clear old page before entering the new one
                sBattleInfoData->menuState++;
                break;
            case B_INFO_STATE_ENTER_PAGE:
                sBattleInfoPageHandlers[sBattleInfoData->page].enter();
                sBattleInfoData->menuState = B_INFO_STATE_HANDLE_INPUT;
                break;
            case B_INFO_STATE_EXIT:
                BattleInfoClearPage(sBattleInfoData->page); // Clear current page before exiting
                FREE_AND_SET_NULL(sBattleInfoData);
                DestroyTask(taskId);
                SetMainCallback2(ReshowBattleScreenAfterMenu);
                break;
            case B_INFO_STATE_HANDLE_INPUT:
                gTasks[taskId].func = Task_BattleMenuStatus_HandleInput;
                sBattleInfoData->menuState++;
                break;
            case B_INFO_STATE_DONE:
                break;
        }
    }
}

static void Task_BattleMenuStatus_HandleInput(u32 taskId)
{
    sBattleInfoPageHandlers[sBattleInfoData->page].handleInput(taskId);
}

///////////////////
// OVERVIEW MENU //
///////////////////

static void Overview_Enter(void)
{
    Overview_CreateWindows();
    Overview_InitCardValues();
    Overview_DrawBackground();
    Overview_DrawCards();
    Overview_DrawLabels();
}

static void Overview_CreateWindows(void)
{
    u32 i;
    
    InitWindows(sBattleInfoMenuWindowTemplates);
    
    for (i = 0; i < ARRAY_COUNT(sBattleInfoMenuWindowTemplates); i++)
    {
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
        ClearWindowTilemap(i);
        CopyWindowToVram(i, COPYWIN_GFX);
    }
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
}

static void Overview_ComputeRowLayout(u8 *outXs, u32 numCards)
{
    u32 i;
    s32 safeLeft = B_INFO_SAFE_LEFT_TILE;
    s32 safeRight = B_INFO_SAFE_RIGHT_TILE;
    s32 safeWidth = safeRight - safeLeft;
    s32 totalWidthTiles = (numCards * B_INFO_CARD_WIDTH);
    s32 startXTile;

    startXTile = safeLeft + ((safeWidth - totalWidthTiles) / 2);

    if (startXTile < safeLeft)
        startXTile = safeLeft;

    if (startXTile + totalWidthTiles > safeRight)
        startXTile = safeRight - totalWidthTiles;

    if (startXTile < safeLeft)
        startXTile = safeLeft;

    for (i = 0; i < numCards; i++)
        outXs[i] = (startXTile + i * B_INFO_CARD_WIDTH) * 8;
}

static void Overview_InitCardValues(void)
{
    u32 i;
    s32 side;
    u32 cardSlot;
    struct SideSlot
    {
        u8 battlers[NUM_BATTLERS_PER_SIDE];
        u8 totalBattlers;
    } sideSlots[B_SIDE_COUNT] = {0};
    
    // Separate battlers of each side
    for (i = 0; i < gBattlersCount; i++)
    {
        if (IsBattlerAlive(i) || IsDoubleBattleForBattler(i))
        {
            side = GetBattlerSide(i);
            sideSlots[side].battlers[sideSlots[side].totalBattlers++] = i;
        }
    }
    
    // Init cards
    cardSlot = 0;
    
    for (side = B_SIDE_COUNT - 1; side >= 0; side--) // Battlers from the enemy side are put first
    {
        u8 rowXs[NUM_BATTLERS_PER_SIDE];
        
        Overview_ComputeRowLayout(rowXs, sideSlots[side].totalBattlers);
        
        for (i = 0; i < sideSlots[side].totalBattlers; i++)
        {
            struct BattleInfoCard *card = &sBattleInfoData->overviewPage.cards[cardSlot++];
            
            card->battler = sideSlots[side].battlers[i];
            card->x = rowXs[i];
            card->y = side == B_SIDE_PLAYER ? B_INFO_ROW_Y_PLAYER : B_INFO_ROW_Y_ENEMY;
            card->isActive = TRUE;
        }
        cardSlot += (NUM_BATTLERS_PER_SIDE - sideSlots[side].totalBattlers);
    }
}

static void Overview_DrawBackground(void)
{
    u32 i;
    struct TileCoords {
        u32 top;
        u32 height;
    } tileCoords[] = {
        { B_INFO_ROW_Y_ENEMY / 8, B_INFO_CARD_HEIGHT },
        { B_INFO_ROW_Y_PLAYER / 8, B_INFO_CARD_HEIGHT },
        { B_INFO_LABEL_TOP_Y, B_INFO_LABEL_HEIGHT },
        { B_INFO_LABEL_BOTTOM_Y, B_INFO_LABEL_HEIGHT },
    };
    
    CpuCopy16(sBattleInfoMenuOverviewBaseTilemap, sBattleInfoData->bg1Tilemap, B_INFO_TILEMAP_WIDTH * B_INFO_TILEMAP_HEIGHT * sizeof(u16));

    for (i = 0; i < ARRAY_COUNT(tileCoords); i++)
        FillBgRect(B_INFO_SAFE_LEFT_TILE, tileCoords[i].top, B_INFO_SAFE_RIGHT_TILE - B_INFO_SAFE_LEFT_TILE + 1, tileCoords[i].height, B_INFO_BG_TILE_FILL);

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        if (sBattleInfoData->overviewPage.cards[i].isActive)
            Overview_DrawCardBackground(&sBattleInfoData->overviewPage.cards[i], (i == sBattleInfoData->overviewPage.selectedCard));
    }
    Overview_DrawNameBoxes();
    
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
}

static void Overview_DrawCardBackground(const struct BattleInfoCard *card, bool32 isSelected)
{
    u32 cardTileX = card->x / 8;
    u32 cardTileY = card->y / 8;
    
    FillBgRect(cardTileX, cardTileY, B_INFO_CARD_WIDTH, B_INFO_CARD_HEIGHT, B_INFO_BG_TILE_FILL);
    
    Overview_DrawStatusCard(card->battler, cardTileX, cardTileY, isSelected);
}

static u32 GetCardTile(u32 side, bool32 isSelected, u32 role)
{
    if (side == B_SIDE_OPPONENT)
    {
        if (isSelected)
            return B_INFO_BG_TILE_CARD_OPPONENT_BASE_ACTIVE + role;
        else
            return B_INFO_BG_TILE_CARD_OPPONENT_BASE_INACTIVE + role;
    }
    else
    {
        if (isSelected)
            return B_INFO_BG_TILE_CARD_PLAYER_BASE_ACTIVE + role;
        else
            return B_INFO_BG_TILE_CARD_PLAYER_BASE_INACTIVE + role;
    }
}

static void Overview_DrawStatusCard(u32 battler, u32 x, u32 y, bool32 isSelected)
{
    u32 yi;
    u32 side = GetBattlerSide(battler);
    u32 topLeftTile     = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_TOP_LEFT);
    u32 topEdgeTile     = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_TOP_EDGE);
    u32 topRightTile    = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_TOP_RIGHT);
    u32 sideLeftTile    = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_SIDE_LEFT);
    u32 fillTile        = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_INTERIOR);
    u32 sideRightTile   = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_SIDE_RIGHT);
    u32 bottomLeftTile  = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_BOTTOM_LEFT);
    u32 bottomEdgeTile  = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_BOTTOM_EDGE);
    u32 bottomRightTile = GetCardTile(side, isSelected, B_INFO_CARD_ROLE_BOTTOM_RIGHT);

    DrawHeaderBoxRow(topLeftTile, topEdgeTile, topRightTile, x, y, B_INFO_CARD_WIDTH);
    
    for (yi = y + 1; yi < y + B_INFO_CARD_HEIGHT - 1; yi++)
        DrawHeaderBoxRow(sideLeftTile, fillTile, sideRightTile, x, yi, B_INFO_CARD_WIDTH);
    
    DrawHeaderBoxRow(bottomLeftTile, bottomEdgeTile, bottomRightTile, x, y + B_INFO_CARD_HEIGHT - 1, B_INFO_CARD_WIDTH);
}

static void Overview_DrawHeaderBoxWidth(s32 x, u32 y, u32 width, u32 side)
{
    if (max(0, x) + width > B_INFO_TILEMAP_WIDTH)
        x = B_INFO_TILEMAP_WIDTH - width;

    if (side == B_SIDE_OPPONENT)
    {
        DrawHeaderBoxRow(B_INFO_BG_TILE_HEADER_OPPONENT_TOP_LEFT, B_INFO_BG_TILE_HEADER_OPPONENT_TOP_EDGE, B_INFO_BG_TILE_HEADER_OPPONENT_TOP_RIGHT, x, y, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_HEADER_OPPONENT_SIDE_LEFT, B_INFO_BG_TILE_HEADER_OPPONENT_FILL, B_INFO_BG_TILE_HEADER_OPPONENT_SIDE_RIGHT, x, y + 1, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_HEADER_OPPONENT_BOTTOM_LEFT, B_INFO_BG_TILE_HEADER_OPPONENT_BOTTOM_EDGE, B_INFO_BG_TILE_HEADER_OPPONENT_BOTTOM_RIGHT, x, y + 2, width);
    }
    else
    {
        DrawHeaderBoxRow(B_INFO_BG_TILE_HEADER_PLAYER_TOP_LEFT, B_INFO_BG_TILE_HEADER_PLAYER_TOP_EDGE, B_INFO_BG_TILE_HEADER_PLAYER_TOP_RIGHT, x, y, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_HEADER_PLAYER_SIDE_LEFT, B_INFO_BG_TILE_HEADER_PLAYER_FILL, B_INFO_BG_TILE_HEADER_PLAYER_SIDE_RIGHT, x, y + 1, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_HEADER_PLAYER_BOTTOM_LEFT, B_INFO_BG_TILE_HEADER_PLAYER_BOTTOM_EDGE, B_INFO_BG_TILE_HEADER_PLAYER_BOTTOM_RIGHT, x, y + 2, width);
    }
}

static void Overview_DrawNameBoxes(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        Overview_DrawTrainerNameBox(B_SIDE_OPPONENT);
    
    if (IsPartnerMonFromSameTrainer(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)))
        Overview_DrawTrainerNameBox(B_SIDE_PLAYER);
    else
        Overview_DrawMultiTrainerNameBoxes(B_SIDE_PLAYER);
}

static void Overview_DrawTrainerNameBoxHelper(u32 labelWidth, u32 top, u32 centerRow, u32 side)
{
    u32 textLenTiles = 0;
    u32 headerX = 0;
    u32 headerWidth = 0;

    Overview_ComputeTrainerNameBoxLayout(labelWidth, centerRow, &textLenTiles, &headerX, &headerWidth);
    Overview_DrawHeaderBoxWidth(headerX, top, min(B_INFO_TILEMAP_WIDTH, MakeEven(textLenTiles) + 2), side);
}

static u32 Overview_GetSideCenterRow(u32 side)
{
    u32 i;
    s32 minX = -1;
    s32 maxX = -1;

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        struct BattleInfoCard *card = &sBattleInfoData->overviewPage.cards[i];
        
        if (!card->isActive || GetBattlerSide(card->battler) != side)
            continue;

        if (minX < 0 || card->x < minX)
            minX = card->x;
        if ((card->x + B_INFO_CARD_WIDTH_PIXELS) > maxX)
            maxX = card->x + B_INFO_CARD_WIDTH_PIXELS;
    }
    return (minX + maxX) / 2;
}

static void Overview_DrawTrainerNameBox(u32 side)
{
    u32 labelWidth = GetStringWidth(FONT_SMALL, GetSideTrainerName(side), 0);
    u32 top = (side == B_SIDE_PLAYER) ? B_INFO_LABEL_BOTTOM_Y : B_INFO_LABEL_TOP_Y;
    
    Overview_DrawTrainerNameBoxHelper(labelWidth, top, Overview_GetSideCenterRow(side), side);
}

static void Overview_DrawHeaderBoxAtCard(const struct BattleInfoCard *card, u32 side, const u8 *label)
{
    u32 headerX = 0;
    u32 boxWidth = 0;
    
    Overview_ComputeHeaderBoxAtCard(card, label, &headerX, &boxWidth);
    Overview_DrawHeaderBoxWidth(headerX, (side == B_SIDE_PLAYER) ? B_INFO_LABEL_BOTTOM_Y : B_INFO_LABEL_TOP_Y, boxWidth, side);
}

static void Overview_DrawMultiTrainerNameBoxes(u32 side)
{
    u32 i;
    
    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        struct BattleInfoCard *card = &sBattleInfoData->overviewPage.cards[i];
        
        if (card->isActive && GetBattlerSide(card->battler) == side)
            Overview_DrawHeaderBoxAtCard(card, side, GetTrainerNameForBattler(card->battler));
    }
}

static void Overview_ComputeTrainerNameBoxLayout(u32 labelWidth, u32 centerRow, u32 *outTextLenTiles, u32 *outHeaderX, u32 *outHeaderWidth)
{
    u32 textLenTiles = MakeEven(max(PixelsToTiles(labelWidth), 1));
    s32 headerWidth = textLenTiles + 2;
    s32 headerX = (centerRow - ((headerWidth * 8) / 2)) / 8;
    
    headerX = max(headerX, B_INFO_SAFE_LEFT_TILE);
    if (headerX + headerWidth - 1 > B_INFO_SAFE_RIGHT_TILE)
        headerX = B_INFO_SAFE_RIGHT_TILE - headerWidth + 1;

    if (outTextLenTiles != NULL)
        *outTextLenTiles = textLenTiles;
    
    *outHeaderX = headerX;
    *outHeaderWidth = headerWidth;
}

static void Overview_ComputeHeaderBoxAtCard(const struct BattleInfoCard *card, const u8 *label, u32 *outHeaderX, u32 *outWidth)
{
    s32 boxCenterPx, boxLeftPx, headerX;
    u32 labelWidth = GetStringWidth(FONT_SMALL, label, 0);
    u32 textLenTiles = MakeEven(max(PixelsToTiles(labelWidth), 1));
    s32 minTile = card->x / 8;
    s32 maxTile = minTile + B_INFO_CARD_WIDTH - 1;
    u32 boxWidth = min(B_INFO_TILEMAP_WIDTH, textLenTiles + 2);
    
    if (boxWidth > (u32)(maxTile - minTile + 1))
        boxWidth = maxTile - minTile + 1;

    boxCenterPx = card->x + B_INFO_CARD_WIDTH_PIXELS / 2;
    boxLeftPx = boxCenterPx - ((s32)boxWidth * 8) / 2;
    headerX = boxLeftPx / 8;
    
    headerX = max(headerX, minTile);
    if (headerX + (s32)boxWidth - 1 > maxTile)
        headerX = maxTile - boxWidth + 1;
    
    headerX = max(headerX, minTile);

    *outHeaderX = headerX;
    *outWidth = boxWidth;
}

static void Overview_DrawCards(void)
{
    u32 i;
    
    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        struct BattleInfoCard *card = &sBattleInfoData->overviewPage.cards[i];
        
        if (card->isActive)
            Overview_DrawCard(card);
    }
}

static void Overview_DrawCard(struct BattleInfoCard *card)
{
    struct Pokemon *mon = BattleInfoGetBattlerPartyMon(card->battler);
    
    Overview_PrintMonAndGender(card, mon);
    Overview_CreateMonAndStatusIcon(card, mon);
    Overview_CreateGimmickIndicator(card);
    Overview_CreateHpBar(card);
}

static u32 Overview_CreateCardMonNameWindow(struct BattleInfoCard *card)
{
    u32 windowX = card->x / 8;
    u32 windowY = card->y / 8;
    u32 baseTile = 1 + (B_INFO_LABEL_SIZE * B_INFO_OVERVIEW_WIN_COUNT * (card->battler + 1));
    struct WindowTemplate template = SetWindowTemplateFields(B_INFO_TEXT_BG, windowX, windowY, B_INFO_CARD_WIDTH, B_INFO_LABEL_HEIGHT, 15, baseTile);
    u32 windowId = AddWindow(&template);
    
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    
    return windowId;
}

static void Overview_PrintMonAndGender(struct BattleInfoCard *card, struct Pokemon *mon)
{
    u8 name[POKEMON_NAME_LENGTH + 1];
    u32 maxNameWidth;
    u32 gender = GetMonGender(mon);
    bool32 hasGender = (gender != MON_GENDERLESS);
    u32 nameWindowId = Overview_CreateCardMonNameWindow(card);
    
    // Print name
    GetMonData(mon, MON_DATA_NICKNAME, name);
    
    maxNameWidth = B_INFO_CARD_WIDTH_PIXELS;
    if (hasGender)
        maxNameWidth -= 16;

    PrintTextOnWindow(nameWindowId, GetFontIdToFit(name, FONT_NORMAL, 0, maxNameWidth), 5, 1, sTextColor_BattleInfo_Default, name);
    
    // Print gender
    if (hasGender)
    {
        u32 genderTextX = maxNameWidth + 5;
        
        if (gender == MON_MALE)
            PrintTextOnWindow(nameWindowId, FONT_NORMAL, genderTextX, 2, sTextColor_BattleInfo_Male, gText_MaleSymbol);
        else
            PrintTextOnWindow(nameWindowId, FONT_NORMAL, genderTextX, 2, sTextColor_BattleInfo_Female, gText_FemaleSymbol);
    }
    PutWindowTilemap(nameWindowId);
    CopyWindowToVram(nameWindowId, COPYWIN_BOTH);
}

static void Overview_CreateMonAndStatusIcon(struct BattleInfoCard *card, struct Pokemon *mon)
{
    u32 iconCenterX = card->x + (B_INFO_CARD_WIDTH_PIXELS / 2);
    u32 iconCenterY = card->y + 26;
    
    card->sprites.monIconSpriteId = BattleInfoCreateMonIcon(mon, iconCenterX, iconCenterY);
    card->sprites.statusSpriteId = BattleInfoCreateAilmentStatusIcon(card->battler, iconCenterX + 13, iconCenterY + 14);
}

static void Overview_CreateHpBar(struct BattleInfoCard *card)
{
    card->sprites.hpBarSpriteId = BattleInfoCreateHpBarSprite(B_INFO_HP_BAR_TILE_TAG_BASE + card->battler, card->x + 16, card->y + 44, 6);
    BattleInfoUpdateHpBarSprite(card->battler, card->sprites.hpBarSpriteId);
}

static void Overview_CreateGimmickIndicator(struct BattleInfoCard *card)
{
    card->sprites.gimmickSpriteId = BattleInfoCreateGimmickIndicator(card->battler, card->x + 9, card->y + 21);
    BattleInfoUpdateGimmickIndicator(card->battler, card->sprites.gimmickSpriteId);
}

static void Overview_DrawLabels(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_TRAINER)
        Overview_DrawTrainerLabels(B_SIDE_OPPONENT);

    if (IsPartnerMonFromSameTrainer(GetBattlerAtPosition(B_POSITION_PLAYER_LEFT)))
        Overview_DrawTrainerLabels(B_SIDE_PLAYER);
    else
        Overview_DrawMultiTrainerLabels(B_SIDE_PLAYER);
}

static u32 GetWindowForNameFromSide(u32 side)
{
    return (side == B_SIDE_PLAYER) ? B_INFO_OVERVIEW_WIN_LABEL_BOTTOM : B_INFO_OVERVIEW_WIN_LABEL_TOP;
}

static void Overview_DrawTrainerLabelText(u32 windowId, const u8 *label, s32 labelX)
{
    s32 labelY;
    u32 labelHeight = GetFontAttribute(FONT_SMALL, FONTATTR_MAX_LETTER_HEIGHT);
    
    if (labelHeight == 0 || labelHeight > B_INFO_LABEL_HEIGHT * 8)
        labelHeight = 8;

    labelY = ((B_INFO_LABEL_HEIGHT * 8) - labelHeight) / 2;
    labelY -= 1;
    labelY = max(labelY, 0);
    
    PrintTextOnWindow(windowId, FONT_SMALL, labelX, labelY, sTextColor_BattleInfo_Default, label);
}

static void Overview_DrawTrainerLabels(u32 side)
{
    u32 windowId = GetWindowForNameFromSide(side);
    const u8 *trainerName = GetSideTrainerName(side);
    u32 labelWidth = GetStringWidth(FONT_SMALL, trainerName, 0);
    s32 labelX;
    u32 headerX = 0;
    u32 headerWidth = 0;
    
    Overview_ComputeTrainerNameBoxLayout(labelWidth, Overview_GetSideCenterRow(side), NULL, &headerX, &headerWidth);

    labelX = headerX * 8 + ((headerWidth * 8) - labelWidth) / 2;

    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    
    Overview_DrawTrainerLabelText(windowId, trainerName, labelX);
    
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_BOTH);
}

static void Overview_DrawMultiTrainerLabels(u32 side)
{
    u32 i, windowId = GetWindowForNameFromSide(side);

    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        struct BattleInfoCard *card = &sBattleInfoData->overviewPage.cards[i];
        
        if (card->isActive && GetBattlerSide(card->battler) == side)
        {
            const u8 *label = GetTrainerNameForBattler(card->battler);
            u32 labelWidth = GetStringWidth(FONT_SMALL, label, 0);
            s32 labelX;
            u32 headerX = 0;
            u32 boxWidth = 0;
            
            Overview_ComputeHeaderBoxAtCard(card, label, &headerX, &boxWidth);
            
            labelX = headerX * 8 + ((boxWidth * 8) - labelWidth) / 2;
            Overview_DrawTrainerLabelText(windowId, label, labelX);
        }
    }
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_BOTH);
}

static void Overview_HandleInput(u32 taskId)
{
    if (JOY_NEW(DPAD_LEFT))
        Overview_MoveCursor(B_INFO_CURSOR_LEFT);
    else if (JOY_NEW(DPAD_RIGHT))
        Overview_MoveCursor(B_INFO_CURSOR_RIGHT);
    else if (JOY_NEW(DPAD_UP))
        Overview_MoveCursor(B_INFO_CURSOR_UP);
    else if (JOY_NEW(DPAD_DOWN))
        Overview_MoveCursor(B_INFO_CURSOR_DOWN);
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        sBattleInfoData->menuState = B_INFO_STATE_CLEAR_PAGE;
        sBattleInfoData->page = B_INFO_PAGE_DETAIL;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        sBattleInfoData->menuState = B_INFO_STATE_EXIT;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
}

static void Overview_MoveCursor(u32 direction)
{
    u32 currSelectedCard = sBattleInfoData->overviewPage.selectedCard;

    switch (direction)
    {
        case B_INFO_CURSOR_LEFT:
            if ((currSelectedCard % NUM_BATTLERS_PER_SIDE) == 0 || !sBattleInfoData->overviewPage.cards[currSelectedCard - 1].isActive)
                return;
            
            CycleToPreviousBattler();
            break;
        case B_INFO_CURSOR_RIGHT:
            if ((currSelectedCard % NUM_BATTLERS_PER_SIDE) == NUM_BATTLERS_PER_SIDE - 1 || !sBattleInfoData->overviewPage.cards[currSelectedCard + 1].isActive)
                return;
            
            CycleToNextBattler();
            break;
        case B_INFO_CURSOR_UP:
            CycleToBattlerAtTop();
            break;
        case B_INFO_CURSOR_DOWN:
            CycleToBattlerAtBottom();
            break;
    }
    PlaySE(SE_SELECT);
    
    Overview_UpdateCardSelectionHighlight(currSelectedCard);
}

static void Overview_UpdateCardSelectionHighlight(u32 oldSelectedIndex)
{
    Overview_UpdateOldSelectedCard(oldSelectedIndex);
    Overview_UpdateNewSelectedCard();
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
}

static void Overview_UpdateOldSelectedCard(u32 oldSelectedIndex)
{
    Overview_DrawCardBackground(&sBattleInfoData->overviewPage.cards[oldSelectedIndex], FALSE);
}

static void Overview_UpdateNewSelectedCard(void)
{
    Overview_DrawCardBackground(&sBattleInfoData->overviewPage.cards[sBattleInfoData->overviewPage.selectedCard], TRUE);
}

static void Overview_Exit(void)
{
    u32 i;

    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        struct BattleInfoCard *card = &sBattleInfoData->overviewPage.cards[i];
        
        if (card->isActive)
            DestroyAllBattleInfoSprites(&card->sprites);
    }
}

/////////////////
// DETAIL MENU //
/////////////////

static void Detail_Enter(void)
{
    u32 battler = GetSelectedBattler();
    
    CpuCopy16(sBattleInfoMenuDetailsBaseTilemap, sBattleInfoData->bg1Tilemap, B_INFO_TILEMAP_WIDTH * B_INFO_TILEMAP_HEIGHT * sizeof(u16));
    FillBgTilemapBufferRect(B_INFO_TEXT_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    
    Detail_DrawBoxRow(battler);
    
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);

    Detail_CreateWindows();
    Detail_DrawLRButtonWindows();
    Detail_DrawStatLabels();
    Detail_CreateHpBar(battler);
    Detail_CreateGimmickIndicator(battler);
    Detail_RefreshSelectedBattler(battler);
}

static void Detail_RefreshSelectedBattler(u32 battler)
{
    // Text
    Detail_RefreshHeader(battler);
    Detail_RefreshMonTypes(battler);
    Detail_RefreshItemAbilityWindow(battler);
    Detail_RefreshStatPips(battler);
    Detail_InitEffectsList(battler);
    
    // Sprites
    Detail_RefreshIcon(battler);
    Detail_RefreshHpBar(battler);
    Detail_RefreshStatusIcon(battler);
    Detail_RefreshGimmickIndicator(battler);
}

static void Detail_CreateWindows(void)
{
    u32 i;
    
    InitWindows(sBattleInfoDetailWindowTemplates);
    
    for (i = 0; i < WIN_DETAIL_COUNT; i++)
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
}

static void Detail_DrawBoxRow(u32 battler)
{
    u32 i, width = 15;

    if (GetBattlerSide(battler) == B_SIDE_OPPONENT)
    {
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_TOP_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_TOP_EDGE, B_INFO_BG_TILE_DETAIL_OPPONENT_TOP_RIGHT, 1, 0, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_FILL, B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_RIGHT, 1, 1, width);
        
        for (i = 10; i < 19; i++)
            DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_FILL, B_INFO_BG_TILE_DETAIL_OPPONENT_SIDE_RIGHT, 1, i, width);
        
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_OPPONENT_BOTTOM_LEFT, B_INFO_BG_TILE_DETAIL_OPPONENT_BOTTOM_EDGE, B_INFO_BG_TILE_DETAIL_OPPONENT_BOTTOM_RIGHT, 1, 19, width);
    }
    else
    {
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_TOP_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_TOP_EDGE, B_INFO_BG_TILE_DETAIL_PLAYER_TOP_RIGHT, 1, 0, width);
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_FILL, B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_RIGHT, 1, 1, width);
        
        for (i = 10; i < 19; i++)
            DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_FILL, B_INFO_BG_TILE_DETAIL_PLAYER_SIDE_RIGHT, 1, i, width);
        
        DrawHeaderBoxRow(B_INFO_BG_TILE_DETAIL_PLAYER_BOTTOM_LEFT, B_INFO_BG_TILE_DETAIL_PLAYER_BOTTOM_EDGE, B_INFO_BG_TILE_DETAIL_PLAYER_BOTTOM_RIGHT, 1, 19, width);
    }
}

static void Detail_RefreshHeader(u32 battler)
{
    struct Pokemon *mon = BattleInfoGetBattlerPartyMon(battler);
    u32 levelX, genderX;

    FillWindowPixelBuffer(WIN_DETAIL_HEADER, PIXEL_FILL(0));
    
    genderX = Detail_DisplayMonGender(WIN_DETAIL_HEADER, mon);
    levelX = Detail_DisplayMonLevel(WIN_DETAIL_HEADER, GetBattlerPartyIndexPtr(battler), genderX); // Illusion doesn't copy level
    Detail_PrintMonName(WIN_DETAIL_HEADER, mon, levelX);

    PutWindowTilemap(WIN_DETAIL_HEADER);
    CopyWindowToVram(WIN_DETAIL_HEADER, COPYWIN_BOTH);
}

static u32 Detail_DisplayMonGender(u32 windowId, struct Pokemon *mon)
{
    const u8 *colors, *text;
    u32 genderX = WindowWidthPx(windowId) - 10;
    u32 gender = GetMonGender(mon);
    
    if (gender != MON_GENDERLESS)
    {
        switch (gender)
        {
            case MON_MALE:
                colors = sTextColor_BattleInfo_Male;
                text = gText_MaleSymbol;
                break;
            case MON_FEMALE:
                colors = sTextColor_BattleInfo_Female;
                text = gText_FemaleSymbol;
                break;
        }
        PrintTextOnWindow(windowId, FONT_SMALL, genderX, 2, colors, text);
    }
    return genderX;
}

static u32 Detail_DisplayMonLevel(u32 windowId, struct Pokemon *mon, u32 genderX)
{
    u32 levelMaxWidth;
    s32 levelX;
    u8 levelText[10];
    
    levelText[0] = CHAR_EXTRA_EMOJI;
    levelText[1] = CHAR_LV_2;
    
    ConvertIntToDecimalStringN(levelText + 2, MAX_LEVEL, STR_CONV_MODE_LEFT_ALIGN, 3);
    
    levelMaxWidth = GetStringWidth(FONT_SMALL, levelText, 0);
    levelX = genderX - 2 - levelMaxWidth;
    levelX = max(levelX, 2);
    
    ConvertIntToDecimalStringN(levelText + 2, GetMonData(mon, MON_DATA_LEVEL), STR_CONV_MODE_LEFT_ALIGN, 3);
    
    PrintTextOnWindow(windowId, FONT_SMALL, levelX, 2, sTextColor_BattleInfo_Default, levelText);
    
    return levelX;
}

static void Detail_PrintMonName(u32 windowId, struct Pokemon *mon, u32 levelX)
{
    u8 monName[POKEMON_NAME_LENGTH + 1];
    u32 maxNameWidth = max(levelX - 4, 16);
    
    GetMonData(mon, MON_DATA_NICKNAME, monName);
    
    PrintTextOnWindow(windowId, GetFontIdToFit(monName, FONT_NORMAL, 0, maxNameWidth), 4, 2, sTextColor_BattleInfo_Default, monName);
}

static void Detail_RefreshMonTypes(u32 battler)
{
    u32 types[2];
    
    FillWindowPixelBuffer(WIN_DETAIL_TYPES, PIXEL_FILL(0));
    
    if (GetBattlerSide(battler) == B_SIDE_OPPONENT)
        GetBattlerVisualTypes(battler, types);
    else
    {
        types[0] = gBattleMons[battler].type1;
        types[1] = gBattleMons[battler].type2;
        
        BlitTeraTypeIconToWindow(WIN_DETAIL_TYPES, MOVE_INFO_MOVE_TYPE_ICON + GetBattlerTeraType(battler), 2, 2);
    }
    BlitMoveInfoIcon(WIN_DETAIL_TYPES, MOVE_INFO_MOVE_TYPE_ICON + types[0], 54, 2);
    
    if (types[0] != types[1])
        BlitMoveInfoIcon(WIN_DETAIL_TYPES, MOVE_INFO_MOVE_TYPE_ICON + types[1], 86, 2);

    PutWindowTilemap(WIN_DETAIL_TYPES);
    CopyWindowToVram(WIN_DETAIL_TYPES, COPYWIN_BOTH);
}

static void Detail_RefreshItemAbilityWindow(u32 battler)
{
    FillWindowPixelBuffer(WIN_DETAIL_ITEM_ABILITY, PIXEL_FILL(0));

    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
    {
        Detail_PrintHeldItemText(WIN_DETAIL_ITEM_ABILITY, battler);
        Detail_PrintAbilityText(WIN_DETAIL_ITEM_ABILITY, battler);
    }
    PutWindowTilemap(WIN_DETAIL_ITEM_ABILITY);
    CopyWindowToVram(WIN_DETAIL_ITEM_ABILITY, COPYWIN_BOTH);
}

static void Detail_PrintHeldItemText(u32 windowId, u32 battlerId)
{
    const u8 *string;

    PrintTextOnWindow(windowId, FONT_SMALL, 3, 1, sTextColor_BattleInfo_Default, COMPOUND_STRING("Held Item"));
    
    if (gBattleMons[battlerId].item)
        string = ItemId_GetName(gBattleMons[battlerId].item);
    else
        string = COMPOUND_STRING("None");
    
    PrintTextOnWindow(windowId, GetFontIdToFit(string, FONT_SMALL, 0, 66), 3, 11, sTextColor_BattleInfo_Default, string);
}

static void Detail_PrintAbilityText(u32 windowId, u32 battlerId)
{
    const u8 *string;
    
    PrintTextOnWindow(windowId, FONT_SMALL, 3, 23, sTextColor_BattleInfo_Default, COMPOUND_STRING("Ability"));
    
    if (gBattleMons[battlerId].ability)
        string = gAbilities[gBattleMons[battlerId].ability].name;
    else
        string = COMPOUND_STRING("None");
    
    PrintTextOnWindow(windowId, GetFontIdToFit(string, FONT_SMALL, 0, 66), 3, 33, sTextColor_BattleInfo_Default, string);
}

static void Detail_CreateLRWindow(u32 windowX, u32 baseTile, const u8 *text, u32 textX)
{
    struct WindowTemplate template = SetWindowTemplateFields(B_INFO_TEXT_BG, windowX, 9, 3, 2, 15, baseTile);
    u32 windowId = AddWindow(&template);
    
    FillWindowPixelBuffer(windowId, PIXEL_FILL(0));
    
    PrintTextOnWindow(windowId, FONT_NARROWER, textX, 4, sTextColor_BattleInfo_Default, text);
    
    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_BOTH);
}

static void Detail_DrawLRButtonWindows(void)
{
    Detail_CreateLRWindow(1, 483, COMPOUND_STRING("{L_BUTTON}"), 1);
    Detail_CreateLRWindow(13, 489, COMPOUND_STRING("{R_BUTTON}"), 6);
}

static u32 Detail_GetStatRowTextY(u32 statId)
{
    u32 y = statId * 9;

    if (statId >= NUM_STATS - 1)
        y += 3;

    return y;
}

static void Detail_DrawStatLabels(void)
{
    u32 i;
    
    FillWindowPixelBuffer(WIN_DETAIL_STAT_LABELS, PIXEL_FILL(0));

    for (i = 0; i < NUM_BATTLE_STATS - 1; i++)
        PrintTextOnWindow(WIN_DETAIL_STAT_LABELS, FONT_SMALL, 4, Detail_GetStatRowTextY(i), sTextColor_BattleInfo_Default, sBattleInfoDetailStatLabels[i]);

    PutWindowTilemap(WIN_DETAIL_STAT_LABELS);
    CopyWindowToVram(WIN_DETAIL_STAT_LABELS, COPYWIN_BOTH);
}

static void Detail_BlitStatPipToWindow(u32 windowId, u32 x, u32 y, u32 frameIndex)
{
    BlitBitmapRectToWindow(windowId, &sBattleInfoDetailStatPipGfx[0x20 * frameIndex], 0, 0, 8, 8, x, y, 8, 8);
}

static void Detail_RefreshStatPips(u32 battler)
{
    u32 row, col;
    
    FillWindowPixelBuffer(WIN_DETAIL_STATS, PIXEL_FILL(0));

    for (row = 0; row < NUM_BATTLE_STATS - 1; row++)
    {
        s32 delta = gBattleMons[battler].statStages[sBattleInfoDetailStatIds[row]] - DEFAULT_STAT_STAGES;
        u32 y = Detail_GetStatRowTextY(row) + 4;
        u32 index, absDelta = (delta >= 0) ? delta : -delta;
        
        if (absDelta > NUM_STAT_PIPS)
            absDelta = NUM_STAT_PIPS;
        
        if (delta > 0)
            index = 1;
        else if (delta < 0)
            index = 2;
        else
            index = 0;
        
        for (col = 0; col < NUM_STAT_PIPS; col++)
            Detail_BlitStatPipToWindow(WIN_DETAIL_STATS, col * 8, y, (col < absDelta) ? index : 0);
    }
    PutWindowTilemap(WIN_DETAIL_STATS);
    CopyWindowToVram(WIN_DETAIL_STATS, COPYWIN_BOTH);
}

static void Detail_RefreshIcon(u32 battler)
{
    BattleInfoDestroyMonIcon(&sBattleInfoData->detailPage.sprites.monIconSpriteId);
    sBattleInfoData->detailPage.sprites.monIconSpriteId = BattleInfoCreateMonIcon(BattleInfoGetBattlerPartyMon(battler), 33, 52);
}

static void Detail_CreateHpBar(u32 battler)
{
    sBattleInfoData->detailPage.sprites.hpBarSpriteId = BattleInfoCreateHpBarSprite(B_INFO_HP_BAR_TILE_TAG_BASE, 21, 70, 5);
}

static void Detail_RefreshHpBar(u32 battler)
{
    BattleInfoUpdateHpBarSprite(battler, sBattleInfoData->detailPage.sprites.hpBarSpriteId);
}

static void Detail_CreateGimmickIndicator(u32 battler)
{
    sBattleInfoData->detailPage.sprites.gimmickSpriteId = BattleInfoCreateGimmickIndicator(battler, 14, 36);
}

static void Detail_RefreshGimmickIndicator(u32 battler)
{
    BattleInfoUpdateGimmickIndicator(battler, sBattleInfoData->detailPage.sprites.gimmickSpriteId);
}

static void Detail_RefreshStatusIcon(u32 battler)
{
    BattleInfoUpdateAilmentStatusIcon(battler, 46, 66, &sBattleInfoData->detailPage.sprites.statusSpriteId);
}

static void Detail_HandleInput(u32 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        sBattleInfoData->menuState = B_INFO_STATE_CLEAR_PAGE;
        sBattleInfoData->page = B_INFO_PAGE_OVERVIEW;
        gTasks[taskId].func = Task_BattleInfoLoadPage;
    }
    else if (JOY_NEW(L_BUTTON))
    {
        PlaySE(SE_SELECT);
        Detail_CycleBattler(-1);
    }
    else if (JOY_NEW(R_BUTTON))
    {
        PlaySE(SE_SELECT);
        Detail_CycleBattler(1);
    }
    else
    {
        s32 scrollDir = 0;
        
        if (JOY_REPT(DPAD_UP))
            scrollDir = -1;
        else if (JOY_REPT(DPAD_DOWN))
            scrollDir = 1;
    
        if (scrollDir != 0 && Detail_TryMoveEffectCursor(scrollDir))
        {
            PlaySE(SE_SELECT);
            Detail_RefreshEffectsSection();
        }
    }
}

static void Detail_CycleBattler(s32 direction)
{
    u32 battler;
    
    if (direction < 0)
        CycleToPreviousBattler();
    else
        CycleToNextBattler();
    
    battler = GetSelectedBattler();
    
    Detail_DrawBoxRow(battler);
    Detail_RefreshSelectedBattler(battler);
}

static bool32 Detail_TryMoveEffectCursor(s32 direction)
{
    if (sBattleInfoData->detailPage.activeEffectsCount == 0)
        return FALSE;

    if (direction < 0)
    {
        if (sBattleInfoData->detailPage.effectsCursor == 0)
            return FALSE;
        sBattleInfoData->detailPage.effectsCursor--;
    }
    else if (direction > 0)
    {
        if (sBattleInfoData->detailPage.effectsCursor + 1 >= sBattleInfoData->detailPage.activeEffectsCount)
            return FALSE;
        sBattleInfoData->detailPage.effectsCursor++;
    }
    else
        return FALSE;

    if (sBattleInfoData->detailPage.effectsCursor < sBattleInfoData->detailPage.effectsScroll)
        sBattleInfoData->detailPage.effectsScroll = sBattleInfoData->detailPage.effectsCursor;
    else if (sBattleInfoData->detailPage.effectsCursor >= sBattleInfoData->detailPage.effectsScroll + B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS)
        sBattleInfoData->detailPage.effectsScroll = sBattleInfoData->detailPage.effectsCursor - B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS + 1;

    return TRUE;
}

static void Detail_InitEffectsList(u32 battler)
{
    sBattleInfoData->detailPage.activeEffectsCount = 0;
    sBattleInfoData->detailPage.effectsCursor = 0;
    sBattleInfoData->detailPage.effectsScroll = 0;
    
    Detail_BuildActiveEffectsForBattler(battler);
    Detail_RefreshEffectsSection();
}

static void Detail_RefreshEffectsSection(void)
{
    Detail_RefreshEffectsWindow();
    Detail_RefreshDescriptionWindow();
}

static bool32 Detail_SetDisplayedDuration(const struct BattleInfo *entry, struct Durations *duration)
{
    u32 actualTotal;
    
    if (!entry->durationKnown)
        return FALSE;

    actualTotal = entry->baseTotalDuration;
    if (actualTotal == 0)
        return FALSE;

    duration->remaining = entry->durationRemaining;
    duration->total = actualTotal;
    
    return TRUE;
}

static void Detail_BuildTurnFractionText(u8 *dst, u32 remaining, u32 total)
{
    u8 *str = dst;

    str = ConvertIntToDecimalStringN(str, remaining, STR_CONV_MODE_LEFT_ALIGN, 2);
    *(str++) = CHAR_SLASH;
    str = ConvertIntToDecimalStringN(str, total, STR_CONV_MODE_LEFT_ALIGN, 2);
    *str = EOS;
}

static void Detail_CopyTextToFit(u8 *dst, const u8 *src, u32 fontId, u32 maxWidth)
{
    const u8 *in = src;
    u8 *out = dst;

    if (maxWidth == 0)
    {
        dst[0] = EOS;
        return;
    }

    while (*in != EOS)
    {
        *out = *in;
        out[1] = EOS;
        
        if (GetStringWidth(fontId, dst, 0) > maxWidth)
        {
            *out = EOS;
            break;
        }
        out++;
        in++;
    }
    *out = EOS;
}

static void Detail_DisplayRow(u32 windowId, u32 row, u32 index, u32 fractionYOffset)
{
    u32 top = 16 + row * 12;
    struct Durations duration = {0};
    bool32 isDuration;
    const struct BattleInfo *entry = &sBattleInfoData->detailPage.activeEffects[index];
    const u8 *effectName = sBattleInfoEffects[entry->label].name;
    
    if (index == sBattleInfoData->detailPage.effectsCursor)
        PrintTextOnWindow(windowId, FONT_NARROWER, 2, top, sTextColor_BattleInfo_Default, gText_SelectorArrow2);

    isDuration = Detail_SetDisplayedDuration(entry, &duration);

    if (isDuration || entry->stackCount > 0)
    {
        u8 durationString[24];
        u8 nameBuffer[64];
        s32 windowWidth, durationWidth, durationX, maxNameWidth;
        u8 *str = durationString;

        switch (entry->label)
        {
            case INFO_PERISHING:
                str = ConvertIntToDecimalStringN(str, duration.remaining, STR_CONV_MODE_LEFT_ALIGN, 1);
                StringCopy(str, COMPOUND_STRING(" turns"));
                break;
            case INFO_STOCKPILING:
            case INFO_TOXIC_SPIKES:
            case INFO_SPIKES:
                *(str++) = CHAR_PLUS;
                str = ConvertIntToDecimalStringN(str, duration.remaining, STR_CONV_MODE_LEFT_ALIGN, 1);
                *str = EOS;
                break;
            default:
                if (isDuration)
                    Detail_BuildTurnFractionText(durationString, duration.remaining, duration.total);
                else if (entry->stackCount > 0)
                {
                    *(str++) = CHAR_PLUS;
                    str = ConvertIntToDecimalStringN(str, entry->stackCount, STR_CONV_MODE_LEFT_ALIGN, 1);
                    *str = EOS;
                }
                break;
        }
        windowWidth = WindowWidthPx(windowId);
        durationWidth = GetStringWidth(FONT_NARROWER, durationString, 0);

        durationX = windowWidth - 6 - 2 - durationWidth;
        durationX = max(durationX, 10);

        maxNameWidth = durationX - 10 - 2;
        maxNameWidth = max(maxNameWidth, 0);

        Detail_CopyTextToFit(nameBuffer, effectName, FONT_SMALL_NARROWER, maxNameWidth);
        
        PrintTextOnWindow(windowId, FONT_SMALL_NARROWER, 10, top, sTextColor_BattleInfo_Default, nameBuffer);
        PrintTextOnWindow(windowId, FONT_NARROWER, durationX, top + fractionYOffset, sTextColor_BattleInfo_Default, durationString);
    }
    else
        PrintTextOnWindow(windowId, FONT_SMALL_NARROWER, 10, top, sTextColor_BattleInfo_Default, effectName);
}

static void Detail_RefreshEffectsWindow(void)
{
    u32 fractionYOffset;
    u32 maxLetterHeight = GetFontAttribute(FONT_NARROWER, FONTATTR_MAX_LETTER_HEIGHT);

    if (maxLetterHeight < 12)
        fractionYOffset = (12 - maxLetterHeight) / 2;
    else
        fractionYOffset = 0;
    
    FillWindowPixelBuffer(WIN_DETAIL_EFFECTS, PIXEL_FILL(0));
    
    PrintTextOnWindow(WIN_DETAIL_EFFECTS, FONT_NARROWER, 6, 2, sTextColor_BattleInfo_Default, COMPOUND_STRING("Active States and Effects"));

    if (sBattleInfoData->detailPage.activeEffectsCount != 0)
    {
        u32 row;
        
        for (row = 0; row < B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS; row++)
        {
            u32 rowIndex = sBattleInfoData->detailPage.effectsScroll + row;

            if (rowIndex >= sBattleInfoData->detailPage.activeEffectsCount)
                break;

            Detail_DisplayRow(WIN_DETAIL_EFFECTS, row, rowIndex, fractionYOffset);
        }
    }
    PutWindowTilemap(WIN_DETAIL_EFFECTS);
    CopyWindowToVram(WIN_DETAIL_EFFECTS, COPYWIN_BOTH);
    
    Detail_RefreshEffectsScrollbar();
}

static void Detail_RefreshEffectsScrollbar(void)
{
    u32 windowLeftPx, windowTopPx;
    u32 scrollbarX, scrollbarMinY, scrollbarMaxY, maxScroll;
    
    if (sBattleInfoData->detailPage.activeEffectsCount <= B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS)
    {
        Detail_UpdateScrollbarLane(FALSE);
        BattleInfoDestroySprite(&sBattleInfoData->detailPage.effectsScrollbarSpriteId);
        return;
    }
    Detail_UpdateScrollbarLane(TRUE);

    windowLeftPx = GetWindowAttribute(WIN_DETAIL_EFFECTS, WINDOW_TILEMAP_LEFT) * 8;
    windowTopPx = GetWindowAttribute(WIN_DETAIL_EFFECTS, WINDOW_TILEMAP_TOP) * 8;
    
    scrollbarX = windowLeftPx + WindowWidthPx(WIN_DETAIL_EFFECTS) - 5;
    scrollbarMinY = windowTopPx + 16 + 7;
    scrollbarMaxY = scrollbarMinY + 3 + (B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS - 1) * 12;
    maxScroll = sBattleInfoData->detailPage.activeEffectsCount - B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS;

    if (sBattleInfoData->detailPage.effectsScroll > maxScroll)
        sBattleInfoData->detailPage.effectsScroll = maxScroll;

    if (sBattleInfoData->detailPage.effectsScrollbarSpriteId == MAX_SPRITES)
    {
        u32 spriteId = CreateSprite(&sSpriteTemplate_BattleInfoDetailEffectsScrollbar, scrollbarX, scrollbarMinY, 0);
        if (spriteId == MAX_SPRITES)
            return;
        
        sBattleInfoData->detailPage.effectsScrollbarSpriteId = spriteId;
    }
    gSprites[sBattleInfoData->detailPage.effectsScrollbarSpriteId].x = scrollbarX;
    gSprites[sBattleInfoData->detailPage.effectsScrollbarSpriteId].y = scrollbarMinY + (sBattleInfoData->detailPage.effectsScroll * (scrollbarMaxY - scrollbarMinY) + (maxScroll / 2)) / maxScroll;
    gSprites[sBattleInfoData->detailPage.effectsScrollbarSpriteId].invisible = FALSE;
}

static void Detail_SetBg1Tilemap(u32 bottomTileY, u32 laneX, u32 scrollbarTile, bool32 hasScrollbar)
{
    u32 index = bottomTileY * B_INFO_TILEMAP_WIDTH + laneX;

    if (hasScrollbar)
        sBattleInfoData->bg1Tilemap[index] = (sBattleInfoData->bg1Tilemap[index] & 0xFC00) | scrollbarTile;
    else
        sBattleInfoData->bg1Tilemap[index] = sBattleInfoMenuDetailsBaseTilemap[index];
}

static void Detail_UpdateScrollbarLane(bool32 hasScrollbar)
{
    u32 i;
    s32 laneX = GetWindowAttribute(WIN_DETAIL_EFFECTS, WINDOW_TILEMAP_LEFT) + (WindowWidthPx(WIN_DETAIL_EFFECTS) - 6) / 8;
    s32 laneYStart, laneTileCount;

    if (laneX < 0 || laneX >= B_INFO_TILEMAP_WIDTH)
        return;

    laneYStart = (GetWindowAttribute(WIN_DETAIL_EFFECTS, WINDOW_TILEMAP_TOP) + (16 / 8)) + 1;
    laneTileCount = ((B_INFO_DETAIL_EFFECTS_VISIBLE_ROWS * 12) / 8) - 1;

    if (laneTileCount <= 0)
        return;

    for (i = 0; i < laneTileCount; i++)
    {
        s32 tileY = laneYStart + i;

        if (tileY < 0 || tileY >= B_INFO_TILEMAP_HEIGHT)
            continue;

        Detail_SetBg1Tilemap(tileY, laneX, B_INFO_BG_TILE_SCROLLBAR_LANE, hasScrollbar);
    }

    if (laneTileCount > 0)
    {
        s32 topTileY = laneYStart - 1;

        if (topTileY >= 0 && topTileY < B_INFO_TILEMAP_HEIGHT)
            Detail_SetBg1Tilemap(topTileY, laneX, B_INFO_BG_TILE_SCROLLBAR_TOP, hasScrollbar);
    }
    CopyBgTilemapBufferToVram(B_INFO_BACKDROP_BG);
}

static void Detail_RefreshDescriptionWindow(void)
{
    const u8 *desc = sBattleInfoEffects[sBattleInfoData->detailPage.activeEffects[sBattleInfoData->detailPage.effectsCursor].label].description;

    FillWindowPixelBuffer(WIN_DETAIL_DESCRIPTION, PIXEL_FILL(0));

    if (sBattleInfoData->detailPage.activeEffectsCount != 0 && desc != NULL)
    {
        BreakStringAutomatically(desc, FONT_SMALL_NARROWER, WindowWidthPx(WIN_DETAIL_DESCRIPTION) - 6, FALSE);
        PrintTextOnWindow(WIN_DETAIL_DESCRIPTION, FONT_SMALL_NARROWER, 4, 2, sTextColor_BattleInfo_Default, gStringVar4);
    }
    PutWindowTilemap(WIN_DETAIL_DESCRIPTION);
    CopyWindowToVram(WIN_DETAIL_DESCRIPTION, COPYWIN_BOTH);
}

static void Detail_Exit(void)
{
    sBattleInfoData->detailPage.activeEffectsCount = 0;
    sBattleInfoData->detailPage.effectsCursor = 0;
    sBattleInfoData->detailPage.effectsScroll = 0;
    
    DestroySprite(&gSprites[sBattleInfoData->detailPage.effectsScrollbarSpriteId]);
    DestroyAllBattleInfoSprites(&sBattleInfoData->detailPage.sprites);

    FillBgTilemapBufferRect(B_INFO_TEXT_BG, 0, 0, 0, B_INFO_TILEMAP_WIDTH, B_INFO_TILEMAP_HEIGHT, 0);
    CopyBgTilemapBufferToVram(B_INFO_TEXT_BG);
}

//////////////////
// EFFECTS LIST //
//////////////////

#define STATUS_CHECK(c, s) (c & (s)) != 0

#define BATTLER_STATUS2(s) STATUS_CHECK(gBattleMons[battler].status2, s)
#define BATTLER_STATUS3(s) STATUS_CHECK(gStatuses3[battler], s)

static void Detail_BuildActiveEffectsForBattler(u32 battler)
{
    u32 side = GetBattlerSide(battler);
    struct FieldTimer *fieldTimers = &gFieldTimers;
    struct SideTimer *sideTimers = &gSideTimers[side];
    struct DisableStruct *disableTimers = &gDisableStructs[battler];
    
    TryAddActiveWeather(GetStatusEffectFromWeather(), side);
    TryAddActiveTerrain(GetStatusEffectFromTerrain(), side);
    
    TryAddActiveFieldStatus(INFO_TRICK_ROOM, STATUS_FIELD_TRICK_ROOM, fieldTimers->trickRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_MAGIC_ROOM, STATUS_FIELD_MAGIC_ROOM, fieldTimers->magicRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_WONDER_ROOM, STATUS_FIELD_WONDER_ROOM, fieldTimers->wonderRoomTimer, 5, side);
    TryAddActiveFieldStatus(INFO_GRAVITY, STATUS_FIELD_GRAVITY, fieldTimers->gravityTimer, 5, side);
    TryAddActiveFieldStatus(INFO_MUD_SPORT, STATUS_FIELD_MUDSPORT, fieldTimers->mudSportTimer, 5, side);
    TryAddActiveFieldStatus(INFO_WATER_SPORT, STATUS_FIELD_WATERSPORT, fieldTimers->waterSportTimer, 5, side);
    // TryAddActiveFieldStatus(INFO_FAIRY_LOCK, STATUS_FIELD_FAIRY_LOCK, fieldTimers->fairyLockTimer, 2, side);
    
    TryAddActiveScreen(INFO_LIGHT_SCREEN, SIDE_STATUS_LIGHTSCREEN, sideTimers->lightscreenTimer, sideTimers->lightscreenTimerTotal, side);
    TryAddActiveScreen(INFO_REFLECT, SIDE_STATUS_REFLECT, sideTimers->reflectTimer, sideTimers->reflectTimerTotal, side);
    TryAddActiveScreen(INFO_AURORA_VEIL, SIDE_STATUS_AURORA_VEIL, sideTimers->auroraVeilTimer, sideTimers->auroraVeilTimerTotal, side);
    
    TryAddActiveSideStatus(INFO_MIST, SIDE_STATUS_MIST, sideTimers->mistTimer, 5, side);
    TryAddActiveSideStatus(INFO_SAFEGUARD, SIDE_STATUS_SAFEGUARD, sideTimers->safeguardTimer, 5, side);
    TryAddActiveSideStatus(INFO_LUCKY_CHANT, SIDE_STATUS_LUCKY_CHANT, sideTimers->luckyChantTimer, 5, side);
    TryAddActiveSideStatus(INFO_TAILWIND, SIDE_STATUS_TAILWIND, sideTimers->tailwindTimer, 4, side);
    // TryAddActiveSideStatus(INFO_RAINBOW, SIDE_STATUS_RAINBOW, sideTimers->rainbowTimer, 4, side);
    // TryAddActiveSideStatus(INFO_SWAMP, SIDE_STATUS_SWAMP, sideTimers->swampTimer, 4, side);
    // TryAddActiveSideStatus(INFO_SEA_OF_FIRE, SIDE_STATUS_SEA_OF_FIRE, sideTimers->seaOfFireTimer, 4, side);
    
    TryAddActiveQueuedStatus(INFO_STEALTH_ROCK, B_SIDE_QUEUED_SPIKES, 0, 0, side);
    TryAddActiveQueuedStatus(INFO_SPIKES, B_SIDE_QUEUED_SPIKES, sideTimers->spikesAmount, 0, side);
    TryAddActiveQueuedStatus(INFO_TOXIC_SPIKES, B_SIDE_QUEUED_TOXIC_SPIKES, sideTimers->toxicSpikesAmount, 0, side);
    TryAddActiveQueuedStatus(INFO_STICKY_WEB, B_SIDE_QUEUED_STICKY_WEB, 0, 0, side);
    TryAddActiveQueuedStatus(INFO_G_MAX_STEELSURGE, B_SIDE_QUEUED_GMAX_STEELSURGE, 0, 0, side);
    
    TryAddActiveQueuedStatus(INFO_G_MAX_WILDFIRE, B_SIDE_QUEUED_GMAX_WILDFIRE, 0, 0, side);
    TryAddActiveQueuedStatus(INFO_G_MAX_VOLCALITH, B_SIDE_QUEUED_GMAX_VOLCALITH, 0, 0, side);
    TryAddActiveQueuedStatus(INFO_G_MAX_VINE_LASH, B_SIDE_QUEUED_GMAX_VINE_LASH, 0, 0, side);
    TryAddActiveQueuedStatus(INFO_G_MAX_CANNONADE, B_SIDE_QUEUED_GMAX_CANNONADE, 0, 0, side);
    
    TryAddActiveThirdType(battler, side);
    
    TryAddActiveStatus(INFO_CHARGING, gProtectStructs[battler].chargingTurn, side);
    TryAddActiveStatus(INFO_INFATUATION, BATTLER_STATUS2(STATUS2_INFATUATION), side);
    TryAddActiveStatus(INFO_CONFUSION, BATTLER_STATUS2(STATUS2_CONFUSION), side);
    TryAddActiveStatus(INFO_NIGHTMARE, BATTLER_STATUS2(STATUS2_NIGHTMARE), side);
    TryAddActiveStatus(INFO_TORMENT, BATTLER_STATUS2(STATUS2_TORMENT), side);
    TryAddActiveStatus(INFO_AQUA_RING, BATTLER_STATUS2(STATUS2_AQUA_RING), side);
    TryAddActiveStatus(INFO_CURSE, BATTLER_STATUS2(STATUS2_CURSED), side);
    TryAddActiveStatus(INFO_RAMPAGING, BATTLER_STATUS2(STATUS2_LOCK_CONFUSE), side);
    TryAddActiveStatus(INFO_CANT_ESCAPE, BATTLER_STATUS2(STATUS2_ESCAPE_PREVENTION), side);
    TryAddActiveStatus(INFO_IDENTIFIED, BATTLER_STATUS2(STATUS2_FORESIGHT | STATUS2_MIRACLE_EYE), side);
    TryAddActiveStatus(INFO_CRITICAL_HIT_BOOST, BATTLER_STATUS2(STATUS2_FOCUS_ENERGY), side);
    
    TryAddActiveStatus(INFO_RECHARGING, disableTimers->rechargeTimer, side);
    TryAddActiveStatus(INFO_DESTINY_BOND, disableTimers->destinyBondCounter, side);
    TryAddActiveStatus(INFO_AUTOTOMIZE, disableTimers->autotomizeCount, side);
    TryAddActiveStatus(INFO_TAUNT, disableTimers->tauntTimer, side);
    TryAddActiveStatus(INFO_BOUND, disableTimers->wrapTurns, side);
    TryAddActiveStatus(INFO_FLASH_FIRE, disableTimers->flashFireBoost, side);
    TryAddActiveStatusTimer(INFO_HEALING_PREVENTED, disableTimers->healBlockTimer, 5, side);
    TryAddActiveStatusTimer(INFO_EMBARGO, disableTimers->embargoTimer, 5, side);
    TryAddActiveStatusTimer(INFO_TELEKINESIS, disableTimers->telekinesisTimer, 3, side);
    TryAddActiveStatusTimer(INFO_MAGNET_RISE, disableTimers->magnetRiseTimer, 5, side);
    TryAddActiveStatusTimer(INFO_SLOW_START, disableTimers->slowStartTimer, 5, side);
    TryAddActiveStatusTimer(INFO_PERISHING, disableTimers->perishSongTimer, 3, side);
    TryAddActiveStatusTimer(INFO_STOCKPILING, disableTimers->stockpileCounter, 3, side);
    TryAddActiveStatusTimer(INFO_MOVE_DISABLED, disableTimers->disableTimer, 4, side);
    TryAddActiveStatusTimer(INFO_ENCORE, disableTimers->encoreTimer, 3, side);
    TryAddActiveStatusTimer(INFO_BIDE, disableTimers->bideTimer, 2, side);
    TryAddActiveStatusTimer(INFO_UPROAR, disableTimers->uproarTurns, 3, side);
    TryAddActiveStatusTimer(INFO_DROWSY, disableTimers->yawnCounter, 2, side);

    TryAddActiveStatus(INFO_GRUDGE, BATTLER_STATUS3(STATUS3_GRUDGE), side);
    TryAddActiveStatus(INFO_LOCK_ON, BATTLER_STATUS3(STATUS3_ALWAYS_HITS), side);
    TryAddActiveStatus(INFO_INGRAIN, BATTLER_STATUS3(STATUS3_ROOTED), side);
    TryAddActiveStatus(INFO_ATK_DEF_SWAPPED, BATTLER_STATUS3(STATUS3_POWER_TRICK), side);
    TryAddActiveStatus(INFO_SMACK_DOWN, BATTLER_STATUS3(STATUS3_SMACKED_DOWN), side);
    TryAddActiveStatus(INFO_CHARGE, BATTLER_STATUS3(STATUS3_CHARGED_UP), side);
    TryAddActiveStatus(INFO_NO_ABILITY, BATTLER_STATUS3(STATUS3_GASTRO_ACID), side);
    TryAddActiveStatus(INFO_IMPRISON, BATTLER_STATUS3(STATUS3_IMPRISONED_OTHERS), side);
    TryAddActiveStatus(INFO_LEECH_SEED, BATTLER_STATUS3(STATUS3_LEECHSEED), side);
    TryAddActiveStatus(INFO_MINIMIZED, BATTLER_STATUS3(STATUS3_MINIMIZED), side);
    TryAddActiveStatus(INFO_UNDERGROUND, BATTLER_STATUS3(STATUS3_UNDERGROUND), side);
    TryAddActiveStatus(INFO_SUBMERGED, BATTLER_STATUS3(STATUS3_UNDERWATER), side);
    TryAddActiveStatus(INFO_SKY_HIGH, BATTLER_STATUS3(STATUS3_ON_AIR | STATUS3_SKY_DROPPED), side);
    TryAddActiveStatus(INFO_CONCEALED, BATTLER_STATUS3(STATUS3_VANISHED), side);
    
    TryAddActiveStatusTimer(INFO_FUTURE_ATTACK, gBattleStruct->battlers[battler].futureSightCounter, 3, side);
    TryAddActiveStatusTimer(INFO_WISH, gBattleStruct->battlers[battler].wishCounter, 2, side);
    
    
    // TryAddActiveStatus(INFO_TAR_SHOT, vol->tarShot, side);
    // TryAddActiveStatus(INFO_OCTOLOCK, vol->octolock, side);
    // TryAddActiveStatus(INFO_WIDE_OPEN, vol->glaiveRush, side);
    // TryAddActiveStatus(INFO_SALT_CURE, vol->saltCure, side);
    // TryAddActiveStatus(INFO_MICLE_BERRY, gBattleStruct->battlers[battler].usedMicleBerry, side);
    // TryAddActiveStatusTimer(INFO_THROAT_CHOP, vol->throatChopTimer, 2, side);
    // TryAddActiveStatusTimer(INFO_LASER_FOCUS, vol->laserFocusTimer, 2, side);
    // TryAddActiveStatusTimer(INFO_SYRUPY, vol->syrupBombTimer, 3, side);
}

static inline bool32 ShouldShowIncreasedDuration(u32 side)
{
    return (side == B_SIDE_PLAYER);
}

static u32 GetStatusEffectFromWeather(void)
{
    u32 weatherEnumId = GetCurrentWeatherEnumId(gBattleWeather);
    
    if (weatherEnumId != ENUM_WEATHER_COUNT)
        return gBattleWeatherInfo[weatherEnumId].battleInfoLabel;
    else
        return INFO_NONE;
}

static void TryAddActiveWeather(u32 label, u32 side)
{
    if (gBattleStruct->weatherDuration > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = gBattleStruct->weatherDurationTotal,
            .remaining = gBattleStruct->weatherDuration,
        };

        if (ShouldShowIncreasedDuration(gBattleStruct->weatherSide))
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveStatusTimer(label, timer.remaining, timer.baseTotal, side);
        }
    }
    else
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
}

static u32 GetStatusEffectFromTerrain(void)
{
    switch (gFieldStatus & STATUS_FIELD_TERRAINS_ANY)
    {
        case STATUS_FIELD_GRASSY_TERRAIN:
            return INFO_GRASSY_TERRAIN;
        case STATUS_FIELD_MISTY_TERRAIN:
            return INFO_MISTY_TERRAIN;
        case STATUS_FIELD_ELECTRIC_TERRAIN:
            return INFO_ELECTRIC_TERRAIN;
        case STATUS_FIELD_PSYCHIC_TERRAIN:
            return INFO_PSYCHIC_TERRAIN;
        default:
            return INFO_NONE;
    }
}

static void TryAddActiveTerrain(u32 label, u32 side)
{
    if (gFieldTimers.terrainTimer > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = gFieldTimers.terrainTimerTotal,
            .remaining = gFieldTimers.terrainTimer,
        };

        if (ShouldShowIncreasedDuration(gFieldTimers.terrainSide))
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveStatusTimer(label, timer.remaining, timer.baseTotal, side);
        }
    }
    else
        TryAddActiveStatus(label, PERMANENT_STATUS, side);
}

static void TryAddActiveFieldStatus(u32 label, u32 fieldStatus, u32 timer, u32 totalTimer, u32 side)
{
    if (gFieldStatus & fieldStatus)
    {
        if (timer > 0)
            TryAddActiveStatusTimer(label, timer, totalTimer, side);
        else
            TryAddActiveStatus(label, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveScreen(u32 label, u32 sideStatus, u32 remaining, u32 extendedTotal, u32 side)
{
    if (remaining > 0)
    {
        struct DisplayTimer timer = {
            .baseTotal = 5,
            .extendedTotal = extendedTotal,
            .remaining = remaining,
        };
    
        if (ShouldShowIncreasedDuration(side))
            TryAddActiveStatusTimer(label, timer.remaining, timer.extendedTotal, side);
        else
        {
            SetRemainingDuration(&timer);
            TryAddActiveSideStatus(label, sideStatus, timer.remaining, timer.baseTotal, side);
        }
    }
    else
        TryAddActiveSideStatus(label, sideStatus, PERMANENT_STATUS, 0, side);
}

static void TryAddActiveSideStatus(u32 label, u32 sideStatus, u32 timer, u32 totalTimer, u32 side)
{
    if (gSideStatuses[side] & sideStatus)
    {
        if (timer > 0)
            TryAddActiveStatusTimer(label, timer, totalTimer, side);
        else
            TryAddActiveStatus(label, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveQueuedStatus(u32 label, u32 id, u32 timer, u32 totalTimer, u32 side)
{
    const u8 list[2] = {id, B_SIDE_QUEUED_COUNT};
    
    if (FindQueuedEffectsInSideList(side, list) != B_SIDE_QUEUED_COUNT)
    {
        if (timer > 0)
            TryAddActiveStatusTimer(label, timer, totalTimer, side);
        else
            TryAddActiveStatus(label, PERMANENT_STATUS, side);
    }
}

static void TryAddActiveThirdType(u32 battler, u32 side)
{
    switch (gBattleMons[battler].type3)
    {
        case TYPE_GHOST:
            TryAddActiveStatus(INFO_TRICK_OR_TREAT, TRUE, side);
            break;
        case TYPE_GRASS:
            TryAddActiveStatus(INFO_FORESTS_CURSE, TRUE, side);
            break;
    }
}

static void TryAddActiveStatus(u32 label, u32 timerOrFlag, u32 side)
{
    TryAddActiveStatusInternal(label, timerOrFlag, 0, side, FALSE);
}

static void TryAddActiveStatusTimer(u32 label, u32 remaining, u32 baseTotal, u32 side)
{
    TryAddActiveStatusInternal(label, remaining, baseTotal, side, TRUE);
}

static void TryAddActiveStatusInternal(u32 label, u32 timerOrFlag, u32 baseTotal, u32 side, bool32 isTimer)
{
    if (label != INFO_NONE && timerOrFlag != 0)
    {
        struct BattleInfo entry = {0};
        
        if (baseTotal == 0)
            baseTotal = timerOrFlag;
        
        if (isTimer)
        {
            entry.durationRemaining = timerOrFlag;
            entry.baseTotalDuration = baseTotal;
            entry.durationKnown = TRUE;
        }
        entry.label = label;
        entry.setterSide = side;
        
        sBattleInfoData->detailPage.activeEffects[sBattleInfoData->detailPage.activeEffectsCount++] = entry;
    }
}

static void SetRemainingDuration(struct DisplayTimer *timer)
{
    if (timer->extendedTotal != timer->baseTotal)
    {
        s32 durationDifference = timer->extendedTotal - timer->baseTotal;
    
        if (timer->remaining == durationDifference)
            timer->baseTotal = timer->extendedTotal;
        else
            timer->remaining = timer->remaining - durationDifference;
    }
}

/////////////
// SPRITES //
/////////////

static void BattleInfoLoadSpritesGfx(void)
{
    LoadMonIconPalettes();
    LoadPartyMenuAilmentGfx();
    
    LoadSpriteSheet(&sSpriteSheet_BattleInfoHpBarEndcap);
    LoadSpriteSheet(&sSpriteSheet_BattleInfoDetailEffectsScrollbar);
    LoadSpritePalette(&sSpritePalette_BattleInfoHpBar);
    LoadSpritePalette(&sSpritePalette_BattleInfoDetailEffectsScrollbar);
    LoadSpritePalette(&gSpritePalette_GimmickIndicator);
}

static void BattleInfoDestroySprite(u8 *spriteId)
{
    if (*spriteId != MAX_SPRITES)
    {
        DestroySprite(&gSprites[*spriteId]);
        *spriteId = MAX_SPRITES;
    }
}

static u32 BattleInfoCreateGimmickIndicator(u32 battler, s16 x, s16 y)
{
    u32 spriteId = CreateGimmickIndicatorSprite(battler);
    
    gSprites[spriteId].x = x;
    gSprites[spriteId].y = y;
    gSprites[spriteId].oam.priority = 0;
    gSprites[spriteId].callback = SpriteCallbackDummy;
    
    return spriteId;
}

static void BattleInfoUpdateGimmickIndicator(u32 battler, u32 gimmickSpriteId)
{
    gSprites[gimmickSpriteId].invisible = (GetActiveGimmick(battler) == GIMMICK_NONE);
    UpdateGimmickIndicatorSprite(&gSprites[gimmickSpriteId], GetGimmickIndicatorId(battler));
}

static u32 GetAilmentFromBattler(u32 battler)
{
    if (!IsBattlerAlive(battler))
        return AILMENT_FNT;
    else
        return GetAilmentFromStatus(gBattleMons[battler].status1.id);
}

static u32 BattleInfoCreateAilmentStatusIcon(u32 battler, s16 x, s16 y)
{
    u32 spriteId = MAX_SPRITES, ailment = GetAilmentFromBattler(battler);
    
    if (ailment != AILMENT_NONE)
    {
        spriteId = CreateSprite(&gSpriteTemplate_StatusIcons, x, y, 0);
        StartSpriteAnim(&gSprites[spriteId], ailment - 1);
        gSprites[spriteId].oam.priority = 0;
    }
    return spriteId;
}

static void BattleInfoUpdateAilmentStatusIcon(u32 battler, s16 x, s16 y, u8 *dst)
{
    BattleInfoDestroySprite(dst);
    *dst = BattleInfoCreateAilmentStatusIcon(battler, x, y);
}

static u32 BattleInfoCreateMonIcon(struct Pokemon *mon, s16 x, s16 y)
{
    u32 spriteId = CreateMonIcon(GetMonData(mon, MON_DATA_SPECIES2), SpriteCB_MonIcon, x, y, GetMonData(mon, MON_DATA_PERSONALITY));
    gSprites[spriteId].oam.priority = 0;
    return spriteId;
}

static void BattleInfoDestroyMonIcon(u8 *iconSpriteId)
{
    if (*iconSpriteId != MAX_SPRITES)
    {
        DestroyMonIcon(&gSprites[*iconSpriteId]);
        *iconSpriteId = MAX_SPRITES;
    }
}

#define sLeftEndcapSpriteId  data[0]
#define sRightEndcapSpriteId data[1]
#define sNumSegments         data[2]

static u32 BattleInfoCreateHpBarSprite(u32 tileTag, s16 x, s16 y, u32 numSegments)
{
    u32 spriteId;
    struct SpriteTemplate template;
    u8 tiles[8 * TILE_SIZE_4BPP] = {0};
    struct SpriteSheet sheet = {
        tiles, sizeof(tiles), tileTag
    };
    LoadSpriteSheet(&sheet);
    
    template = sSpriteTemplate_BattleInfoHpBar;
    template.tileTag = tileTag;
    spriteId = CreateSprite(&template, x, y, 0);
    
    SetSubspriteTables(&gSprites[spriteId], sBattleInfoHpBarSubspriteTable);
    gSprites[spriteId].subspriteMode = SUBSPRITES_IGNORE_PRIORITY;
    gSprites[spriteId].sNumSegments = numSegments;
    
    CreateHpBarEndCapSprites(&gSprites[spriteId]);

    return spriteId;
}

static u32 CreateEndCapSprite(s16 x, s16 y, bool32 isRightEndcap)
{
    u32 spriteId = CreateSprite(&sSpriteTemplate_BattleInfoHpBarEndcap, x - 12, y + 4, 0);
    StartSpriteAnim(&gSprites[spriteId], isRightEndcap);
    return spriteId;
}

static void CreateHpBarEndCapSprites(struct Sprite *hpBarSprite)
{
    hpBarSprite->sLeftEndcapSpriteId = CreateEndCapSprite(hpBarSprite->x, hpBarSprite->y, FALSE);
    hpBarSprite->sRightEndcapSpriteId = CreateEndCapSprite(hpBarSprite->x + (hpBarSprite->sNumSegments * 8) + 8, hpBarSprite->y, TRUE);
}

static void BattleInfoDestroyHpBarSprite(u8 *hpBarSpriteId)
{
    if (*hpBarSpriteId != MAX_SPRITES)
    {
        DestroySprite(&gSprites[gSprites[*hpBarSpriteId].sLeftEndcapSpriteId]);
        DestroySprite(&gSprites[gSprites[*hpBarSpriteId].sRightEndcapSpriteId]);
        DestroySprite(&gSprites[*hpBarSpriteId]);
        *hpBarSpriteId = MAX_SPRITES;
    }
}

static u32 GetBarGfxId(u32 hp, u32 maxHp)
{
    switch (GetHPBarLevel(hp, maxHp))
    {
        case HP_BAR_GREEN:
        case HP_BAR_FULL:
            return HEALTHBOX_GFX_HP_BAR_GREEN;
        case HP_BAR_YELLOW:
            return HEALTHBOX_GFX_HP_BAR_YELLOW;
        default:
            return HEALTHBOX_GFX_HP_BAR_RED;
    }
    return HEALTHBOX_GFX_HP_BAR_RED;
}

static void BattleInfoUpdateHpBarSprite(u32 battler, u32 hpBarSpriteId)
{
    u32 i, barElementId;
    u32 hp = gBattleMons[battler].hp, maxHp = gBattleMons[battler].maxHP;
    u32 numSegments = gSprites[hpBarSpriteId].sNumSegments;
    u8 array[6] = {0};
    u32 filledPixels = GetScaledHPFraction(hp, maxHp, numSegments * 8);
    
    if (filledPixels == 0 && hp > 0)
        filledPixels = 1;

    for (i = 0; i < numSegments; i++)
    {
        if (filledPixels >= 8)
        {
            array[i] = 8;
            filledPixels -= 8;
        }
        else
        {
            array[i] = filledPixels;
            filledPixels = 0;
        }
    }
    barElementId = GetBarGfxId(hp, maxHp);
    
    for (i = 0; i < 6; i++)
    {
        void *dst = (void *)OBJ_VRAM0 + ((gSprites[hpBarSpriteId].oam.tileNum + 1 + i) * TILE_SIZE_4BPP);
        
        if (i >= numSegments)
        {
            CpuFill16(0, dst, TILE_SIZE_4BPP);
        }
        else
            CpuCopy32(&gHealthboxElementsGfxTable[barElementId][array[i] * TILE_SIZE_4BPP], dst, TILE_SIZE_4BPP);
    }
}

#undef sLeftEndcapSpriteId
#undef sRightEndcapSpriteId
#undef sNumSegments

static void ResetAllBattleInfoSpriteIds(struct BattleInfoSprites *sprites)
{
    sprites->hpBarSpriteId = MAX_SPRITES;
    sprites->statusSpriteId = MAX_SPRITES;
    sprites->gimmickSpriteId = MAX_SPRITES;
    sprites->monIconSpriteId = MAX_SPRITES;
}

static void BattleInfoResetSpriteIds(void)
{
    u32 i;
    
    sBattleInfoData->detailPage.effectsScrollbarSpriteId = MAX_SPRITES;
    
    ResetAllBattleInfoSpriteIds(&sBattleInfoData->detailPage.sprites);
    
    for (i = 0; i < MAX_BATTLERS_COUNT; i++)
        ResetAllBattleInfoSpriteIds(&sBattleInfoData->overviewPage.cards[i].sprites);
}

static void DestroyAllBattleInfoSprites(struct BattleInfoSprites *sprites)
{
    BattleInfoDestroyHpBarSprite(&sprites->hpBarSpriteId);
    BattleInfoDestroySprite(&sprites->statusSpriteId);
    BattleInfoDestroyMonIcon(&sprites->gimmickSpriteId);
    BattleInfoDestroyMonIcon(&sprites->monIconSpriteId);
}

/////////////
// GENERAL //
/////////////

static void CycleToPreviousBattler(void)
{
    do {
        
        if (sBattleInfoData->overviewPage.selectedCard == 0)
            sBattleInfoData->overviewPage.selectedCard = MAX_BATTLERS_COUNT - 1;
        else
            sBattleInfoData->overviewPage.selectedCard--;

    } while (!sBattleInfoData->overviewPage.cards[sBattleInfoData->overviewPage.selectedCard].isActive);
}

static void CycleToNextBattler(void)
{
    do {
        
        sBattleInfoData->overviewPage.selectedCard++;
        if (sBattleInfoData->overviewPage.selectedCard >= MAX_BATTLERS_COUNT)
            sBattleInfoData->overviewPage.selectedCard = 0;

    } while (!sBattleInfoData->overviewPage.cards[sBattleInfoData->overviewPage.selectedCard].isActive);
}

static void CycleToBattlerAtTop(void)
{
    if (sBattleInfoData->overviewPage.selectedCard < NUM_BATTLERS_PER_SIDE)
        sBattleInfoData->overviewPage.selectedCard += NUM_BATTLERS_PER_SIDE;
    else
        sBattleInfoData->overviewPage.selectedCard -= NUM_BATTLERS_PER_SIDE;

    if (!sBattleInfoData->overviewPage.cards[sBattleInfoData->overviewPage.selectedCard].isActive)
        CycleToPreviousBattler();
}

static void CycleToBattlerAtBottom(void)
{
    if (sBattleInfoData->overviewPage.selectedCard + NUM_BATTLERS_PER_SIDE >= MAX_BATTLERS_COUNT)
        sBattleInfoData->overviewPage.selectedCard -= NUM_BATTLERS_PER_SIDE;
    else
        sBattleInfoData->overviewPage.selectedCard += NUM_BATTLERS_PER_SIDE;

    if (!sBattleInfoData->overviewPage.cards[sBattleInfoData->overviewPage.selectedCard].isActive)
        CycleToPreviousBattler();
}

static u32 GetSelectedBattler(void)
{
    return sBattleInfoData->overviewPage.cards[sBattleInfoData->overviewPage.selectedCard].battler;
}

static struct Pokemon *BattleInfoGetBattlerPartyMon(u32 battlerId)
{
    // Opponent mons displays as illusioned, the player ones not
    if (GetBattlerSide(battlerId) == B_SIDE_PLAYER)
        return GetBattlerPartyIndexPtr(battlerId);
    else
        return GetBattlerIllusionPartyIndexPtr(battlerId);
}

static const u8 *GetSideTrainerName(u32 side)
{
    if (side == B_SIDE_PLAYER)
        return gSaveBlock2Ptr->playerName;
    else
        return gTrainers[gTrainerBattleOpponent_A].trainerName;
}

static const u8 *GetTrainerNameForBattler(u32 battler)
{
    if (GetBattlerSide(battler) == B_SIDE_PLAYER)
    {
        if (GetBattlerPosition(battler) == B_POSITION_PLAYER_RIGHT && (gBattleTypeFlags & BATTLE_TYPE_INGAME_PARTNER))
            return GetTrainerPartnerName();
        else
            return gSaveBlock2Ptr->playerName;
    }
    else
        return gTrainers[gTrainerBattleOpponent_A].trainerName;
}

static void PrintTextOnWindow(u32 windowId, u32 fontId, u32 x, u32 y, const u8 *colors, const u8 *text)
{
    AddTextPrinterParameterized4(windowId, fontId, x, y, 0, 0, colors, 0xFF, text);
}

static u32 MakeEven(u32 value)
{
    if (value % 2 != 0)
        value++;
    return value;
}

static u32 PixelsToTiles(u32 width)
{
    return (width + 8 - 1) / 8;
}

static void SetBgTile(s32 x, u32 y, u32 tileNum)
{
    sBattleInfoData->bg1Tilemap[y * B_INFO_TILEMAP_WIDTH + x] = tileNum;
}

static void FillBgRect(u32 x, u32 y, u32 width, u32 height, u32 tileNum)
{
    u32 xi, yi;
    
    for (yi = y; yi < y + height; yi++)
    {
        for (xi = x; xi < x + width; xi++)
            SetBgTile(xi, yi, tileNum);
    }
}

static void DrawHeaderBoxRow(u32 cornerLeftTile, u32 fillTile, u32 cornerRightTile, s32 x, u32 y, u32 width)
{
    u32 xi;
    
    SetBgTile(x, y, cornerLeftTile);
    SetBgTile(x + width - 1, y, cornerRightTile);
    
    for (xi = x + 1; xi < x + width - 1; xi++)
        SetBgTile(xi, y, fillTile);
}
