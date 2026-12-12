#include "decompress.h"
#include "gflib.h"
#include "global.h"
#include "item.h"
#include "malloc.h"
#include "menu.h"
#include "menu_helpers.h"
#include "mining_minigame.h"
#include "m4a.h"
#include "new_menu_helpers.h"
#include "random.h"
#include "scanline_effect.h"
#include "text_window_graphics.h"
#include "constants/songs.h"

enum
{
    TERRAIN_LAYER_0,
    TERRAIN_LAYER_1,
    TERRAIN_LAYER_2,
    TERRAIN_LAYER_3,
    TERRAIN_LAYER_4,
    TERRAIN_LAYER_5,
    TERRAIN_LAYER_CLEARED,
};

enum
{
    STRESS_LEVEL_POS_0,
    STRESS_LEVEL_POS_1,
    STRESS_LEVEL_POS_2,
    STRESS_LEVEL_POS_3,
    STRESS_LEVEL_POS_4,
    STRESS_LEVEL_POS_5,
    STRESS_LEVEL_POS_6,
    STRESS_LEVEL_POS_7,
    STRESS_LEVEL_POS_MAX,
};

enum
{
    ITEM_STATE_ID_NONE,     // Placeholder ID
    ITEM_STATE_ID_1,        // ID for item 1 in zone 1
    ITEM_STATE_ID_2,        // ID for item 2 in zone 2
    ITEM_STATE_ID_3,        // ID for item 3 in zone 3
    ITEM_STATE_ID_4,        // ID for item 4 in zone 4
    ITEM_STATE_TILE_DUG_UP,
    ITEM_STATE_ID_STONE,    // Stones dont need seperate IDs in the itemMap array. We just need to know that there is a stone, so we use this ID for both stones.
};

enum
{
    RARITY_COMMON,
    RARITY_UNCOMMON,
    RARITY_RARE,
};

enum
{
    MININGID_NONE,
    MININGID_STONE_1X4,
    MININGID_STONE_4X1,
    MININGID_STONE_2X4,
    MININGID_STONE_4X2,
    MININGID_STONE_2X2,
    MININGID_STONE_3X3,
    MININGID_STONE_SNAKE1,
    MININGID_STONE_SNAKE2,
    MININGID_STONE_MUSHROOM1,
    MININGID_STONE_MUSHROOM2,
    MININGID_HEART_SCALE,
    MININGID_HARD_STONE,
    MININGID_REVIVE,
    MININGID_STAR_PIECE,
    MININGID_DAMP_ROCK,
    MININGID_RED_SHARD,
    MININGID_BLUE_SHARD,
    MININGID_IRON_BALL,
    MININGID_REVIVE_MAX,
    MININGID_EVER_STONE,
    MININGID_OVAL_STONE,
    MININGID_FLOAT_STONE,
    MININGID_RARE_BONE,
    MININGID_LIGHT_CLAY,
    MININGID_HEAT_ROCK,
    MININGID_ICY_ROCK,
    MININGID_SMOOTH_ROCK,
    MININGID_YELLOW_SHARD,
    MININGID_GREEN_SHARD,
    MININGID_LEAF_STONE,
    MININGID_FIRE_STONE,
    MININGID_WATER_STONE,
    MININGID_THUNDER_STONE,
    MININGID_MOON_STONE,
    MININGID_SUN_STONE,
    MININGID_ICE_STONE,
    MININGID_SHINY_STONE,
    MININGID_DUSK_STONE,
    MININGID_DAWN_STONE,
    MININGID_HELIX_FOSSIL,
    MININGID_DOME_FOSSIL,
    MININGID_OLD_AMBER,
    MININGID_ROOT_FOSSIL,
    MININGID_CLAW_FOSSIL,
    MININGID_SKULL_FOSSIL,
    MININGID_ARMOR_FOSSIL,
    MININGID_COVER_FOSSIL,
    MININGID_PLUME_FOSSIL,
    MININGID_SAIL_FOSSIL,
    MININGID_JAW_FOSSIL,
    MINING_COUNT_ID_STONE = MININGID_STONE_MUSHROOM2,
};

enum
{
    MINING_TAG_DUMMY,
    MINING_TAG_CURSOR,
    MINING_TAG_BUTTONS,
    MINING_TAG_PAL_ITEM1,
    MINING_TAG_PAL_ITEM2,
    MINING_TAG_PAL_ITEM3,
    MINING_TAG_PAL_ITEM4,
    MINING_TAG_PAL_HIT_EFFECTS,
    MINING_TAG_HIT_EFFECT_HAMMER,
    MINING_TAG_HIT_EFFECT_PICKAXE,
    MINING_TAG_HIT_HAMMER,
    MINING_TAG_HIT_PICKAXE,
    
    MINING_TAG_ITEM_HEARTSCALE,
    MINING_TAG_ITEM_HARDSTONE,
    MINING_TAG_ITEM_REVIVE,
    MINING_TAG_ITEM_STAR_PIECE,
    MINING_TAG_ITEM_DAMP_ROCK,
    MINING_TAG_ITEM_RED_SHARD,
    MINING_TAG_ITEM_BLUE_SHARD,
    MINING_TAG_ITEM_IRON_BALL,
    MINING_TAG_ITEM_REVIVE_MAX,
    MINING_TAG_ITEM_EVER_STONE,
    MINING_TAG_ITEM_OVAL_STONE,
    MINING_TAG_ITEM_FLOAT_STONE,
    MINING_TAG_ITEM_RARE_BONE,
    MINING_TAG_ITEM_LIGHT_CLAY,
    MINING_TAG_ITEM_HEAT_ROCK,
    MINING_TAG_ITEM_ICY_ROCK,
    MINING_TAG_ITEM_SMOOTH_ROCK,
    MINING_TAG_ITEM_YELLOW_SHARD,
    MINING_TAG_ITEM_GREEN_SHARD,
    MINING_TAG_ITEM_LEAF_STONE,
    MINING_TAG_ITEM_FIRE_STONE,
    MINING_TAG_ITEM_WATER_STONE,
    MINING_TAG_ITEM_THUNDER_STONE,
    MINING_TAG_ITEM_MOON_STONE,
    MINING_TAG_ITEM_SUN_STONE,
    MINING_TAG_ITEM_ICE_STONE,
    MINING_TAG_ITEM_SHINY_STONE,
    MINING_TAG_ITEM_DUSK_STONE,
    MINING_TAG_ITEM_DAWN_STONE,
    MINING_TAG_ITEM_HELIX_FOSSIL,
    MINING_TAG_ITEM_DOME_FOSSIL,
    MINING_TAG_ITEM_OLD_AMBER,
    MINING_TAG_ITEM_ROOT_FOSSIL,
    MINING_TAG_ITEM_CLAW_FOSSIL,
    MINING_TAG_ITEM_SKULL_FOSSIL,
    MINING_TAG_ITEM_ARMOR_FOSSIL,
    MINING_TAG_ITEM_COVER_FOSSIL,
    MINING_TAG_ITEM_PLUME_FOSSIL,
    MINING_TAG_ITEM_SAIL_FOSSIL,
    MINING_TAG_ITEM_JAW_FOSSIL,

    MINING_TAG_STONE_1X4,
    MINING_TAG_STONE_4X1,
    MINING_TAG_STONE_2X4,
    MINING_TAG_STONE_4X2,
    MINING_TAG_STONE_2X2,
    MINING_TAG_STONE_3X3,
    MINING_TAG_STONE_SNAKE1,
    MINING_TAG_STONE_SNAKE2,
    MINING_TAG_STONE_MUSHROOM1,
    MINING_TAG_STONE_MUSHROOM2,
};

#define BLUE_BUTTON 0
#define RED_BUTTON  1

#define MINING_WALL_BORDER_X_RIGHT 11
#define MINING_WALL_BORDER_X_LEFT  0
#define MINING_WALL_BORDER_Y_UP    2
#define MINING_WALL_BORDER_Y_DOWN  9 // '9' Instead of '7' because of the first two tiles which are used up by stress level indicator

#define MINING_WALL_WIDTH  12
#define MINING_WALL_HEIGHT 8
#define MINING_WALL_SIZE   (MINING_WALL_WIDTH * MINING_WALL_HEIGHT)

#define MINING_ZONE_1_X_LEFT_BOUNDARY   0
#define MINING_ZONE_1_X_RIGHT_BOUNDARY  5
#define MINING_ZONE_1_Y_UP_BOUNDARY     0
#define MINING_ZONE_1_Y_DOWN_BOUNDARY   3

#define MINING_ZONE_2_X_LEFT_BOUNDARY   0
#define MINING_ZONE_2_X_RIGHT_BOUNDARY  5
#define MINING_ZONE_2_Y_UP_BOUNDARY     4
#define MINING_ZONE_2_Y_DOWN_BOUNDARY   MINING_WALL_HEIGHT - 1

#define MINING_ZONE_3_X_LEFT_BOUNDARY   6
#define MINING_ZONE_3_X_RIGHT_BOUNDARY  MINING_WALL_WIDTH - 1
#define MINING_ZONE_3_Y_UP_BOUNDARY     0
#define MINING_ZONE_3_Y_DOWN_BOUNDARY   3

#define MINING_ZONE_4_X_LEFT_BOUNDARY   6
#define MINING_ZONE_4_X_RIGHT_BOUNDARY  MINING_WALL_WIDTH - 1
#define MINING_ZONE_4_Y_UP_BOUNDARY     4
#define MINING_ZONE_4_Y_DOWN_BOUNDARY   MINING_WALL_HEIGHT - 1

#define MAX_NUM_BURIED_ITEMS  4
#define MAX_NUM_BURIED_STONES 2

struct BuriedItem
{
    u16 bagItemId;
    u8 miningItemId;
    bool8 isDugUp:1;
    bool8 isSelected:1;
    bool8 unused:6;
    u32 buriedItemTileCount;
    u8 spriteId;
};

struct MiningState
{
    MainCallback exitCallback;
    u32 layerMap[MINING_WALL_SIZE]; // Array representing the screen. Determines virtual layers
    u32 itemMap[MINING_WALL_SIZE]; // Determines where items are on the screen
    struct BuriedItem buriedItems[MAX_NUM_BURIED_ITEMS];
    struct BuriedItem buriedStones[MAX_NUM_BURIED_STONES];
    u32 cursorX;
    u32 cursorY;
    u8 bRedSpriteId;
    u8 bBlueSpriteId;
    u8 shakeHitEffectSpriteId;
    u8 shakeHitToolSpriteId;
    u8 miningEndItemIndex:3;
    u8 shakeStepCounter:5; // Shake steps
    u8 stressLevelPos:4; // Which crack portion
    u8 stressLevelCount:3; // How many cracks in one 32x32 portion
    u8 shouldShake:1;
    u8 toggleShakeDuringAnimation:1;
    u8 shakeDuration:3; // How many times should the shaking loop?
    u8 isCollapseAnimActive:1;
    u8 tool:1; // Hammer or Pickaxe
    u8 isCursorInvisible:1;
    u8 unused:1;
    u32 delayCounter;
    u16 *bg1TilemapBuffer; // Wall collapse
    u16 *bg2TilemapBuffer; // Stress level and terrain layers
    u16 *bg3TilemapBuffer; // UI background
};

static void Mining_SetupCB(void);
static void Mining_InitBgs(void);
static void Mining_InitWindows(void);
static void InitWallCollapseTilemap(void);
static void Mining_DrawRandomTerrain(void);
static void Terrain_DrawLayerTileToScreen(u16 *ptr, u32 x, u32 y, u32 layer);
static void OverwriteTileDataInTilemapBuffer(u16 *tilemapBuf, u32 x, u32 y, u32 tile, u32 pal);
static bool32 Terrain_Hammer_OverwriteTiles(u16 *ptr, u32 pos);
static bool32 Terrain_Pickaxe_OverwriteTiles(u16 *ptr, u32 pos);
static void StressLevel_Draw_0(u32 stressPosOffset, u16 *ptr);
static void StressLevel_Draw_1(u32 stressPosOffset, u16 *ptr);
static void StressLevel_Draw_2(u32 stressPosOffset, u16 *ptr);
static void StressLevel_Draw_3(u32 stressPosOffset, u16 *ptr);
static void StressLevel_Draw_4(u32 stressPosOffset, u16 *ptr);
static void StressLevel_Draw_5(u32 stressPosOffset, u16 *ptr);
static void StressLevel_Draw_6(u32 stressPosOffset, u16 *ptr);
static void InitBuriedItems(void);
static void SetBuriedItemId(u32 index, u32 miningItemId);
static void SetBuriedItemStatus(u32 index, bool32 isDugUp);
static void Mining_LoadSpriteGraphics(void);
static void InitItemIfSelected(u32 index);
static void DoDrawRandomItem(u32 itemStateId, u32 itemId);
static void DrawItemSprite(u32 x, u32 y, u32 itemId, u32 itemNumPalTag, u32 itemStateId);
static void InitRandomStones(void);
static void DoDrawRandomStone(u32 itemId);
static void Mining_CheckItemFound(void);
static void Task_MiningWaitFadeIn(u32 taskId);
static void Task_WaitButtonPressOpening(u32 taskId);
static void Task_MiningMainInput(u32 taskId);
static void EndMining(u32 taskId);
static void Task_EndMining_GiveItems(u32 taskId);
static void Task_EndMining_GiveItems_PrintBagFull(u32 taskId);
static void Task_MiningFadeAndExitMenu(u32 taskId);
static void Task_MiningUi_Shake(u32 taskId);
static void WallCollapseAnimation(void);
static void Task_WallCollapseDelay(u32 taskId);
static void PrintMessage(const u8 *string);
static bool32 Mining_IsTextPrinterActive(bool32 clearWindow);
static void SpriteCB_Cursor(struct Sprite *sprite);

static EWRAM_DATA struct MiningState *sMiningUiState = NULL;

static const u32 sUiTiles[] = INCBIN_U32("graphics/mining_minigame/ui.4bpp.lz");
static const u16 sUiPalette[] = INCBIN_U16("graphics/mining_minigame/ui.gbapal");
static const u32 sUiTilemap[] = INCBIN_U32("graphics/mining_minigame/ui.bin.lz");
static const u32 sCollapseScreenTiles[] = INCBIN_U32("graphics/mining_minigame/collapse.4bpp.lz");
static const u16 sCollapseScreenPalette[] = INCBIN_U16("graphics/mining_minigame/collapse.gbapal");
static const u32 sStressLevelAndTerrainTiles[] = INCBIN_U32("graphics/mining_minigame/stress_level_terrain.4bpp.lz");
static const u16 sStressLevelAndTerrainPalette[] = INCBIN_U16("graphics/mining_minigame/stress_level_terrain.gbapal");
static const u32 sStressLevelAndTerrainTilemap[] = INCBIN_U32("graphics/mining_minigame/stress_level_terrain.bin.lz");
static const u32 sCursorGfx[] = INCBIN_U32("graphics/mining_minigame/cursor.4bpp.lz");
static const u16 sCursorPal[] = INCBIN_U16("graphics/mining_minigame/cursor.gbapal");
static const u32 sButtonGfx[] = INCBIN_U32("graphics/mining_minigame/buttons.4bpp.lz");
static const u16 sButtonPal[] = INCBIN_U16("graphics/mining_minigame/buttons.gbapal");
static const u32 sHitEffectHammerGfx[] = INCBIN_U32("graphics/mining_minigame/hit_effect_hammer.4bpp.lz");
static const u32 sHitEffectPickaxeGfx[] = INCBIN_U32("graphics/mining_minigame/hit_effect_pickaxe.4bpp.lz");
static const u32 sHitHammerGfx[] = INCBIN_U32("graphics/mining_minigame/hit_hammer.4bpp.lz");
static const u32 sHitPickaxeGfx[] = INCBIN_U32("graphics/mining_minigame/hit_pickaxe.4bpp.lz");
static const u16 sHitEffectPal[] = INCBIN_U16("graphics/mining_minigame/hit_effects.gbapal");
static const u8 sMiningMessageBoxGfx[] = INCBIN_U8("graphics/mining_minigame/message_box.4bpp");
static const u16 sMiningMessageBoxPal[] = INCBIN_U16("graphics/mining_minigame/message_box.gbapal");

static const u16 sStonePal[] = INCBIN_U16("graphics/mining_minigame/stones/stones.gbapal");
static const u32 sStone1x4Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_1x4.4bpp.lz");
static const u32 sStone4x1Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_4x1.4bpp.lz");
static const u32 sStone2x4Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_2x4.4bpp.lz");
static const u32 sStone4x2Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_4x2.4bpp.lz");
static const u32 sStone2x2Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_2x2.4bpp.lz");
static const u32 sStone3x3Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_3x3.4bpp.lz");
static const u32 sStoneSnake1Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_snake1.4bpp.lz");
static const u32 sStoneSnake2Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_snake2.4bpp.lz");
static const u32 sStoneMushroom1Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_mushroom1.4bpp.lz");
static const u32 sStoneMushroom2Gfx[] = INCBIN_U32("graphics/mining_minigame/stones/stone_mushroom2.4bpp.lz");

static const u32 sItemHardStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/hard_stone.4bpp.lz");
static const u16 sItemHardStonePal[] = INCBIN_U16("graphics/mining_minigame/items/hard_stone.gbapal");
static const u32 sItemReviveGfx[] = INCBIN_U32("graphics/mining_minigame/items/revive.4bpp.lz");
static const u16 sItemRevivePal[] = INCBIN_U16("graphics/mining_minigame/items/revive.gbapal");
static const u32 sItemStarPieceGfx[] = INCBIN_U32("graphics/mining_minigame/items/star_piece.4bpp.lz");
static const u16 sItemStarPiecePal[] = INCBIN_U16("graphics/mining_minigame/items/star_piece.gbapal");
static const u32 sItemDampRockGfx[] = INCBIN_U32("graphics/mining_minigame/items/damp_rock.4bpp.lz");
static const u16 sItemDampRockPal[] = INCBIN_U16("graphics/mining_minigame/items/damp_rock.gbapal");
static const u32 sItemRedShardGfx[] = INCBIN_U32("graphics/mining_minigame/items/red_shard.4bpp.lz");
static const u16 sItemRedShardPal[] = INCBIN_U16("graphics/mining_minigame/items/red_shard.gbapal");
static const u32 sItemBlueShardGfx[] = INCBIN_U32("graphics/mining_minigame/items/blue_shard.4bpp.lz");
static const u16 sItemBlueShardPal[] = INCBIN_U16("graphics/mining_minigame/items/blue_shard.gbapal");
static const u32 sItemYellowShardGfx[] = INCBIN_U32("graphics/mining_minigame/items/yellow_shard.4bpp.lz");
static const u16 sItemYellowShardPal[] = INCBIN_U16("graphics/mining_minigame/items/yellow_shard.gbapal");
static const u32 sItemGreenShardGfx[] = INCBIN_U32("graphics/mining_minigame/items/green_shard.4bpp.lz");
static const u16 sItemGreenShardPal[] = INCBIN_U16("graphics/mining_minigame/items/green_shard.gbapal");
static const u32 sItemIronBallGfx[] = INCBIN_U32("graphics/mining_minigame/items/iron_ball.4bpp.lz");
static const u16 sItemIronBallPal[] = INCBIN_U16("graphics/mining_minigame/items/iron_ball.gbapal");
static const u32 sItemReviveMaxGfx[] = INCBIN_U32("graphics/mining_minigame/items/revive_max.4bpp.lz");
static const u16 sItemReviveMaxPal[] = INCBIN_U16("graphics/mining_minigame/items/revive_max.gbapal");
static const u32 sItemEverStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/ever_stone.4bpp.lz");
static const u16 sItemEverStonePal[] = INCBIN_U16("graphics/mining_minigame/items/ever_stone.gbapal");
static const u32 sItemHeartScaleGfx[] = INCBIN_U32("graphics/mining_minigame/items/heart_scale.4bpp.lz");
static const u16 sItemHeartScalePal[] = INCBIN_U16("graphics/mining_minigame/items/heart_scale.gbapal");
static const u32 sItemOvalStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/oval_stone.4bpp.lz");
static const u16 sItemOvalStonePal[] = INCBIN_U16("graphics/mining_minigame/items/oval_stone.gbapal");
static const u32 sItemFloatStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/float_stone.4bpp.lz");
static const u16 sItemFloatStonePal[] = INCBIN_U16("graphics/mining_minigame/items/float_stone.gbapal");
static const u32 sItemRareBoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/rare_bone.4bpp.lz");
static const u16 sItemRareBonePal[] = INCBIN_U16("graphics/mining_minigame/items/rare_bone.gbapal");
static const u32 sItemLightClayGfx[] = INCBIN_U32("graphics/mining_minigame/items/light_clay.4bpp.lz");
static const u16 sItemLightClayPal[] = INCBIN_U16("graphics/mining_minigame/items/light_clay.gbapal");
static const u32 sItemHeatRockGfx[] = INCBIN_U32("graphics/mining_minigame/items/heat_rock.4bpp.lz");
static const u16 sItemHeatRockPal[] = INCBIN_U16("graphics/mining_minigame/items/heat_rock.gbapal");
static const u32 sItemIcyRockGfx[] = INCBIN_U32("graphics/mining_minigame/items/icy_rock.4bpp.lz");
static const u16 sItemIcyRockPal[] = INCBIN_U16("graphics/mining_minigame/items/icy_rock.gbapal");
static const u32 sItemSmoothRockGfx[] = INCBIN_U32("graphics/mining_minigame/items/smooth_rock.4bpp.lz");
static const u16 sItemSmoothRockPal[] = INCBIN_U16("graphics/mining_minigame/items/smooth_rock.gbapal");
static const u32 sItemLeafStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/leaf_stone.4bpp.lz");
static const u16 sItemLeafStonePal[] = INCBIN_U16("graphics/mining_minigame/items/leaf_stone.gbapal");
static const u32 sItemFireStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/fire_stone.4bpp.lz");
static const u16 sItemFireStonePal[] = INCBIN_U16("graphics/mining_minigame/items/fire_stone.gbapal");
static const u32 sItemWaterStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/water_stone.4bpp.lz");
static const u16 sItemWaterStonePal[] = INCBIN_U16("graphics/mining_minigame/items/water_stone.gbapal");
static const u32 sItemThunderStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/thunder_stone.4bpp.lz");
static const u16 sItemThunderStonePal[] = INCBIN_U16("graphics/mining_minigame/items/thunder_stone.gbapal");
static const u32 sItemMoonStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/moon_stone.4bpp.lz");
static const u16 sItemMoonStonePal[] = INCBIN_U16("graphics/mining_minigame/items/moon_stone.gbapal");
static const u32 sItemSunStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/sun_stone.4bpp.lz");
static const u16 sItemSunStonePal[] = INCBIN_U16("graphics/mining_minigame/items/sun_stone.gbapal");
static const u32 sItemIceStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/ice_stone.4bpp.lz");
static const u16 sItemIceStonePal[] = INCBIN_U16("graphics/mining_minigame/items/ice_stone.gbapal");
static const u32 sItemShinyStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/shiny_stone.4bpp.lz");
static const u16 sItemShinyStonePal[] = INCBIN_U16("graphics/mining_minigame/items/shiny_stone.gbapal");
static const u32 sItemDuskStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/dusk_stone.4bpp.lz");
static const u16 sItemDuskStonePal[] = INCBIN_U16("graphics/mining_minigame/items/dusk_stone.gbapal");
static const u32 sItemDawnStoneGfx[] = INCBIN_U32("graphics/mining_minigame/items/dawn_stone.4bpp.lz");
static const u16 sItemDawnStonePal[] = INCBIN_U16("graphics/mining_minigame/items/dawn_stone.gbapal");
static const u32 sItemOldAmberGfx[] = INCBIN_U32("graphics/mining_minigame/items/old_amber.4bpp.lz");
static const u16 sItemOldAmberPal[] = INCBIN_U16("graphics/mining_minigame/items/old_amber.gbapal");
static const u32 sItemHelixFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/helix_fossil.4bpp.lz");
static const u32 sItemDomeFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/dome_fossil.4bpp.lz");
static const u32 sItemRootFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/root_fossil.4bpp.lz");
static const u32 sItemClawFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/claw_fossil.4bpp.lz");
static const u32 sItemSkullFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/skull_fossil.4bpp.lz");
static const u32 sItemArmorFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/armor_fossil.4bpp.lz");
static const u32 sItemCoverFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/cover_fossil.4bpp.lz");
static const u32 sItemPlumeFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/plume_fossil.4bpp.lz");
static const u32 sItemSailFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/sail_fossil.4bpp.lz");
static const u32 sItemJawFossilGfx[] = INCBIN_U32("graphics/mining_minigame/items/jaw_fossil.4bpp.lz");
static const u16 sItemFossilPal[] = INCBIN_U16("graphics/mining_minigame/items/fossil.gbapal");

static const struct CompressedSpriteSheet sSpriteSheet_Cursor =
{
    sCursorGfx, 384, MINING_TAG_CURSOR
};

static const struct SpritePalette sSpritePal_Cursor =
{
    sCursorPal, MINING_TAG_CURSOR
};

static const struct CompressedSpriteSheet sSpriteSheet_Buttons =
{
    sButtonGfx, 4096, MINING_TAG_BUTTONS
};

static const struct SpritePalette sSpritePal_Buttons =
{
    sButtonPal, MINING_TAG_BUTTONS
};

static const struct CompressedSpriteSheet sSpriteSheet_HitEffectHammer =
{
    sHitEffectHammerGfx, 2048, MINING_TAG_HIT_EFFECT_HAMMER
};

static const struct CompressedSpriteSheet sSpriteSheet_HitEffectPickaxe =
{
    sHitEffectPickaxeGfx, 2048, MINING_TAG_HIT_EFFECT_PICKAXE
};

static const struct CompressedSpriteSheet sSpriteSheet_HitHammer =
{
    sHitHammerGfx, 1024, MINING_TAG_HIT_HAMMER
};

static const struct CompressedSpriteSheet sSpriteSheet_HitPickaxe =
{
    sHitPickaxeGfx, 1024, MINING_TAG_HIT_PICKAXE
};

static const struct SpritePalette sSpritePal_HitEffect =
{
    sHitEffectPal, MINING_TAG_PAL_HIT_EFFECTS
};

static const struct OamData sOamItem64x64 =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = ST_OAM_SIZE_3,
    .tileNum = 0,
#ifndef NDEBUG
    .priority = 0,
#else
    .priority = 3,
#endif
    .paletteNum = 0,
};

static const struct SpriteTemplate sSpriteTemplate_MiningItemAndStone =
{
    .tileTag = 0,
    .paletteTag = 0,
    .oam = &sOamItem64x64,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sOamCursor =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = ST_OAM_SIZE_1,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const union AnimCmd sAnimCmdCursor[] =
{
    ANIMCMD_FRAME(0, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_FRAME(8, 8),
    ANIMCMD_FRAME(4, 8),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sCursorAnim[] =
{
    sAnimCmdCursor,
};

static const struct SpriteTemplate sSpriteCursor =
{
    .tileTag = MINING_TAG_CURSOR,
    .paletteTag = MINING_TAG_CURSOR,
    .oam = &sOamCursor,
    .anims = sCursorAnim,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCB_Cursor,
};

static const struct OamData sOamButton =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = ST_OAM_V_RECTANGLE,
    .x = 0,
    .matrixNum = 0,
    .size = ST_OAM_SIZE_3,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const union AnimCmd sAnimCmdButton_RedNotPressed[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnimCmdButton_RedPressed[] =
{
    ANIMCMD_FRAME(32, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnimCmdButton_BlueNotPressed[] =
{
    ANIMCMD_FRAME(64, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnimCmdButton_BluePressed[] =
{
    ANIMCMD_FRAME(96, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sButtonRedAnim[] =
{
    sAnimCmdButton_RedNotPressed,
    sAnimCmdButton_RedPressed,
};

static const union AnimCmd *const sButtonBlueAnim[] =
{
    sAnimCmdButton_BluePressed,
    sAnimCmdButton_BlueNotPressed,
};

static const struct SpriteTemplate sSpriteButtonRed =
{
    .tileTag = MINING_TAG_BUTTONS,
    .paletteTag = MINING_TAG_BUTTONS,
    .oam = &sOamButton,
    .anims = sButtonRedAnim,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteButtonBlue =
{
    .tileTag = MINING_TAG_BUTTONS,
    .paletteTag = MINING_TAG_BUTTONS,
    .oam = &sOamButton,
    .anims = sButtonBlueAnim,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct OamData sOamHitEffect =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = ST_OAM_SIZE_3,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const struct OamData sOamHitTools =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = ST_OAM_SQUARE,
    .x = 0,
    .matrixNum = 0,
    .size = ST_OAM_SIZE_2,
    .tileNum = 0,
    .priority = 2,
    .paletteNum = 0,
};

static const union AnimCmd sAnimCmd_EffectHit[] =
{
    ANIMCMD_FRAME(0, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd sAnimCmd_EffectNotHit[] =
{
    ANIMCMD_FRAME(16, 30),
    ANIMCMD_JUMP(0),
};

static const union AnimCmd *const sHitToolAnim[] =
{
    sAnimCmd_EffectHit,
    sAnimCmd_EffectNotHit,
};

static const struct SpriteTemplate sSpriteHitEffectHammer =
{
    .tileTag = MINING_TAG_HIT_EFFECT_HAMMER,
    .paletteTag = MINING_TAG_PAL_HIT_EFFECTS,
    .oam = &sOamHitEffect,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteHitHammer =
{
    .tileTag = MINING_TAG_HIT_HAMMER,
    .paletteTag = MINING_TAG_PAL_HIT_EFFECTS,
    .oam = &sOamHitTools,
    .anims = sHitToolAnim,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteHitEffectPickaxe =
{
    .tileTag = MINING_TAG_HIT_EFFECT_PICKAXE,
    .paletteTag = MINING_TAG_PAL_HIT_EFFECTS,
    .oam = &sOamHitEffect,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteHitPickaxe =
{
    .tileTag = MINING_TAG_HIT_PICKAXE,
    .paletteTag = MINING_TAG_PAL_HIT_EFFECTS,
    .oam = &sOamHitTools ,
    .anims = sHitToolAnim,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

struct
{
    bool32 (*terrainClearFunction)(u16*, u32);
    const struct SpriteTemplate *hitEffectTemplate;
    const struct SpriteTemplate *hitToolTemplate;
    u16 hitSoundEffect;
} static const sMiningTools[] =
{
    [BLUE_BUTTON] =
    {
        .terrainClearFunction = Terrain_Pickaxe_OverwriteTiles,
        .hitEffectTemplate = &sSpriteHitEffectPickaxe,
        .hitToolTemplate = &sSpriteHitPickaxe,
        .hitSoundEffect = SE_M_DIG,
    },
    [RED_BUTTON] =
    {
        .terrainClearFunction = Terrain_Hammer_OverwriteTiles,
        .hitEffectTemplate = &sSpriteHitEffectHammer,
        .hitToolTemplate = &sSpriteHitHammer,
        .hitSoundEffect = SE_M_ROCK_THROW,
    },
};

struct
{
    u16 bagItemId;
    u16 tag;
    const u32 *gfxData;
    const u16 *paldata;
} static const sMiningItemList[] =
{
    [MININGID_NONE] =
    {
        .bagItemId = ITEM_NONE,
        .tag = 0,
        .gfxData = NULL,
        .paldata = NULL,
    },
    [MININGID_HARD_STONE] =
    {
        .bagItemId = ITEM_HARD_STONE,
        .tag = MINING_TAG_ITEM_HARDSTONE,
        .gfxData = sItemHardStoneGfx,
        .paldata = sItemHardStonePal,
    },
    [MININGID_REVIVE] =
    {
        .bagItemId = ITEM_REVIVE,
        .tag = MINING_TAG_ITEM_REVIVE,
        .gfxData = sItemReviveGfx,
        .paldata = sItemRevivePal,
    },
    [MININGID_STAR_PIECE] =
    {
        .bagItemId = ITEM_STAR_PIECE,
        .tag = MINING_TAG_ITEM_STAR_PIECE,
        .gfxData = sItemStarPieceGfx,
        .paldata = sItemStarPiecePal,
    },
    [MININGID_DAMP_ROCK] =
    {
        .bagItemId = ITEM_DAMP_ROCK,
        .tag = MINING_TAG_ITEM_DAMP_ROCK,
        .gfxData = sItemDampRockGfx,
        .paldata = sItemDampRockPal,
    },
    [MININGID_RED_SHARD] =
    {
        .bagItemId = ITEM_RED_SHARD,
        .tag = MINING_TAG_ITEM_RED_SHARD,
        .gfxData = sItemRedShardGfx,
        .paldata = sItemRedShardPal,
    },
    [MININGID_BLUE_SHARD] =
    {
        .bagItemId = ITEM_BLUE_SHARD,
        .tag = MINING_TAG_ITEM_BLUE_SHARD,
        .gfxData = sItemBlueShardGfx,
        .paldata = sItemBlueShardPal,
    },
    [MININGID_YELLOW_SHARD] =
    {
        .bagItemId = ITEM_YELLOW_SHARD,
        .tag = MINING_TAG_ITEM_YELLOW_SHARD,
        .gfxData = sItemYellowShardGfx,
        .paldata = sItemYellowShardPal,
    },
    [MININGID_GREEN_SHARD] =
    {
        .bagItemId = ITEM_GREEN_SHARD,
        .tag = MINING_TAG_ITEM_GREEN_SHARD,
        .gfxData = sItemGreenShardGfx,
        .paldata = sItemGreenShardPal,
    },
    [MININGID_IRON_BALL] =
    {
        .bagItemId = ITEM_IRON_BALL,
        .tag = MINING_TAG_ITEM_IRON_BALL,
        .gfxData = sItemIronBallGfx,
        .paldata = sItemIronBallPal,
    },
    [MININGID_REVIVE_MAX] =
    {
        .bagItemId = ITEM_MAX_REVIVE,
        .tag = MINING_TAG_ITEM_REVIVE_MAX,
        .gfxData = sItemReviveMaxGfx,
        .paldata = sItemReviveMaxPal,
    },
    [MININGID_EVER_STONE] =
    {
        .bagItemId = ITEM_EVERSTONE,
        .tag = MINING_TAG_ITEM_EVER_STONE,
        .gfxData = sItemEverStoneGfx,
        .paldata = sItemEverStonePal,
    },
    [MININGID_HEART_SCALE] =
    {
        .bagItemId = ITEM_HEART_SCALE,
        .tag = MINING_TAG_ITEM_HEARTSCALE,
        .gfxData = sItemHeartScaleGfx,
        .paldata = sItemHeartScalePal,
    },
    [MININGID_OVAL_STONE] =
    {
        .bagItemId = ITEM_OVAL_STONE,
        .tag = MINING_TAG_ITEM_OVAL_STONE,
        .gfxData = sItemOvalStoneGfx,
        .paldata = sItemOvalStonePal,
    },
    [MININGID_FLOAT_STONE] =
    {
        .bagItemId = ITEM_FLOAT_STONE,
        .tag = MINING_TAG_ITEM_FLOAT_STONE,
        .gfxData = sItemFloatStoneGfx,
        .paldata = sItemFloatStonePal,
    },
    [MININGID_RARE_BONE] =
    {
        .bagItemId = ITEM_RARE_BONE,
        .tag = MINING_TAG_ITEM_RARE_BONE,
        .gfxData = sItemRareBoneGfx,
        .paldata = sItemRareBonePal,
    },
    [MININGID_LIGHT_CLAY] =
    {
        .bagItemId = ITEM_LIGHT_CLAY,
        .tag = MINING_TAG_ITEM_LIGHT_CLAY,
        .gfxData = sItemLightClayGfx,
        .paldata = sItemLightClayPal,
    },
    [MININGID_HEAT_ROCK] =
    {
        .bagItemId = ITEM_HEAT_ROCK,
        .tag = MINING_TAG_ITEM_HEAT_ROCK,
        .gfxData = sItemHeatRockGfx,
        .paldata = sItemHeatRockPal,
    },
    [MININGID_ICY_ROCK] =
    {
        .bagItemId = ITEM_ICY_ROCK,
        .tag = MINING_TAG_ITEM_ICY_ROCK,
        .gfxData = sItemIcyRockGfx,
        .paldata = sItemIcyRockPal,
    },
    [MININGID_SMOOTH_ROCK] =
    {
        .bagItemId = ITEM_SMOOTH_ROCK,
        .tag = MINING_TAG_ITEM_SMOOTH_ROCK,
        .gfxData = sItemSmoothRockGfx,
        .paldata = sItemSmoothRockPal,
    },
    [MININGID_LEAF_STONE] =
    {
        .bagItemId = ITEM_LEAF_STONE,
        .tag = MINING_TAG_ITEM_LEAF_STONE,
        .gfxData = sItemLeafStoneGfx,
        .paldata = sItemLeafStonePal,
    },
    [MININGID_FIRE_STONE] =
    {
        .bagItemId = ITEM_FIRE_STONE,
        .tag = MINING_TAG_ITEM_FIRE_STONE,
        .gfxData = sItemFireStoneGfx,
        .paldata = sItemFireStonePal,
    },
    [MININGID_WATER_STONE] =
    {
        .bagItemId = ITEM_WATER_STONE,
        .tag = MINING_TAG_ITEM_WATER_STONE,
        .gfxData = sItemWaterStoneGfx,
        .paldata = sItemWaterStonePal,
    },
    [MININGID_THUNDER_STONE] =
    {
        .bagItemId = ITEM_THUNDER_STONE,
        .tag = MINING_TAG_ITEM_THUNDER_STONE,
        .gfxData = sItemThunderStoneGfx,
        .paldata = sItemThunderStonePal,
    },
    [MININGID_MOON_STONE] =
    {
        .bagItemId = ITEM_MOON_STONE,
        .tag = MINING_TAG_ITEM_MOON_STONE,
        .gfxData = sItemMoonStoneGfx,
        .paldata = sItemMoonStonePal,
    },
    [MININGID_SUN_STONE] =
    {
        .bagItemId = ITEM_SUN_STONE,
        .tag = MINING_TAG_ITEM_SUN_STONE,
        .gfxData = sItemSunStoneGfx,
        .paldata = sItemSunStonePal,
    },
    [MININGID_ICE_STONE] =
    {
        .bagItemId = ITEM_ICE_STONE,
        .tag = MINING_TAG_ITEM_ICE_STONE,
        .gfxData = sItemIceStoneGfx,
        .paldata = sItemIceStonePal,
    },
    [MININGID_SHINY_STONE] =
    {
        .bagItemId = ITEM_SHINY_STONE,
        .tag = MINING_TAG_ITEM_SHINY_STONE,
        .gfxData = sItemShinyStoneGfx,
        .paldata = sItemShinyStonePal,
    },
    [MININGID_DUSK_STONE] =
    {
        .bagItemId = ITEM_DUSK_STONE,
        .tag = MINING_TAG_ITEM_DUSK_STONE,
        .gfxData = sItemDuskStoneGfx,
        .paldata = sItemDuskStonePal,
    },
    [MININGID_DAWN_STONE] =
    {
        .bagItemId = ITEM_DAWN_STONE,
        .tag = MINING_TAG_ITEM_DAWN_STONE,
        .gfxData = sItemDawnStoneGfx,
        .paldata = sItemDawnStonePal,
    },
    [MININGID_HELIX_FOSSIL] =
    {
        .bagItemId = ITEM_HELIX_FOSSIL,
        .tag = MINING_TAG_ITEM_HELIX_FOSSIL,
        .gfxData = sItemHelixFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_DOME_FOSSIL] =
    {
        .bagItemId = ITEM_DOME_FOSSIL,
        .tag = MINING_TAG_ITEM_DOME_FOSSIL,
        .gfxData = sItemDomeFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_OLD_AMBER] =
    {
        .bagItemId = ITEM_OLD_AMBER,
        .tag = MINING_TAG_ITEM_OLD_AMBER,
        .gfxData = sItemOldAmberGfx,
        .paldata = sItemOldAmberPal,
    },
    [MININGID_ROOT_FOSSIL] =
    {
        .bagItemId = ITEM_ROOT_FOSSIL,
        .tag = MINING_TAG_ITEM_ROOT_FOSSIL,
        .gfxData = sItemRootFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_CLAW_FOSSIL] =
    {
        .bagItemId = ITEM_CLAW_FOSSIL,
        .tag = MINING_TAG_ITEM_CLAW_FOSSIL,
        .gfxData = sItemClawFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_SKULL_FOSSIL] =
    {
        .bagItemId = ITEM_SKULL_FOSSIL,
        .tag = MINING_TAG_ITEM_SKULL_FOSSIL,
        .gfxData = sItemSkullFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_ARMOR_FOSSIL] =
    {
        .bagItemId = ITEM_ARMOR_FOSSIL,
        .tag = MINING_TAG_ITEM_ARMOR_FOSSIL,
        .gfxData = sItemArmorFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_COVER_FOSSIL] =
    {
        .bagItemId = ITEM_COVER_FOSSIL,
        .tag = MINING_TAG_ITEM_COVER_FOSSIL,
        .gfxData = sItemCoverFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_PLUME_FOSSIL] =
    {
        .bagItemId = ITEM_PLUME_FOSSIL,
        .tag = MINING_TAG_ITEM_PLUME_FOSSIL,
        .gfxData = sItemPlumeFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_SAIL_FOSSIL] =
    {
        .bagItemId = ITEM_SAIL_FOSSIL,
        .tag = MINING_TAG_ITEM_SAIL_FOSSIL,
        .gfxData = sItemSailFossilGfx,
        .paldata = sItemFossilPal,
    },
    [MININGID_JAW_FOSSIL] =
    {
        .bagItemId = ITEM_JAW_FOSSIL,
        .tag = MINING_TAG_ITEM_JAW_FOSSIL,
        .gfxData = sItemJawFossilGfx,
        .paldata = sItemFossilPal,
    },
};

struct
{
    const u32 *gfxData;
    u16 tag;
} static const sMiningStoneTable[] =
{
    [MININGID_STONE_1X4 - 1]       = {sStone1x4Gfx, MINING_TAG_STONE_1X4},
    [MININGID_STONE_4X1 - 1]       = {sStone4x1Gfx, MINING_TAG_STONE_4X1},
    [MININGID_STONE_2X4 - 1]       = {sStone2x4Gfx, MINING_TAG_STONE_2X4},
    [MININGID_STONE_4X2 - 1]       = {sStone4x2Gfx, MINING_TAG_STONE_4X2},
    [MININGID_STONE_2X2 - 1]       = {sStone2x2Gfx, MINING_TAG_STONE_2X2},
    [MININGID_STONE_3X3 - 1]       = {sStone3x3Gfx, MINING_TAG_STONE_3X3},
    [MININGID_STONE_SNAKE1 - 1]    = {sStoneSnake1Gfx, MINING_TAG_STONE_SNAKE1},
    [MININGID_STONE_SNAKE2 - 1]    = {sStoneSnake2Gfx, MINING_TAG_STONE_SNAKE2},
    [MININGID_STONE_MUSHROOM1 - 1] = {sStoneMushroom1Gfx, MINING_TAG_STONE_MUSHROOM1},
    [MININGID_STONE_MUSHROOM2 - 1] = {sStoneMushroom2Gfx, MINING_TAG_STONE_MUSHROOM2},
};

static const u8 sItemRarityTable_Common[] =
{
    MININGID_HEART_SCALE,
    MININGID_RED_SHARD,
    MININGID_BLUE_SHARD,
    MININGID_YELLOW_SHARD,
    MININGID_GREEN_SHARD,
};

static const u8 sItemRarityTable_Uncommon[] =
{
    MININGID_IRON_BALL,
    MININGID_HARD_STONE,
    MININGID_REVIVE,
    MININGID_EVER_STONE,
};

static const u8 sItemRarityTable_Rare[] =
{
    MININGID_STAR_PIECE,
    MININGID_RARE_BONE,
    MININGID_DAMP_ROCK,
    MININGID_HEAT_ROCK,
    MININGID_REVIVE_MAX,
    MININGID_OVAL_STONE,
    MININGID_FLOAT_STONE,
    MININGID_LIGHT_CLAY,
    MININGID_ICY_ROCK,
    MININGID_SMOOTH_ROCK,
    MININGID_LEAF_STONE,
    MININGID_FIRE_STONE,
    MININGID_WATER_STONE,
    MININGID_THUNDER_STONE,
    MININGID_MOON_STONE,
    MININGID_SUN_STONE,
    MININGID_ICE_STONE,
    MININGID_SHINY_STONE,
    MININGID_DUSK_STONE,
    MININGID_DAWN_STONE,
    MININGID_HELIX_FOSSIL,
    MININGID_DOME_FOSSIL,
    MININGID_OLD_AMBER,
    MININGID_ROOT_FOSSIL,
    MININGID_CLAW_FOSSIL,
    MININGID_SKULL_FOSSIL,
    MININGID_ARMOR_FOSSIL,
    MININGID_COVER_FOSSIL,
    MININGID_PLUME_FOSSIL,
    MININGID_SAIL_FOSSIL,
    MININGID_JAW_FOSSIL,
};

static const struct BgTemplate sMiningBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 13,
        .priority = 0,
    },
    {
        .bg = 1,
        .charBaseIndex = 1,
        .mapBaseIndex = 29,
        .priority = 1,
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 30,
        .priority = 2
    },
    {
        .bg = 3,
        .charBaseIndex = 3,
        .mapBaseIndex = 31,
        .priority = 3
    },
};

static const struct WindowTemplate sWindowTemplates[] =
{
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 26,
        .height = 4,
        .paletteNum = 14,
        .baseBlock = 256,
    },
    DUMMY_WIN_TEMPLATE
};

#include "data/mining_minigame.h"

static void Mining_SelectItemsAndStones(void)
{
    u32 i;

#ifndef NDEBUG
    // Generates two itens if debug is active
    for (i = 0; i < 2; i++)
        sMiningUiState->buriedItems[i].isSelected = TRUE;
#else
    
    u32 numGeneratedItens = RandomUniform(RNG_MINING_ITEMS_COUNT, 2, MAX_NUM_BURIED_ITEMS);
    u8 zones[MAX_NUM_BURIED_ITEMS];
    
    for (i = 0; i < ARRAY_COUNT(zones); i++)
        zones[i] = i;
    
    ShuffleArray(zones);
    
    for (i = 0; i < numGeneratedItens; i++)
        sMiningUiState->buriedItems[zones[i]].isSelected = TRUE;
#endif

    // Default the values for each item
    for (i = 0; i < MAX_NUM_BURIED_ITEMS; i++)
        sMiningUiState->buriedItems[i].buriedItemTileCount = 0;
    
    // Always two stones
    for (i = 0; i < MAX_NUM_BURIED_STONES; i++)
        sMiningUiState->buriedStones[i].isSelected = TRUE;
}

void Mining_Init(MainCallback exitCallback)
{
    sMiningUiState = AllocZeroed(sizeof(struct MiningState));
    
    if (sMiningUiState == NULL)
        SetMainCallback2(exitCallback);
    else
    {
        sMiningUiState->exitCallback = exitCallback;
        sMiningUiState->bg1TilemapBuffer = AllocZeroed(0x800);
        sMiningUiState->bg2TilemapBuffer = AllocZeroed(0x800);
        sMiningUiState->bg3TilemapBuffer = AllocZeroed(0x800);

        Mining_SelectItemsAndStones();
        
        SetMainCallback2(Mining_SetupCB);
    }
}

static void Mining_FreeResources(void)
{
    FreeAllWindowBuffers();
    FREE_AND_SET_NULL(sMiningUiState->bg1TilemapBuffer);
    FREE_AND_SET_NULL(sMiningUiState->bg2TilemapBuffer);
    FREE_AND_SET_NULL(sMiningUiState->bg3TilemapBuffer);
    FREE_AND_SET_NULL(sMiningUiState);
}

static void Mining_VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void Mining_MainCB(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
    Mining_CheckItemFound();
}

static void Mining_SetupCB(void)
{
    switch (gMain.state)
    {
        case 0:
            SetVBlankHBlankCallbacksToNull();
            ClearScheduledBgCopiesToVram();
            break;
        case 1:
            FreeAllSpritePalettes();
            ResetPaletteFade();
            ResetSpriteData();
            ResetTasks();
            ScanlineEffect_Stop();
            break;
        case 2:
            Mining_InitBgs();
            break;
        case 3:
            SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
            SetGpuReg(REG_OFFSET_BLDCNT, 0);
            break;
        case 4:
            ShowBg(0);
            ShowBg(2);
            ShowBg(3);
            break;
        case 5:
            ResetTempTileDataBuffers();
            DecompressAndCopyTileDataToVram(1, sCollapseScreenTiles, 0, 0, 0);
            DecompressAndCopyTileDataToVram(2, sStressLevelAndTerrainTiles, 0, 0, 0);
            DecompressAndCopyTileDataToVram(3, sUiTiles, 0, 0, 0);
            break;
        case 6:
            if (FreeTempTileDataBuffersIfPossible())
                return;
            break;
        case 7:
            InitWallCollapseTilemap();
            LZDecompressWram(sStressLevelAndTerrainTilemap, sMiningUiState->bg2TilemapBuffer);
            LZDecompressWram(sUiTilemap, sMiningUiState->bg3TilemapBuffer);
            break;
        case 8:
            LoadPalette(sUiPalette, 0x00, 0x20);
            LoadPalette(sStressLevelAndTerrainPalette, 0x10, 0x20);
            LoadPalette(sCollapseScreenPalette, 0x20, 0x20);
            break;
        case 9:
            Mining_DrawRandomTerrain();
            break;
        case 10:
            Mining_InitWindows();
            break;
        case 11:
            InitBuriedItems();
            Mining_LoadSpriteGraphics();
            break;
        case 12:
            BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
            break;
        case 13:
            CreateTask(Task_MiningWaitFadeIn, 0);
            break;
        case 14:
            SetVBlankCallback(Mining_VBlankCB);
            SetMainCallback2(Mining_MainCB);
            return;
    }
    gMain.state++;
}

static void Mining_InitBgs(void)
{
    ResetVramOamAndBgCntRegs();
    ResetAllBgsPos();
    ResetBgsAndClearDma3BusyFlags(FALSE);
    InitBgsFromTemplates(0, sMiningBgTemplates, ARRAY_COUNT(sMiningBgTemplates));
    
    SetBgTilemapBuffer(1, sMiningUiState->bg1TilemapBuffer);
    SetBgTilemapBuffer(2, sMiningUiState->bg2TilemapBuffer);
    SetBgTilemapBuffer(3, sMiningUiState->bg3TilemapBuffer);

    ScheduleBgCopyTilemapToVram(1);
    ScheduleBgCopyTilemapToVram(2);
    ScheduleBgCopyTilemapToVram(3);
}

static void Mining_InitWindows(void)
{
    InitWindows(sWindowTemplates);
    DeactivateAllTextPrinters();
    
    LoadBgTiles(0, sMiningMessageBoxGfx, 0x1C0, 20);
    LoadPalette(sMiningMessageBoxPal, 0xE0, 0x20);

    ScheduleBgCopyTilemapToVram(0);
}

static void InitWallCollapseTilemap(void)
{
    u32 x, y;
    
    for (x = 0; x < 32; x++)
    {
        for (y = 0; y < 32; y++)
            OverwriteTileDataInTilemapBuffer(sMiningUiState->bg1TilemapBuffer, x, y, 0, 2);
    }
}

static s32 Mining_GetRandomRockRange(s32 min, s32 max)
{
    if (min == max)
        return min;

    return (Random() % (max - min)) + min;
}

static bool32 IsAtCornerOfRectangle(u32 row, u32 col, u32 baseRow, u32 baseCol, u32 finalRow, u32 finalCol)
{
    return (col == baseCol && row == baseRow)
        || (col == baseCol && row == finalRow)
        || (col == finalCol && row == baseRow)
        || (col == finalCol && row == finalRow);
}

// Randomly generates a terrain, stores the layering in an array and draw the right tiles, with the help of the layer map, to the screen.
// Use the above function just to draw a tile once.
static void Mining_DrawRandomTerrain(void)
{
    u32 i, totalTimes;
    u32 row1, row2, col1, col2, x, y;
    s32 baseRow; // Rocks can go up to one row over on either top or bottom
    s32 baseCol; // Rocks can go up to one col over on either left or right
    s32 finalRow;
    s32 finalCol;
    
    // Start by placing blank layer 3 rocks
    for (i = 0; i < MINING_WALL_SIZE; i++)
        sMiningUiState->layerMap[i] = TERRAIN_LAYER_2;
    
    // Create patches of lighter dirt areas
    totalTimes = RandomUniform(RNG_MINING_RANDOM_DIRT_TERRAIN, 3, 7);
    
    for (i = 0; i < totalTimes; i++)
    {
        do
        {
            row1 = Random() % (MINING_WALL_HEIGHT + 1);
            row2 = Random() % (MINING_WALL_HEIGHT + 1);
        } while (row1 >= row2);
        
        do
        {
            col1 = Random() % (MINING_WALL_WIDTH + 1);
            col2 = Random() % (MINING_WALL_WIDTH + 1);
        } while (col1 >= col2);
        
        for (; row1 < row2; ++row1)
        {
            u32 j;
            
            for (j = col1; j < col2; ++j)
                sMiningUiState->layerMap[j + row1 * MINING_WALL_WIDTH] = TERRAIN_LAYER_4;
        }
    }
    
    // Create smaller patches of big rocks on top
    /* Always in the shape:
        0 0 0
      0 0 0 0 0
      0 0 0 0 0
      0 0 0 0 0
        0 0 0
    */
    totalTimes = RandomUniform(RNG_MINING_RANDOM_ROCKS_TERRAIN, 2, 6);
    
    for (i = 0; i < totalTimes; i++)
    {
        s32 k, m;
        
        baseRow = Mining_GetRandomRockRange(-4, MINING_WALL_HEIGHT); // Rocks can go up to one row over on either top or bottom
        baseCol = Mining_GetRandomRockRange(-4, MINING_WALL_WIDTH); // Rocks can go up to one col over on either left or right
        
        finalRow = baseRow + 5;
        finalCol = baseCol + 5;
        
        for (k = baseRow; k < finalRow; ++k)
        {
            if (k < 0 || k >= MINING_WALL_HEIGHT)
                continue; // Not legal row

            for (m = baseCol; m < finalCol; ++m)
            {
                if (m < 0 || m >= MINING_WALL_WIDTH)
                    continue; // Not legal column

                if (IsAtCornerOfRectangle(k, m, baseRow, baseCol, baseRow + 4, baseCol + 4))
                    continue; // Leave corner out

                sMiningUiState->layerMap[m + k * MINING_WALL_WIDTH] = TERRAIN_LAYER_0;
            }
        }
    }
    
    // Using 'x', 'y' and 'i' to draw the right layer_tiles from layerMap to the screen.
    // Why 'y = 2'? Because we need to have a distance from the top of the screen, which is 32px -> 2 * 16
    for (i = 0, y = 2; y < MINING_WALL_HEIGHT + 2; y++)
    {
        for (x = 0; x < MINING_WALL_WIDTH && i < MINING_WALL_SIZE; x++, i++)
            Terrain_DrawLayerTileToScreen(sMiningUiState->bg2TilemapBuffer, x, y, sMiningUiState->layerMap[i]);
    }
}

static void OverwriteTileDataInTilemapBuffer(u16 *tilemapBuf, u32 x, u32 y, u32 tile, u32 pal)
{
    tilemapBuf[32 * y + x] = tile | (pal << 12);
}

// Draws a tile layer to the screen.
static void Terrain_DrawLayerTileToScreen(u16 *ptr, u32 x, u32 y, u32 layer)
{
    u32 tileX = x * 2;
    u32 tileY = y * 2;

    switch (layer)
    {
        // layer 0 and 1 - tile: 0
        case TERRAIN_LAYER_0:
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x20, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x21, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x24, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x25, 0x01);
            break;
        case TERRAIN_LAYER_1:
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x19, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x1A, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x1E, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x1F, 0x01);
            break;
        case TERRAIN_LAYER_2:
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x10, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x11, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x15, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x16, 0x01);
            break;
        case TERRAIN_LAYER_3:
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x0C, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x0D, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x12, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x13, 0x01);
            break;
        case TERRAIN_LAYER_4:
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x05, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x06, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x0A, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x0B, 0x01);
            break;
        case TERRAIN_LAYER_5:
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x01, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x02, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x03, 0x01);
            OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x04, 0x01);
            break;
    }
}

static void Terrain_UpdateLayerTileOnScreen(u16 *ptr, s32 ofsX, s32 ofsY)
{
    u32 tileX, tileY;
    u32 index = (sMiningUiState->cursorY - 2 + ofsY) * MINING_WALL_WIDTH + sMiningUiState->cursorX + ofsX; // It needs the `-2` because the cursorY value started at `2`
    
    if (sMiningUiState->layerMap[index] < TERRAIN_LAYER_CLEARED)
    {
        sMiningUiState->layerMap[index]++;
        
        tileX = (sMiningUiState->cursorX + ofsX) * 2;
        tileY = (sMiningUiState->cursorY + ofsY) * 2;

        switch (sMiningUiState->layerMap[index]) // Each case represents one layer on the wall
        {
            case TERRAIN_LAYER_1:
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x19, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x1A, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x1E, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x1F, 0x01);
                break;
            case TERRAIN_LAYER_2:
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x10, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x11, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x15, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x16, 0x01);
                break;
            case TERRAIN_LAYER_3:
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x0C, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x0D, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x12, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x13, 0x01);
                break;
            case TERRAIN_LAYER_4:
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x05, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x06, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x0A, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x0B, 0x01);
                break;
            case TERRAIN_LAYER_5:
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x01, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x02, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x03, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x04, 0x01);
                break;
            case TERRAIN_LAYER_CLEARED:
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX, tileY + 1, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, tileX + 1, tileY + 1, 0x00, 0x01);
                break;
        }
    }
}

static bool32 Terrain_Pickaxe_OverwriteTiles(u16 *ptr, u32 pos)
{
    if (sMiningUiState->itemMap[pos] != ITEM_STATE_TILE_DUG_UP)
    {
        if (sMiningUiState->cursorX != MINING_WALL_BORDER_X_LEFT)
            Terrain_UpdateLayerTileOnScreen(ptr, -1, 0);

        if (sMiningUiState->cursorX != MINING_WALL_BORDER_X_RIGHT)
            Terrain_UpdateLayerTileOnScreen(ptr, 1, 0);

        // We have to add '2' to '7' and '0', because the cursor spawns at Y position 2
        if (sMiningUiState->cursorY != MINING_WALL_BORDER_Y_DOWN)
            Terrain_UpdateLayerTileOnScreen(ptr, 0, 1);

        if (sMiningUiState->cursorY != MINING_WALL_BORDER_Y_UP)
            Terrain_UpdateLayerTileOnScreen(ptr, 0, -1);

        // Center hit
        Terrain_UpdateLayerTileOnScreen(ptr, 0, 0);
        
        if (sMiningUiState->tool == BLUE_BUTTON)
            Terrain_UpdateLayerTileOnScreen(ptr, 0, 0);

        return FALSE;
    }
    return TRUE;
}

static bool32 Terrain_Hammer_OverwriteTiles(u16 *ptr, u32 pos)
{
    bool32 isItemDugUp = Terrain_Pickaxe_OverwriteTiles(ptr, pos);

    if (!isItemDugUp)
    {
        // Corners
        // We have to add '2' to '7' and '0', because the cursor spawns at Y position 2
        if (sMiningUiState->cursorX != MINING_WALL_BORDER_X_RIGHT && sMiningUiState->cursorY != MINING_WALL_BORDER_Y_DOWN)
            Terrain_UpdateLayerTileOnScreen(ptr, 1, 1);

        if (sMiningUiState->cursorX != MINING_WALL_BORDER_X_LEFT && sMiningUiState->cursorY != MINING_WALL_BORDER_Y_DOWN)
            Terrain_UpdateLayerTileOnScreen(ptr, -1, 1);

        if (sMiningUiState->cursorX != MINING_WALL_BORDER_X_RIGHT && sMiningUiState->cursorY != MINING_WALL_BORDER_Y_UP)
            Terrain_UpdateLayerTileOnScreen(ptr, 1, -1);

        if (sMiningUiState->cursorX != MINING_WALL_BORDER_X_LEFT && sMiningUiState->cursorY != MINING_WALL_BORDER_Y_UP)
            Terrain_UpdateLayerTileOnScreen(ptr, -1, -1);

        if (sMiningUiState->layerMap[pos] != TERRAIN_LAYER_CLEARED)
            Terrain_Pickaxe_OverwriteTiles(ptr, pos);
    }
    return isItemDugUp;
}

static void Mining_UpdateTerrain(u32 cursorPos)
{
    sMiningTools[sMiningUiState->tool].terrainClearFunction(sMiningUiState->bg2TilemapBuffer, cursorPos);
}

static void Mining_CreateShakeHitEffectSprites(u32 cursorPos, u32 x, u32 y)
{
    sMiningUiState->shakeHitEffectSpriteId = CreateSprite(sMiningTools[sMiningUiState->tool].hitEffectTemplate, x + 8, y + 8, 0);
    sMiningUiState->shakeHitToolSpriteId = CreateSprite(sMiningTools[sMiningUiState->tool].hitToolTemplate, x + 24, y, 0);
    
    m4aMPlayStop(&gMPlayInfo_SE1);
    m4aMPlayStop(&gMPlayInfo_SE2);

    if (sMiningUiState->layerMap[cursorPos] == TERRAIN_LAYER_CLEARED && sMiningUiState->itemMap[cursorPos] > 4)
        PlayBGM(SE_ICE_STAIRS);
    else
        PlaySE(sMiningTools[sMiningUiState->tool].hitSoundEffect);
}

static bool32 IsStressLevelMax(void)
{
    return sMiningUiState->stressLevelPos == STRESS_LEVEL_POS_MAX;
}

// This is the function that is called to easily update the stress level indicator on the top of the screen.
static void Mining_UpdateStressLevel(void)
{
    u32 stressPosOffset = sMiningUiState->stressLevelPos;
    u16 *ptr = sMiningUiState->bg2TilemapBuffer;

    switch (sMiningUiState->stressLevelCount)
    {
        case 0:
            StressLevel_Draw_0(stressPosOffset, ptr);
            
            if (sMiningUiState->tool == RED_BUTTON)
                sMiningUiState->stressLevelCount++;
            
            sMiningUiState->stressLevelCount++;
            break;
        case 1:
            StressLevel_Draw_1(stressPosOffset, ptr);
            
            if (sMiningUiState->tool == RED_BUTTON)
                sMiningUiState->stressLevelCount++;
            
            sMiningUiState->stressLevelCount++;
            break;
        case 2:
            StressLevel_Draw_2(stressPosOffset, ptr);
            
            if (sMiningUiState->tool == RED_BUTTON)
                sMiningUiState->stressLevelCount++;
            
            sMiningUiState->stressLevelCount++;
            break;
        case 3:
            StressLevel_Draw_3(stressPosOffset, ptr);
            
            if (sMiningUiState->tool == RED_BUTTON)
                sMiningUiState->stressLevelCount++;
            
            sMiningUiState->stressLevelCount++;
            break;
        case 4:
            StressLevel_Draw_4(stressPosOffset, ptr);
            
            if (sMiningUiState->tool == RED_BUTTON)
                sMiningUiState->stressLevelCount++;
            
            sMiningUiState->stressLevelCount++;
            break;
        case 5:
            StressLevel_Draw_5(stressPosOffset, ptr);
            sMiningUiState->stressLevelCount++;
            break;
        case 6:
            StressLevel_Draw_6(stressPosOffset, ptr);
            
            if (sMiningUiState->stressLevelPos == 7)
            {
                OverwriteTileDataInTilemapBuffer(ptr, 18 - stressPosOffset * 3, 1, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 1, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 1, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 2, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 2, 0x00, 0x01);
                OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 3, 0x00, 0x01);
            }
            sMiningUiState->stressLevelCount = 1;
            sMiningUiState->stressLevelPos++;
            break;
    }
    ScheduleBgCopyTilemapToVram(2);
}

static void StressLevel_Draw_0(u32 stressPosOffset, u16 *ptr)
{
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x07, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x08, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x09, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x0E, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x0F, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x14, 0x01);
}

static void StressLevel_Draw_1(u32 stressPosOffset, u16 *ptr)
{
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 0, 0x17, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 0, 0x18, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x1B, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x1C, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x1D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x22, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x23, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x26, 0x01);
}

static void StressLevel_Draw_2(u32 stressPosOffset, u16 *ptr)
{
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 0, 0x27, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 0, 0x28, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 0, 0x29, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 1, 0x2A, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x2B, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x2C, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x2D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 2, 0x2E, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x2F, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x30, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x26, 0x01);
}

static void StressLevel_Draw_3(u32 stressPosOffset, u16 *ptr)
{
    // Clean up 0x27, 0x28 and 0x29 from StressLevel_Draw_2
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 0, 0x00, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 0, 0x00, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 0, 0x00, 0x01);

    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 0, 0x31, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 1, 0x32, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x33, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x34, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x2D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 2, 0x35, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 2, 0x36, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x37, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x30, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x26, 0x01);
}

static void StressLevel_Draw_4(u32 stressPosOffset, u16 *ptr)
{
    // The same clean up as StressLevel_Draw_3 but only used when the hammer is used
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 0, 0x00, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 0, 0x00, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 0, 0x00, 0x01);

    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 0, 0x38, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 1, 0x39, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x3A, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x3B, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x2D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 2, 0x3C, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 2, 0x3D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 2, 0x3E, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x3F, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x30, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 3, 0x40, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 3, 0x41, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 3, 0x42, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x26, 0x01);
}

static void StressLevel_Draw_5(u32 stressPosOffset, u16 *ptr)
{
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 1, 0x43, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x44, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x3B, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x2D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 2, 0x45, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 2, 0x46, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 2, 0x47, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x3F, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x30, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 3, 0x48, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 3, 0x49, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 3, 0x4A, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x26, 0x01);
}

static void StressLevel_Draw_6(u32 stressPosOffset, u16 *ptr)
{
    // Clean up 0x48 and 0x49 from StressLevel_Draw_5
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 3, 0x00, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 3, 0x00, 0x01);

    OverwriteTileDataInTilemapBuffer(ptr, 18 - stressPosOffset * 3, 1, 0x07, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 1, 0x08, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 1, 0x09, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 1, 0x44, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 1, 0x3B, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 1, 0x2D, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 19 - stressPosOffset * 3, 2, 0x0E, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 2, 0x0F, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 2, 0x4B, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 22 - stressPosOffset * 3, 2, 0x3F, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 2, 0x30, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 20 - stressPosOffset * 3, 3, 0x14, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 21 - stressPosOffset * 3, 3, 0x4A, 0x01);
    OverwriteTileDataInTilemapBuffer(ptr, 23 - stressPosOffset * 3, 3, 0x26, 0x01);
}

static void InitBuriedItems(void)
{
    u32 i;
    
    for (i = 0; i < MAX_NUM_BURIED_ITEMS; i++)
    {
        SetBuriedItemId(i, MININGID_NONE);
        SetBuriedItemStatus(i, FALSE);
    }
}

static void SetBuriedItemId(u32 index, u32 miningItemId)
{
    sMiningUiState->buriedItems[index].bagItemId = sMiningItemList[miningItemId].bagItemId;
    sMiningUiState->buriedItems[index].miningItemId = miningItemId;
}

static void SetBuriedItemStatus(u32 index, bool32 isDugUp)
{
    sMiningUiState->buriedItems[index].isDugUp = isDugUp;
}

static bool32 GetBuriedItemStatus(u32 index)
{
    return sMiningUiState->buriedItems[index].isDugUp;
}

static void ClearItemMap(void)
{
    u32 i;
    
    for (i = 0; i < MINING_WALL_SIZE; i++)
        sMiningUiState->itemMap[i] = ITEM_STATE_ID_NONE;
}

static void Mining_LoadSpriteGraphics(void)
{
    u32 i;
    
    LoadCompressedSpriteSheet(&sSpriteSheet_HitEffectHammer);
    LoadCompressedSpriteSheet(&sSpriteSheet_HitEffectPickaxe);
    LoadCompressedSpriteSheet(&sSpriteSheet_HitHammer);
    LoadCompressedSpriteSheet(&sSpriteSheet_HitPickaxe);
    LoadSpritePalette(&sSpritePal_HitEffect);

    LoadCompressedSpriteSheet(&sSpriteSheet_Cursor);
    LoadSpritePalette(&sSpritePal_Cursor);
    
    LoadCompressedSpriteSheet(&sSpriteSheet_Buttons);
    LoadSpritePalette(&sSpritePal_Buttons);

    ClearItemMap();
    
    for (i = 0; i < MAX_NUM_BURIED_ITEMS; i++)
        InitItemIfSelected(i);
    
    InitRandomStones();
    
    CreateSprite(&sSpriteCursor, 0, 0, 0);
    sMiningUiState->cursorX = 0;
    sMiningUiState->cursorY = 2;
    
    sMiningUiState->bRedSpriteId = CreateSprite(&sSpriteButtonRed, 217, 78, 0);
    sMiningUiState->bBlueSpriteId = CreateSprite(&sSpriteButtonBlue, 217, 138, 1);
    sMiningUiState->tool = RED_BUTTON;
}

static void SpriteCB_Cursor(struct Sprite *sprite)
{
    sprite->x = 8 + (sMiningUiState->cursorX * 16);
    sprite->y = 8 + (sMiningUiState->cursorY * 16);
    sprite->invisible = sMiningUiState->isCursorInvisible;
}

static u32 GetRandomMiningItemId(u32 index)
{
#ifndef NDEBUG
    switch (index)
    {
        case 0:
            return MININGID_PLUME_FOSSIL;
        case 1:
            return MININGID_SAIL_FOSSIL;
    }
    return MININGID_REVIVE;
#else
    
    u32 rarity, miningItemId;
    u32 rnd = RandomUniform(RNG_MINING_ITEM_ID, 0, 6);

    if (rnd < 4)
        rarity = RARITY_COMMON;
    else if (rnd < 6)
        rarity = RARITY_UNCOMMON;
    else
        rarity = RARITY_RARE;

    switch (rarity)
    {
        case RARITY_COMMON:
            miningItemId = RandomElement(RNG_MINING_ITEM_RARITY, sItemRarityTable_Common);
            break;
        case RARITY_UNCOMMON:
            miningItemId = RandomElement(RNG_MINING_ITEM_RARITY, sItemRarityTable_Uncommon);
            break;
        case RARITY_RARE:
            miningItemId = RandomElement(RNG_MINING_ITEM_RARITY, sItemRarityTable_Rare);
            break;
    }
    return miningItemId;
#endif
}

static void InitItemIfSelected(u32 index)
{
    if (sMiningUiState->buriedItems[index].isSelected)
    {
        u32 miningItemId = GetRandomMiningItemId(index);
        
        SetBuriedItemId(index, miningItemId);
        DoDrawRandomItem(index + 1, miningItemId);
    }
}

static void SetItemState(u32 posX, u32 posY, u32 x, u32 y, u32 itemStateId)
{
    sMiningUiState->itemMap[posX + x + (posY + y) * MINING_WALL_WIDTH] = itemStateId;
}

static void OverwriteItemMapData(u32 posX, u32 posY, u32 itemStateId, u32 itemId)
{
    u32 x, y;
    
    for (x = 0; x < 4; x++)
    {
        for (y = 0; y < 4; y++)
        {
            if (sSpriteTileTable[itemId][x + y * 4])
                SetItemState(posX, posY, x, y, itemStateId);
        }
    }
}

static u32 MiningUtil_GetLeftValue(u32 itemId)
{
    u32 x, y, left = 0;

    for (x = 0; x < 4; x++)
    {
        for (y = 0; y < 4; y++)
        {
            if (sSpriteTileTable[itemId][x + y * 4])
            {
                left++;
                break;
            }
        }
    }
    return left - 1;
}

static u32 MiningUtil_GetTopValue(u32 itemId)
{
    u32 x, y, top = 0;

    for (y = 0; y < 4; y++)
    {
        for (x = 0; x < 4; x++)
        {
            if (sSpriteTileTable[itemId][x + y * 4])
            {
                top++;
                break;
            }
        }
    }
    return top - 1;
}

static u32 MiningUtil_GetTotalTileAmount(u32 itemId)
{
    u32 i, result = 0;

    for (i = 0; i < 16; i++)
    {
        if (sSpriteTileTable[itemId][i])
            result++;
    }
    
    if (result == 0)
        result++;

    return result;
}

static bool32 CheckIfItemCanBePlaced(u32 itemId, u32 posX, u32 posY, u32 xBorder, u32 yBorder)
{
    if (posX + MiningUtil_GetLeftValue(itemId) > xBorder || posY + MiningUtil_GetTopValue(itemId) > yBorder)
        return FALSE; // If it cannot be placed, return FALSE, that means that item placement should regenerate

    return TRUE;
}

static void DoDrawRandomItem(u32 itemStateId, u32 itemId)
{
    u32 x, y, xMax, yMax, xMin, yMin;
    u32 paletteTag;
    u32 validX[24] = {0};
    u32 validY[24] = {0};
    u32 numValid = 0;

    switch (itemStateId)
    {
        default:
        case ITEM_STATE_ID_1:
            xMin = MINING_ZONE_1_X_LEFT_BOUNDARY;
            xMax = MINING_ZONE_1_X_RIGHT_BOUNDARY;
            yMin = MINING_ZONE_1_Y_UP_BOUNDARY;
            yMax = MINING_ZONE_1_Y_DOWN_BOUNDARY;
            paletteTag = MINING_TAG_PAL_ITEM1;
            break;
        case ITEM_STATE_ID_2:
            xMin = MINING_ZONE_2_X_LEFT_BOUNDARY;
            xMax = MINING_ZONE_2_X_RIGHT_BOUNDARY;
            yMin = MINING_ZONE_2_Y_UP_BOUNDARY;
            yMax = MINING_ZONE_2_Y_DOWN_BOUNDARY;
            paletteTag = MINING_TAG_PAL_ITEM2;
            break;
        case ITEM_STATE_ID_3:
            xMin = MINING_ZONE_3_X_LEFT_BOUNDARY;
            xMax = MINING_ZONE_3_X_RIGHT_BOUNDARY;
            yMin = MINING_ZONE_3_Y_UP_BOUNDARY;
            yMax = MINING_ZONE_3_Y_DOWN_BOUNDARY;
            paletteTag = MINING_TAG_PAL_ITEM3;
            break;
        case ITEM_STATE_ID_4:
            xMin = MINING_ZONE_4_X_LEFT_BOUNDARY;
            xMax = MINING_ZONE_4_X_RIGHT_BOUNDARY;
            yMin = MINING_ZONE_4_Y_UP_BOUNDARY;
            yMax = MINING_ZONE_4_Y_DOWN_BOUNDARY;
            paletteTag = MINING_TAG_PAL_ITEM4;
            break;
    }

    for (y = yMin; y <= yMax; y++)
    {
        for (x = xMin; x <= xMax; x++)
        {
            u32 pick;
            
            if (CheckIfItemCanBePlaced(itemId, x, y, xMax, yMax))
            {
                validX[numValid] = x;
                validY[numValid] = y;
                numValid++;
            }

            if (numValid == 0)
                return; // safety, shouldnt happen anyway

            pick = Random() % numValid;

            DrawItemSprite(validX[pick], validY[pick], itemId, paletteTag, itemStateId - 1);
            OverwriteItemMapData(validX[pick], validY[pick], itemStateId, itemId); // For the collection logic, overwrite the item map data
            return;
        }
    }
}

static u32 CreateMiningItemSpriteInternal(const u32 *gfxData, const u16 *palData, u32 tileTag, u32 paletteTag, u32 x, u32 y)
{
    struct CompressedSpriteSheet sheet;
    struct SpritePalette palette;
    struct SpriteTemplate spriteTemplate;
    
    sheet.data = gfxData;
    sheet.size = 2048;
    sheet.tag = tileTag;
    LoadCompressedSpriteSheet(&sheet);
    
    palette.data = palData;
    palette.tag = paletteTag;
    LoadSpritePalette(&palette);
    
    spriteTemplate = sSpriteTemplate_MiningItemAndStone;
    spriteTemplate.tileTag = tileTag;
    spriteTemplate.paletteTag = paletteTag;
    return CreateSprite(&spriteTemplate, x, y, 3);
}

static void CreateMiningStoneSprite(u32 itemId, u32 x, u32 y)
{
    u32 tag = sMiningStoneTable[itemId - 1].tag;
    CreateMiningItemSpriteInternal(sMiningStoneTable[itemId - 1].gfxData, sStonePal, tag, tag, x, y);
}

static u32 CreateMiningItemSprite(u32 itemId, u32 x, u32 y, u32 paletteTag)
{
    return CreateMiningItemSpriteInternal(sMiningItemList[itemId].gfxData, sMiningItemList[itemId].paldata, sMiningItemList[itemId].tag, paletteTag, x, y);
}

static void DrawItemSprite(u32 x, u32 y, u32 itemId, u32 itemNumPalTag, u32 itemStateId)
{
    u32 posX = (x * 16) + 32;
    u32 posY = (y * 16) + 64;
    
    if (itemId <= MINING_COUNT_ID_STONE) // Create stone sprite
        CreateMiningStoneSprite(itemId, posX, posY);
    else // Create item sprite
        sMiningUiState->buriedItems[itemStateId].spriteId = CreateMiningItemSprite(itemId, posX, posY, itemNumPalTag);
}

static void MoveItemSprites(s32 dx, s32 dy)
{
    if (!sMiningUiState->toggleShakeDuringAnimation)
    {
        u32 i;
        
        for (i = 0; i < MAX_SPRITES; i++)
        {
            gSprites[i].x += dx;
            gSprites[i].y += dy;
        }
    }
}

static bool32 CanStoneBePlacedAtXY(u32 itemId, u32 x, u32 y)
{
    u32 dx, dy;
    u32 height = MiningUtil_GetTopValue(itemId) + 1;
    u32 width = MiningUtil_GetLeftValue(itemId) + 1;

    if (x + width > MINING_WALL_WIDTH)
        return FALSE;

    if (y + height > MINING_WALL_HEIGHT)
        return FALSE;

    for (dx = 0; dx < width; dx++)
    {
        for (dy = 0; dy < height; dy++)
        {
            if (sMiningUiState->itemMap[x + dx + (y + dy) * MINING_WALL_WIDTH] != ITEM_STATE_ID_NONE)
                return FALSE;
        }
    }
    return TRUE;
}

static bool32 DoesStoneFitInItemMap(u32 itemId)
{
    u32 coordX, coordY;

    for (coordX = 0; coordX < MINING_WALL_WIDTH; coordX++)
    {
        for (coordY = 0; coordY < MINING_WALL_HEIGHT; coordY++)
        {
            if (CanStoneBePlacedAtXY(itemId, coordX, coordY))
                return TRUE;
        }
    }
    return FALSE;
}

static void InitRandomStones(void)
{
#ifndef NDEBUG
    u32 i;
    
    for (i = 0; i < MAX_NUM_BURIED_STONES; i++)
        DoDrawRandomStone(MININGID_STONE_MUSHROOM1 + i);
    
#else
    u32 i, stone;
    
    for (i = 0; i < MAX_NUM_BURIED_STONES; i++)
    {
        do
        {
            stone = RandomUniform(RNG_MINING_STONE_ID, MININGID_STONE_1X4, MINING_COUNT_ID_STONE);
        } while (!DoesStoneFitInItemMap(stone));
        
        DoDrawRandomStone(stone);
    }
#endif
}

static void DoDrawRandomStone(u32 itemId)
{
    u32 x, y;
    
    do
    {
        x = Random() % MINING_WALL_WIDTH;
        y = Random() % MINING_WALL_HEIGHT;
    } while (!CanStoneBePlacedAtXY(itemId, x, y));

    DrawItemSprite(x, y, itemId, MINING_TAG_DUMMY, ITEM_STATE_ID_NONE); // We use ITEM_STATE_ID_NONE because here, a stone is guaranteed
    OverwriteItemMapData(x, y, ITEM_STATE_ID_STONE, itemId);
}

static void HandleItemState(u32 itemId)
{
    struct BuriedItem *item = &sMiningUiState->buriedItems[itemId];
    u32 i, tileCount = MiningUtil_GetTotalTileAmount(item->miningItemId);

    if (item->isSelected && item->buriedItemTileCount < tileCount)
    {
        for (i = 0; i < MINING_WALL_SIZE; i++)
        {
            if (sMiningUiState->itemMap[i] != itemId + 1 || sMiningUiState->layerMap[i] != TERRAIN_LAYER_CLEARED)
                continue;

            sMiningUiState->itemMap[i] = ITEM_STATE_TILE_DUG_UP;
            item->buriedItemTileCount++;
        }
    }
    else if (item->buriedItemTileCount == tileCount)
    {
        BeginNormalPaletteFade(Bit(gSprites[item->spriteId].oam.paletteNum + 16), 2, 16, 0, RGB_WHITE);
        item->buriedItemTileCount = tileCount + 1;
        SetBuriedItemStatus(itemId, TRUE);
        PlaySE(SE_CARD_OPEN);
    }
}

static void Mining_CheckItemFound(void)
{
    u32 i;
    
    for (i = 0; i < MAX_NUM_BURIED_ITEMS; i++)
        HandleItemState(i);

    for (i = 0; i < MINING_WALL_SIZE; i++)
    {
        if (sMiningUiState->itemMap[i] == ITEM_STATE_ID_STONE && sMiningUiState->layerMap[i] == TERRAIN_LAYER_CLEARED)
            sMiningUiState->itemMap[i] = ITEM_STATE_TILE_DUG_UP;
    }
}

static u32 GetBuriedBagItemId(u32 index)
{
    return sMiningUiState->buriedItems[index].bagItemId;
}

static u32 GetTotalNumberOfBuriedItems(void)
{
    u32 i, count = 0;

    for (i = 0; i < MAX_NUM_BURIED_ITEMS; i++)
    {
        if (GetBuriedBagItemId(i) != ITEM_NONE)
            count++;
    }
    return count;
}

static u32 GetNumberOfFoundItems(void)
{
    u32 i, count = 0;

    for (i = 0; i < MAX_NUM_BURIED_ITEMS; i++)
    {
        if (GetBuriedItemStatus(i))
            count++;
    }
    return count;
}

static bool32 AreAllItemsFound(void)
{
    return (GetTotalNumberOfBuriedItems() == GetNumberOfFoundItems());
}

static void Task_MiningFadeAndExitMenu(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(sMiningUiState->exitCallback);
        Mining_FreeResources();
        DestroyTask(taskId);
    }
}

static void Task_MiningWaitFadeIn(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        ConvertIntToDecimalStringN(gStringVar1, GetTotalNumberOfBuriedItems(), STR_CONV_MODE_LEFT_ALIGN, 2);
        PrintMessage(COMPOUND_STRING("Something pinged in the wall!\n{STR_VAR_1} confirmed!"));
        
        gTasks[taskId].func = Task_WaitButtonPressOpening;
    }
}

static void Task_WaitButtonPressOpening(u32 taskId)
{
    if (!Mining_IsTextPrinterActive(TRUE))
        gTasks[taskId].func = Task_MiningMainInput;
}

static void Task_MiningMainInput(u32 taskId)
{
    if (JOY_NEW(A_BUTTON) && !sMiningUiState->shouldShake)
    {
        u32 cursorPos = sMiningUiState->cursorX + (sMiningUiState->cursorY - 2) * MINING_WALL_WIDTH;
        
        Mining_UpdateTerrain(cursorPos);
        Mining_CreateShakeHitEffectSprites(cursorPos, sMiningUiState->cursorX * 16, sMiningUiState->cursorY * 16);
        Mining_UpdateStressLevel();
        
        sMiningUiState->shouldShake = TRUE;
        CreateTask(Task_MiningUi_Shake, 0);
    }
    else if (JOY_REPT(DPAD_LEFT) && sMiningUiState->cursorX > MINING_WALL_BORDER_X_LEFT)
        sMiningUiState->cursorX -= 1;
    else if (JOY_REPT(DPAD_RIGHT) && sMiningUiState->cursorX < MINING_WALL_BORDER_X_RIGHT)
        sMiningUiState->cursorX += 1;
    else if (JOY_REPT(DPAD_UP) && sMiningUiState->cursorY > MINING_WALL_BORDER_Y_UP)
        sMiningUiState->cursorY -= 1;
    else if (JOY_REPT(DPAD_DOWN) && sMiningUiState->cursorY < MINING_WALL_BORDER_Y_DOWN)
        sMiningUiState->cursorY += 1;
    else if (JOY_REPT(L_BUTTON | R_BUTTON))
    {
        PlaySE(SE_ROTATING_GATE);
        
        StartSpriteAnim(&gSprites[sMiningUiState->bRedSpriteId], sMiningUiState->tool);
        StartSpriteAnim(&gSprites[sMiningUiState->bBlueSpriteId], sMiningUiState->tool);
        
        sMiningUiState->tool ^= 1;
    }

#ifdef NDEBUG
    if (AreAllItemsFound())
        EndMining(taskId);

    if (IsStressLevelMax())
    {
        PlaySE(SE_M_EARTHQUAKE);
        EndMining(taskId);
    }
#endif
}

static void EndMining(u32 taskId)
{
    sMiningUiState->isCursorInvisible = TRUE;
    
    if (IsStressLevelMax())
        sMiningUiState->shakeDuration = 6;
    else
        PrintMessage(COMPOUND_STRING("Everything was dug up!"));
    
    gTasks[taskId].func = Task_EndMining_GiveItems;
}

static void Task_EndMining_GiveItems(u32 taskId)
{
    if (!Mining_IsTextPrinterActive(FALSE))
    {
        while (sMiningUiState->miningEndItemIndex < MAX_NUM_BURIED_ITEMS)
        {
            u32 index = sMiningUiState->miningEndItemIndex++;
            u32 itemId = GetBuriedBagItemId(index);
            
            if (itemId && GetBuriedItemStatus(index))
            {
                CopyItemName(itemId, gStringVar1);
                PrintMessage(COMPOUND_STRING("{STR_VAR_1}\nwas obtained!"));
                
                if (!AddBagItem(itemId, 1))
                    gTasks[taskId].func = Task_EndMining_GiveItems_PrintBagFull;
                
                return;
            }
        }
        PlaySE(SE_PC_OFF);
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 16, RGB_BLACK);
        gTasks[taskId].func = Task_MiningFadeAndExitMenu;
    }
}

static void Task_EndMining_GiveItems_PrintBagFull(u32 taskId)
{
    if (!Mining_IsTextPrinterActive(FALSE))
    {
        PrintMessage(COMPOUND_STRING("Too bad!\nYour Bag is full!"));
        gTasks[taskId].func = Task_EndMining_GiveItems;
    }
}

static void Task_MiningUi_Shake(u32 taskId)
{
    switch (sMiningUiState->shakeStepCounter)
    {
        case 0: // Left 1 - Down 1
            sMiningUiState->isCursorInvisible = TRUE;
            
            if (!IsStressLevelMax() && !RandomPercentage(RNG_MINING_SCREEN_SHAKE, 80)) // 20 % chance of not shaking the screen
                sMiningUiState->toggleShakeDuringAnimation = TRUE;
            
            MoveItemSprites(-1, 1);
            
            sMiningUiState->shakeStepCounter++;
            break;
        case 1:
            if (!sMiningUiState->toggleShakeDuringAnimation)
            {
                SetGpuReg(REG_OFFSET_BG3HOFS, 1);
                SetGpuReg(REG_OFFSET_BG2HOFS, 1);
                SetGpuReg(REG_OFFSET_BG3VOFS, -1);
                SetGpuReg(REG_OFFSET_BG2VOFS, -1);
            }
            sMiningUiState->shakeStepCounter++;
            break;
        case 3: // Right 2 - Up 2
            MoveItemSprites(3, -3);
            gSprites[sMiningUiState->shakeHitEffectSpriteId].invisible = TRUE;
            gSprites[sMiningUiState->shakeHitToolSpriteId].invisible = TRUE;
            sMiningUiState->shakeStepCounter++;
            break;
        case 4:
            if (!sMiningUiState->toggleShakeDuringAnimation)
            {
                SetGpuReg(REG_OFFSET_BG3HOFS, -2);
                SetGpuReg(REG_OFFSET_BG2HOFS, -2);
                SetGpuReg(REG_OFFSET_BG3VOFS, 2);
                SetGpuReg(REG_OFFSET_BG2VOFS, 2);
            }
            sMiningUiState->shakeStepCounter++;
            break;
        case 6: // Down 2
            MoveItemSprites(-2, 4);
            
            if (!IsStressLevelMax())
            {
                gSprites[sMiningUiState->shakeHitEffectSpriteId].invisible = FALSE;
                gSprites[sMiningUiState->shakeHitToolSpriteId].invisible = FALSE;
            }
            sMiningUiState->shakeStepCounter++;
            break;
        case 7:
            if (!sMiningUiState->toggleShakeDuringAnimation)
            {
                SetGpuReg(REG_OFFSET_BG3VOFS, -2);
                SetGpuReg(REG_OFFSET_BG2VOFS, -2);
                SetGpuReg(REG_OFFSET_BG3HOFS, 0);
                SetGpuReg(REG_OFFSET_BG2HOFS, 0);
            }
            sMiningUiState->shakeStepCounter++;
            break;
        case 9: // Left 2 - Up 2
            MoveItemSprites(-2, -4);
            gSprites[sMiningUiState->shakeHitEffectSpriteId].invisible = TRUE;
            sMiningUiState->shakeStepCounter++;
            break;
        case 10:
            if (!sMiningUiState->toggleShakeDuringAnimation)
            {
                SetGpuReg(REG_OFFSET_BG2HOFS, 2);
                SetGpuReg(REG_OFFSET_BG3HOFS, 2);
                SetGpuReg(REG_OFFSET_BG3VOFS, 2);
                SetGpuReg(REG_OFFSET_BG2VOFS, 2);
            }
            sMiningUiState->shakeStepCounter++;
            break;
        case 12: // Right 1 - Down 1
            MoveItemSprites(3, 3);
            
            if (!IsStressLevelMax())
                gSprites[sMiningUiState->shakeHitEffectSpriteId].invisible = FALSE;
            
            gSprites[sMiningUiState->shakeHitToolSpriteId].x += 7;
            StartSpriteAnim(&gSprites[sMiningUiState->shakeHitToolSpriteId], 1);
            
            sMiningUiState->shakeStepCounter++;
            break;
        case 13:
            if (!sMiningUiState->toggleShakeDuringAnimation)
            {
                SetGpuReg(REG_OFFSET_BG3HOFS, -1);
                SetGpuReg(REG_OFFSET_BG2HOFS, -1);
                SetGpuReg(REG_OFFSET_BG3VOFS, -1);
                SetGpuReg(REG_OFFSET_BG2VOFS, -1);
            }
            sMiningUiState->shakeStepCounter++;
            break;
        case 15:
            MoveItemSprites(-1, -1);
            sMiningUiState->shakeStepCounter++;
            break;
        case 16:
            SetGpuReg(REG_OFFSET_BG3VOFS, 0);
            SetGpuReg(REG_OFFSET_BG3HOFS, 0);
            SetGpuReg(REG_OFFSET_BG2HOFS, 0);
            SetGpuReg(REG_OFFSET_BG2VOFS, 0);
            
            DestroySprite(&gSprites[sMiningUiState->shakeHitToolSpriteId]);
            DestroySprite(&gSprites[sMiningUiState->shakeHitEffectSpriteId]);
            
            sMiningUiState->shakeStepCounter = 0;
            sMiningUiState->toggleShakeDuringAnimation = FALSE;
            
            if (sMiningUiState->shakeDuration > 0)
                sMiningUiState->shakeDuration--;
            else
            {
#ifndef NDEBUG
                sMiningUiState->isCursorInvisible = FALSE;
#else    
                if (IsStressLevelMax())
                    WallCollapseAnimation();
                else
                    sMiningUiState->isCursorInvisible = FALSE;
#endif
                sMiningUiState->shouldShake = FALSE;
                
                DestroyTask(taskId);
            }
            break;
        default:
            sMiningUiState->shakeStepCounter++;
            break;
    }
}

static void WallCollapseAnimation(void)
{
    ShowBg(1);
    sMiningUiState->delayCounter = 0;
    sMiningUiState->isCollapseAnimActive = TRUE;
    CreateTask(Task_WallCollapseDelay, 0);
}

static void Task_WallCollapseDelay(u32 taskId)
{
    if (sMiningUiState->delayCounter >= 40)
    {
        sMiningUiState->isCollapseAnimActive = FALSE;
        PrintMessage(COMPOUND_STRING("The wall collapsed!"));
        DestroyTask(taskId);
    }
    else
    {
        if (sMiningUiState->delayCounter % 2 == 0)
        {
            u32 i;
            
            for (i = 0; i < 30; i++)
                OverwriteTileDataInTilemapBuffer(sMiningUiState->bg1TilemapBuffer, i, sMiningUiState->delayCounter / 2, 1, 2);
            
            ScheduleBgCopyTilemapToVram(1);
        }
        sMiningUiState->delayCounter++;
    }
}

static void PrintMessage(const u8 *string)
{
    DrawDialogFrameWithCustomTileAndPalette(0, FALSE, 20, 14);

    FillWindowPixelBuffer(0, PIXEL_FILL(1));
    
    StringExpandPlaceholders(gStringVar4, string);
    AddTextPrinterForMessage(TRUE);

    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_BOTH);
}

static bool32 Mining_IsTextPrinterActive(bool32 clearWindow)
{
    if (!RunTextPrinters_CheckPrinter0Active())
    {
        if (JOY_NEW(A_BUTTON) && !sMiningUiState->isCollapseAnimActive && !sMiningUiState->shouldShake)
        {
            PlaySE(SE_SELECT);
            
            if (clearWindow)
                ClearDialogWindowAndFrame(0, TRUE);
            
            return FALSE;
        }
    }
    return TRUE;
}
