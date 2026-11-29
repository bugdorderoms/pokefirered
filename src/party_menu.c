#include "global.h"
#include "gflib.h"
#include "battle.h"
#include "battle_anim.h"
#include "battle_controllers.h"
#include "battle_gfx_sfx_util.h"
#include "battle_interface.h"
#include "battle_message.h"
#include "berry_pouch.h"
#include "data.h"
#include "decompress.h"
#include "dns.h"
#include "script_menu.h"
#include "easy_chat.h"
#include "util.h"
#include "event_data.h"
#include "evolution_scene.h"
#include "field_specials.h"
#include "field_effect.h"
#include "field_player_avatar.h"
#include "field_fadetransition.h"
#include "field_weather.h"
#include "fieldmap.h"
#include "fldeff.h"
#include "form_change.h"
#include "graphics.h"
#include "item.h"
#include "item_menu.h"
#include "item_menu_icons.h"
#include "item_use.h"
#include "link.h"
#include "evolution.h"
#include "link_rfu.h"
#include "load_save.h"
#include "mail.h"
#include "mail_data.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "new_menu_helpers.h"
#include "naming_screen.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "party_menu.h"
#include "player_pc.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "pokemon_jump.h"
#include "pokemon_special_anim.h"
#include "pokemon_summary_screen.h"
#include "region_map.h"
#include "reshow_battle_screen.h"
#include "ride_pager.h"
#include "scanline_effect.h"
#include "script.h"
#include "learn_move.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "teachy_tv.h"
#include "text_window.h"
#include "tm_case.h"
#include "trade.h"
#include "union_room.h"
#include "constants/battle.h"
#include "constants/easy_chat.h"
#include "constants/field_effects.h"
#include "constants/form_change.h"
#include "constants/hold_effects.h"
#include "constants/item_effects.h"
#include "constants/items.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/menu.h"
#include "constants/pokemon.h"
#include "constants/poke_ride.h"
#include "constants/songs.h"
#include "constants/sound.h"

enum
{
    TAG_STATUS_ICONS = 1200,
    TAG_POKEBALL_ICON,
    TAG_POKEBALL_ICON_SMALL = TAG_POKEBALL_ICON + POKE_BALL_ITEMS_END,
    TAG_POKEBALL_ICON_PAL_0,
    TAG_POKEBALL_ICON_PAL_1,
    TAG_POKEBALL_ICON_PAL_2,
    TAG_POKEBALL_ICON_PAL_3
};

#define PARTY_PAL_SELECTED     Bit(0)
#define PARTY_PAL_FAINTED      Bit(1)
#define PARTY_PAL_TO_SWITCH    Bit(2)
#define PARTY_PAL_MULTI_ALT    Bit(3)
#define PARTY_PAL_SWITCHING    Bit(4)
#define PARTY_PAL_TO_SOFTBOIL  Bit(5)
#define PARTY_PAL_NO_MON       Bit(6)

#define MENU_DIR_DOWN     1
#define MENU_DIR_UP      -1
#define MENU_DIR_RIGHT    2
#define MENU_DIR_LEFT    -2

enum
{
    CAN_LEARN_MOVE,
    CANNOT_LEARN_MOVE,
    ALREADY_KNOWS_MOVE,
    CANNOT_LEARN_MOVE_IS_EGG
};

struct PartyMenuBoxInfoRects
{
    void (*blitFunc)(u32 windowId, u8 x, u8 y, u8 width, u8 height, bool32 isEgg);
    u8 dimensions[24];
    u8 descTextLeft;
    u8 descTextTop;
    u8 descTextWidth;
    u8 descTextHeight;
};

struct PartyMenuInternal
{
    TaskFunc task;
    MainCallback exitCallback;
    u32 chooseHalf:1;
    u32 lastSelectedSlot:3;  // Used to return to same slot when going left/right bewtween columns
    u32 spriteIdConfirmPokeball:7;
    u32 spriteIdCancelPokeball:7;
    u32 messageId:14;
    u8 windowId[3];
    u8 actions[10];
    u8 numActions;
    u16 palBuffer[BG_PLTT_SIZE / sizeof(u16)];
    s16 data[16];
};

struct PartyMenuBox
{
    const struct PartyMenuBoxInfoRects *infoRects;
    const u8 *spriteCoords;
    u8 windowId;
    u8 monSpriteId;
    u8 itemSpriteId;
    u8 pokeballSpriteId;
    u8 statusSpriteId;
};

struct ItemUseData
{
    u16 stringToPrintId;
    u8 specialStringCopyId;
    bool8 messagePrinted:1;
    bool8 dataCopied:1;
    u8 unused:6;
    u32 stringCopyData;
};

struct MedicineItemData
{
    void (*savedItemUseCB)(u32, TaskFunc);
    s16 oldHP;
    u16 newHP;
    u8 initialLevel;
    u8 finalLevel;
    u16 stringData;
    u8 healStatusId;
};

struct FormChangeMove
{
    u16 species;
    u16 moveToLearn;
    u16 replaceMove1;
    u16 replaceMove2;
};

static void BlitBitmapToPartyWindow_LeftColumn(u32 windowId, u8 x, u8 y, u8 width, u8 height, bool32 isEgg);
static void BlitBitmapToPartyWindow_RightColumn(u32 windowId, u8 x, u8 y, u8 width, u8 height, bool32 isEgg);
static void CursorCB_Summary(u32 taskId);
static void CursorCB_Nickname(u32 taskId);
static void CursorCB_Moves(u32 taskId);
static void CursorCB_RelearnMove(u32 taskId);
static void CursorCB_DeleteMove(u32 taskId);
static void CursorCB_Switch(u32 taskId);
static void CursorCB_Cancel1(u32 taskId);
static void CursorCB_Item(u32 taskId);
static void CursorCB_Give(u32 taskId);
static void CursorCB_TakeItem(u32 taskId);
static void CursorCB_MoveItem(u32 taskId);
static void CursorCB_Mail(u32 taskId);
static void CursorCB_Read(u32 taskId);
static void CursorCB_TakeMail(u32 taskId);
static void CursorCB_Cancel2(u32 taskId);
static void CursorCB_SendMon(u32 taskId);
static void CursorCB_Enter(u32 taskId);
static void CursorCB_NoEntry(u32 taskId);
static void CursorCB_Store(u32 taskId);
static void CursorCB_Register(u32 taskId);
static void CursorCB_Trade1(u32 taskId);
static void CursorCB_FieldMove(u32 taskId);
static bool32 SetUpFieldMove_Waterfall(void);
static void CB2_InitPartyMenu(void);
static void ResetPartyMenu(void);
static bool32 ShowPartyMenu(void);
static void SetPartyMonsAllowedInMinigame(void);
static void ExitPartyMenu(void);
static bool32 CreatePartyMonSpritesLoop(void);
static bool32 AllocPartyMenuBg(void);
static bool32 AllocPartyMenuBgGfx(void);
static void InitPartyMenuWindows(u32 layout);
static void InitPartyMenuBoxes(u32 layout);
static void LoadPartyMenuPokeballGfx(void);
static bool32 RenderPartyMenuBoxes(void);
static void CreateCancelConfirmPokeballSprites(void);
static void CreateCancelConfirmWindows(bool32 chooseHalf);
static void Task_ExitPartyMenu(u32 taskId);
static void FreePartyPointers(void);
static void PartyPaletteBufferCopy(u32 offset);
static u16 *GetPartyMenuPalBufferPtr(u32 paletteId);
static void DisplayPartyPokemonDataForMultiBattle(u32 slot);
static void DisplayPartyPokemonDataForChooseHalf(u32 slot);
static bool32 IsCapeBrinkTutorMove(u32 move);
static bool32 DisplayPartyPokemonDataForTeachMoveOrEvolutionItem(u32 slot);
static void DisplayPartyPokemonData(u32 slot);
static void DisplayPartyPokemonDataForWirelessMinigame(u32 slot);
static void LoadPartyBoxPalette(struct PartyMenuBox *menuBox, u32 palFlags);
static void DrawEmptySlot(u32 windowId);
static void DisplayPartyPokemonNickname(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c);
static void DisplayPartyPokemonLevelCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c);
static void DisplayPartyPokemonGenderBlitFunc(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c);
static void DisplayPartyPokemonHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c);
static void DisplayPartyPokemonMaxHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c);
static void DisplayPartyPokemonHPBarCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonDescriptionText(u32 stringId, struct PartyMenuBox *menuBox, u32 c);
static bool32 GetBattleEntryEligibility(struct Pokemon *mon);
static void DisplayPartyPokemonDataToTeachMove(u32 slot, u32 move, bool32 isTM);
static u32 CanMonLearnTMOrMoveTutor(struct Pokemon *mon, u32 move, bool32 isTM);
static void DisplayPartyPokemonBarDetail(u32 windowId, u32 fontId, const u8 *str, u32 color, const u8 *align);
static void DisplayPartyPokemonLevel(u32 level, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonGender(u32 gender, u32 species, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonHP(u32 hp, u32 maxHp, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonMaxHP(u32 maxhp, struct PartyMenuBox *menuBox);
static void DisplayPartyPokemonHPBar(u32 hp, u32 maxhp, struct PartyMenuBox *menuBox);
static void CreatePartyMonIconSpriteParameterized(u32 species, struct PartyMenuBox *menuBox, u32 priority);
static void CreatePartyMonHeldItemSpriteParameterized(u32 slot, u32 species, u32 item, struct PartyMenuBox *menuBox);
static void CreatePartyMonPokeballSpriteParameterized(u32 species, u32 pokeball, struct PartyMenuBox *menuBox);
static void CreatePartyMonStatusSpriteParameterized(u32 species, u32 status, struct PartyMenuBox *menuBox);
static void CreatePartyMonIconSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 slot);
static void CreatePartyMonHeldItemSprite(u32 slot, struct Pokemon *mon, struct PartyMenuBox *menuBox);
static void CreatePartyMonPokeballSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox);
static void CreatePartyMonStatusSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox);
static void CreateCancelConfirmPokeballSprites(void);
static void DrawCancelConfirmButtons(void);
static u32 GetPartyBoxPaletteFlags(u32 slot, u32 animNum);
static void AnimateSelectedPartyIcon(u32 spriteId, u32 animNum);
static void Task_ClosePartyMenuAndSetCB2(u32 taskId);
static void UpdatePartyToFieldOrder(void);
static s8 *GetCurrentPartySlotPtr(void);
static u16 PartyMenuButtonHandler(s8 *slotPtr);
static void HandleChooseMonSelection(u32 taskId, s8 *slotPtr);
static void HandleChooseMonCancel(u32 taskId, s8 *slotPtr);
static void TryTutorSelectedMon(u32 taskId);
static void TryGiveMailToSelectedMon(u32 taskId);
static void SwitchSelectedMons(u32 taskId);
static void TryEnterMonForMinigame(u32 taskId, u32 slot);
static void TryGiveItemOrMailToSelectedMon(u32 taskId);
static void PartyMenuRemoveWindow(u8 *ptr);
static bool32 IsMonAllowedInMinigame(u32 slot);
static void CB2_SetUpExitToBattleScreen(void);
static void Task_ClosePartyMenuAfterText(u32 taskId);
static void FinishTwoMonAction(u32 taskId);
static void CancelParticipationPrompt(u32 taskId);
static void DisplayCancelChooseMonYesNo(u32 taskId);
static void Task_CancelChooseMonYesNo(u32 taskId);
static void Task_HandleCancelChooseMonYesNoInput(u32 taskId);
static void Task_ReturnToChooseMonAfterText(u32 taskId);
static void UpdateCurrentPartySelection(s8 *slotPtr, s8 movementDir);
static void UpdatePartySelectionSingleLayout(s8 *slotPtr, s8 movementDir);
static void UpdatePartySelectionDoubleLayout(s8 *slotPtr, s8 movementDir);
static void Task_PrintAndWaitForText(u32 taskId);
static void Task_CancelParticipationYesNo(u32 taskId);
static void Task_HandleCancelParticipationYesNoInput(u32 taskId);
static void Task_TryCreateSelectionWindow(u32 taskId);
static void CreateSelectionWindow(void);
static void UpdatePartyMonHPBar(u32 spriteId, struct Pokemon *mon);
static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite);
static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite);
static void SpriteCB_HeldItem(struct Sprite *sprite);
static void DestroyPartyMonHeldItemSprite(u32 slot, struct PartyMenuBox *menuBox);
static void UpdatePartyMonIconSpecies(struct PartyMenuBox *menuBox, u32 species);
static void UpdatePartyPokemonAilmentGfxAndLevelCheck(struct Pokemon *mon, u32 slot);
static void SetPartyMonAilmentGfx(struct Pokemon *mon, struct PartyMenuBox *menuBox);
static void UpdatePartyMonAilmentGfx(u32 status, struct PartyMenuBox *menuBox);
static void SetPartyMonFieldSelectionActions(struct Pokemon *mons, u32 slotId);
static void Task_HandleSelectionMenuInput(u32 taskId);
static void UpdatePartyToBattleOrder(void);
static void SetPartyIdAtBattleSlot(u32 slot, u32 setVal);
static void SlidePartyMenuBoxOneStep(u32 taskId);
static void Task_SlideSelectedSlotsOffscreen(u32 taskId);
static void SwitchPartyMon(void);
static u32 GetMonAilment(struct Pokemon *mon);
static u32 GetPartyLayoutFromBattleType(void);
static void Task_SlideSelectedSlotsOnscreen(u32 taskId);
static void CB2_WriteMailToGiveMon(void);
static void Task_SwitchHoldItemsPrompt(u32 taskId);
static void Task_UpdateHeldItemSprite(u32 taskId);
static void Task_UpdateHeldItemSpritesAfterMoveItems(u32 taskId);
static void Task_HandleSwitchItemsYesNoInput(u32 taskId);
static void Task_SwitchItemsYesNo(u32 taskId);
static void Task_WriteMailToGiveMonAfterText(u32 taskId);
static void Task_SendMailToPCYesNo(u32 taskId);
static void Task_HandleSendMailToPCYesNoInput(u32 taskId);
static void Task_LoseMailMessageYesNo(u32 taskId);
static void Task_HandleLoseMailMessageYesNoInput(u32 taskId);
static void DisplayCantUseFlashMessage(void);
static void DisplayFieldMoveExitAreaMessage(u32 taskId);
static void Task_WaitFanfareAndDisplayMoveDeletedMessage(u32 taskId);
static void DisplaySwitchedHeldItemMessage(u32 item, u32 item2, bool32 keepOpen);
static void DisplayAlreadyHoldingItemSwitchMessage(struct Pokemon *mon, u32 item, bool32 keepOpen);
static void DisplayGaveHeldItemMessage(struct Pokemon *mon, u32 item, bool32 keepOpen);
static void DisplayLearnMoveMessage(const u8 *str);
static void DisplayLearnMoveMessageAndClose(u32 taskId, const u8 *str);
static void Task_FieldMoveExitAreaYesNo(u32 taskId);
static void Task_HandleFieldMoveExitAreaYesNoInput(u32 taskId);
static void Task_SetSacredAshCB(u32 taskId);
static void CB2_ReturnToBagMenu(void);
static void Task_DisplayHPRestoredMessage(u32 taskId);
static void Task_LearnedMove(u32 taskId);
static void Task_ReplaceMoveYesNo(u32 taskId);
static void Task_DoLearnedMoveFanfareAfterText(u32 taskId);
static void Task_TryLearningNextMove(u32 taskId);
static void Task_LearnNextMoveOrClosePartyMenu(u32 taskId);
static void Task_HandleReplaceMoveYesNoInput(u32 taskId);
static void StopLearningMovePrompt(u32 taskId);
static void DisplayPartyMenuForgotMoveMessage(u32 taskId);
static void Task_StopLearningMoveYesNo(u32 taskId);
static void Task_HandleStopLearningMoveYesNoInput(u32 taskId);
static void Task_DisplayLevelUpStatsPg1(u32 taskId);
static void Task_DisplayLevelUpStatsPg2(u32 taskId);
static void UpdateMonDisplayInfoAfterLevelUp(u32 slot, struct Pokemon *mon);
static void Task_TryLearnNewMoves(u32 taskId);
static void PartyMenuTryEvolution(u32 taskId);
static void DisplayMonNeedsToReplaceMove(u32 taskId);
static void DisplayMonLearnedMove(u32 taskId, u32 move);
static void BufferBagFullCantTakeItemMessage(u32 itemId);
static void Task_SacredAshDisplayHPRestored(u32 taskId);
static void Task_SacredAshLoop(u32 taskId);
static void UseSacredAsh(u32 taskId);
static void CB2_ReturnToBerryPouchMenu(void);
static void CB2_ReturnToTMCaseMenu(void);
static void RemoveItemToGiveFromBag(u32 item);
static void DisplayItemMustBeRemovedFirstMessage(u32 taskId);
static void CB2_WriteMailToGiveMonFromBag(void);
static void Task_UpdateHeldItemSpriteAndClosePartyMenu(u32 taskId);
static void Task_SwitchItemsFromBagYesNo(u32 taskId);
static void GiveItemToBagOrPC(u32 item);
static void Task_DisplayGaveMailFromBagMessage(u32 taskId);
static void Task_HandleSwitchItemsFromBagYesNoInput(u32 taskId);
static void Task_ValidateChosenHalfParty(u32 taskId);
static void Task_ContinueChoosingHalfParty(u32 taskId);
static void Task_InitMultiPartnerPartySlideIn(u32 taskId);
static void Task_WaitAfterMultiPartnerPartySlideIn(u32 taskId);
static void SlideMultiPartyMenuBoxSpritesOneStep(u32 taskId);
static void Task_MultiPartnerPartySlideIn(u32 taskId);
static void Task_FirstBattleEnterParty_WaitFadeIn(u32 taskId);
static void Task_FirstBattleEnterParty_DarkenScreen(u32 taskId);
static void Task_FirstBattleEnterParty_WaitDarken(u32 taskId);
static void Task_FirstBattleEnterParty_CreatePrinter(u32 taskId);
static void Task_FirstBattleEnterParty_RunPrinterMsg1(u32 taskId);
static void Task_FirstBattleEnterParty_LightenFirstMonIcon(u32 taskId);
static void Task_FirstBattleEnterParty_WaitLightenFirstMonIcon(u32 taskId);
static void Task_FirstBattleEnterParty_StartPrintMsg2(u32 taskId);
static void Task_FirstBattleEnterParty_RunPrinterMsg2(u32 taskId);
static void Task_FirstBattleEnterParty_FadeNormal(u32 taskId);
static void Task_FirstBattleEnterParty_WaitFadeNormal(u32 taskId);
static void Task_PartyMenu_Pokedude(u32 taskId);
static void Task_PartyMenu_PokedudeStep(u32 taskId);
static void Task_PartyMenuFromBag_Pokedude(u32 taskId);
static void Task_PartyMenuFromBag_PokedudeStep(u32 taskId);
static void CB2_UseMedicineItem(void);
static void CB2_UseTMItem(void);
static void CB2_UseTMItemAfterForgetingMove(void);
static void CB2_UseEvolutionItem(void);
static bool32 ShouldUseMedicineItemAgain(void);
static void SetMedicineItemFunc(u32 taskId);

static EWRAM_DATA struct PartyMenuInternal *sPartyMenuInternal = NULL;
EWRAM_DATA struct PartyMenu gPartyMenu = {0};
static EWRAM_DATA struct PartyMenuBox *sPartyMenuBoxes = NULL;
static EWRAM_DATA u8 *sPartyBgGfxTilemap = NULL;
static EWRAM_DATA u8 *sPartyBgTilemapBuffer = NULL;
EWRAM_DATA bool8 gPartyMenuUseExitCallback = FALSE;
EWRAM_DATA u8 gSelectedMonPartyId = 0;
EWRAM_DATA MainCallback gPostMenuFieldCallback = NULL;
static EWRAM_DATA u16 *sSlot1TilemapBuffer = NULL; // for switching party slots
static EWRAM_DATA u16 *sSlot2TilemapBuffer = NULL;
EWRAM_DATA u8 gSelectedOrderFromParty[3] = {0};
static EWRAM_DATA u16 sPartyMenuItemId = ITEM_NONE;
ALIGNED(4) EWRAM_DATA u8 gBattlePartyCurrentOrder[PARTY_SIZE / 2] = {0}; // bits 0-3 are the current pos of Slot 1, 4-7 are Slot 2, and so on
static EWRAM_DATA struct MedicineItemData sMedicineItemData = {0};

void (*gItemUseCB)(u32, TaskFunc);

#include "data/pokemon/learnsets/tutor_learnsets.h"
#include "data/party_menu.h"

const u8 gText_CantUseHere[] = _("Can't use that here.");
static const u8 sText_PkmnNotHolding[] = _("{STR_VAR_1} isn't holding\nanything.{PAUSE_UNTIL_PRESS}");
static const u8 sText_PkmnNeedsToReplaceMove[] = _("{STR_VAR_1} wants to learn the\nmove {STR_VAR_2}.\pHowever, {STR_VAR_1} already\nknows four moves.\pShould a move be deleted and\nreplaced with {STR_VAR_2}?");
static const u8 sText_PkmnCantLearnMove[] = _("{STR_VAR_1} and {STR_VAR_2}\nare not compatible.\p{STR_VAR_2} can't be\nlearned.{PAUSE_UNTIL_PRESS}");
static const u8 sText_PkmnAlreadyKnows[] = _("{STR_VAR_1} already knows\n{STR_VAR_2}.{PAUSE_UNTIL_PRESS}");
static const u8 sText_PkmnLearnedMove[] = _("{STR_VAR_1} learned\n{STR_VAR_2}!");
static const u8 sText_PauseUntilPress[] = _("{PAUSE_UNTIL_PRESS}");

static const u8 *const sItemUseStrings[] =
{
    [ITEMUSE_STRING_NOTHING]               = gText_WontHaveEffect, // Fail use message
    [ITEMUSE_STRING_PP_RESTORED]           = COMPOUND_STRING("PP was restored.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_POISON_CURED]          = COMPOUND_STRING("{STR_VAR_1} was cured of its\npoisoning.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_BURN_HEALED]           = COMPOUND_STRING("{STR_VAR_1}'s burn was healed.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_THAWED]                = COMPOUND_STRING("{STR_VAR_1} was thawed out.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_WOKE_UP]               = COMPOUND_STRING("{STR_VAR_1} woke up.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_SNAPPED_CONFUSION]     = COMPOUND_STRING("{STR_VAR_1} snapped out of its\nconfusion.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_OVER_INFATUATION]      = COMPOUND_STRING("{STR_VAR_1} got over its\ninfatuation.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_BECAME_HEALTHY]        = COMPOUND_STRING("{STR_VAR_1} became healthy.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_RAISE_DYNAMAX_LEVEL]   = COMPOUND_STRING("{STR_VAR_1} Dynamax Level\nincreased.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_STAT_CHANGED]          = COMPOUND_STRING("{STR_VAR_1}'s base {STR_VAR_2}\nstat was {STR_VAR_3}.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_PARALYSIS_CURED]       = COMPOUND_STRING("{STR_VAR_1} was cured of\nparalysis.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_LEVELED_UP]            = COMPOUND_STRING("{STR_VAR_1} was elevated to\nLV. {STR_VAR_2}."),
    [ITEMUSE_STRING_GAINED_EXP]            = COMPOUND_STRING("{STR_VAR_1} gained {STR_VAR_3}\nExp. Points."),
    [ITEMUSE_STRING_GAINED_EXP_LEVELED_UP] = COMPOUND_STRING("{STR_VAR_1} gained {STR_VAR_3}\nExp. Points and elevated to LV. {STR_VAR_2}."),
    [ITEMUSE_STRING_CANT_BYPASS_LEVEL_CAP] = COMPOUND_STRING("{STR_VAR_1}'s level can't\ngo above the current level cap.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_PP_INCREASED]          = COMPOUND_STRING("{STR_VAR_1}'s PP increased.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_CHANGE_GMAX_FACTOR]    = COMPOUND_STRING("{STR_VAR_1} {STR_VAR_2} the\nGigantamax Factor.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_CHANGED_TERA_TYPE]     = COMPOUND_STRING("{STR_VAR_1}'s Tera Type became\n{STR_VAR_2}-type.{PAUSE_UNTIL_PRESS}"),
    [ITEMUSE_STRING_FRIENDSHIP_CHANGED]    = COMPOUND_STRING("{STR_VAR_1}'s friendship\nwas {STR_VAR_2}.{PAUSE_UNTIL_PRESS}"),
};

static void (*const sItemUseAnimFollowUpCallbacks[])(void) =
{
    [ITEMUSE_FOLLOWUP_MEDICINE] = CB2_UseMedicineItem,
    [ITEMUSE_FOLLOWUP_TM] = CB2_UseTMItem,
    [ITEMUSE_FOLLOWUP_EVOLUTION_ITEM] = CB2_UseEvolutionItem,
};

static const u8 *const sEvItemUseStatNames[] =
{
    [STAT_HP]    = COMPOUND_STRING("HP"),
    [STAT_ATK]   = COMPOUND_STRING("Attack"),
    [STAT_DEF]   = COMPOUND_STRING("Defense"),
    [STAT_SPEED] = COMPOUND_STRING("Speed"),
    [STAT_SPATK] = COMPOUND_STRING("Sp. Atk"),
    [STAT_SPDEF] = COMPOUND_STRING("Sp. Def"),
};

static const struct OamData sOamData_ItemIcon =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_NORMAL,
    .objMode = 0,
    .mosaic = 0,
    .bpp = 0,
    .shape = SPRITE_SHAPE(32x32),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(32x32),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AffineAnimCmd sAffineAnim_ItemIcon[] =
{
    AFFINEANIMCMD_FRAME(128, 128, 0, 0),
    AFFINEANIMCMD_END
};

static const union AffineAnimCmd *const sSpriteAffineAnim_HeldItem[] =
{
    sAffineAnim_ItemIcon,
};

static const struct SpriteTemplate sSpriteTemplate_ItemIcon =
{
    0xD750,
    0xD750,
    &sOamData_ItemIcon,
    gDummySpriteAnimTable,
    NULL,
    sSpriteAffineAnim_HeldItem,
    SpriteCallbackDummy,
};

// Extra args are move to replace 1 and 2
#define FORM_MOVE(_species, _moveToLearn, ...)             \
    {                                                      \
        .species = SPECIES_##_species,                     \
        .moveToLearn = _moveToLearn,                       \
        .replaceMove1 = DEFAULT(MOVE_NONE, __VA_ARGS__),   \
        .replaceMove2 = DEFAULT_2(MOVE_NONE, __VA_ARGS__), \
    }

// Species that learn/forgot moves upon change form
static const struct FormChangeMove sFormChangeMoves[] =
{
    // Pikachu
    FORM_MOVE(PIKACHU_COSPLAY, MOVE_THUNDER_SHOCK),
    FORM_MOVE(PIKACHU_ROCK_STAR, MOVE_METEOR_MASH),
    FORM_MOVE(PIKACHU_BELLE, MOVE_ICICLE_CRASH),
    FORM_MOVE(PIKACHU_POP_STAR, MOVE_DRAINING_KISS),
    FORM_MOVE(PIKACHU_PH_D, MOVE_ELECTRIC_TERRAIN),
    FORM_MOVE(PIKACHU_LIBRE, MOVE_FLYING_PRESS),
    // Rotom
    FORM_MOVE(ROTOM, MOVE_THUNDER_SHOCK),
    FORM_MOVE(ROTOM_HEAT, MOVE_OVERHEAT),
    FORM_MOVE(ROTOM_WASH, MOVE_HYDRO_PUMP),
    FORM_MOVE(ROTOM_FROST, MOVE_BLIZZARD),
    FORM_MOVE(ROTOM_FAN, MOVE_AIR_SLASH),
    FORM_MOVE(ROTOM_MOW, MOVE_LEAF_STORM),
    // Kyurem
    FORM_MOVE(KYUREM, MOVE_GLACIATE, MOVE_FUSION_BOLT, MOVE_FUSION_FLARE),
    FORM_MOVE(KYUREM_WHITE, MOVE_FUSION_FLARE, MOVE_GLACIATE),
    FORM_MOVE(KYUREM_BLACK, MOVE_FUSION_BOLT, MOVE_GLACIATE),
    // Necrozma
    FORM_MOVE(NECROZMA, MOVE_NONE, MOVE_SUNSTEEL_STRIKE, MOVE_MOONGEIST_BEAM),
    FORM_MOVE(NECROZMA_DUSK_MANE, MOVE_SUNSTEEL_STRIKE),
    FORM_MOVE(NECROZMA_DAWN_WINGS, MOVE_MOONGEIST_BEAM),
    // Calyrex
    FORM_MOVE(CALYREX, MOVE_NONE, MOVE_GLACIAL_LANCE, MOVE_ASTRAL_BARRAGE),
    FORM_MOVE(CALYREX_ICE_RIDER, MOVE_GLACIAL_LANCE),
    FORM_MOVE(CALYREX_SHADOW_RIDER, MOVE_ASTRAL_BARRAGE),
};

/////////////////////
// PARTY MENU INIT //
/////////////////////

void InitPartyMenu(u32 menuType, u32 layout, u32 partyAction, bool32 keepCursorPos, u32 messageId, TaskFunc task, MainCallback callback)
{
    u32 i;

    ResetPartyMenu();
    
    sPartyMenuInternal = Alloc(sizeof(struct PartyMenuInternal));
    
    if (sPartyMenuInternal == NULL)
        SetMainCallback2(callback);
    else
    {
        gPartyMenu.menuType = menuType;
        gPartyMenu.exitCallback = callback;
        gPartyMenu.action = partyAction;
        sPartyMenuInternal->messageId = messageId;
        sPartyMenuInternal->task = task;
        sPartyMenuInternal->exitCallback = NULL;
        sPartyMenuInternal->lastSelectedSlot = 0;
        
        if (menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
            sPartyMenuInternal->chooseHalf = TRUE;
        else
            sPartyMenuInternal->chooseHalf = FALSE;
        
        if (layout != KEEP_PARTY_LAYOUT)
            gPartyMenu.layout = layout;
        
        for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->data); ++i)
            sPartyMenuInternal->data[i] = 0;
        
        for (i = 0; i < ARRAY_COUNT(sPartyMenuInternal->windowId); ++i)
            sPartyMenuInternal->windowId[i] = 0xFF;
        
        if (!keepCursorPos)
            gPartyMenu.slotId = 0;
        else if (gPartyMenu.slotId > PARTY_SIZE - 1 || !GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES))
            gPartyMenu.slotId = 0;
        
        gTextFlags.autoScroll = FALSE;
        CalculatePlayerPartyCount();
        SetMainCallback2(CB2_InitPartyMenu);
        gMain.inParty = TRUE;
    }
}

static void CB2_ReturnToPartyMenuWithFollowUpTask(u32 messageId, TaskFunc func)
{
    InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, TRUE, messageId, func, gPartyMenu.exitCallback);
}

void CB2_PartyMenuFromStartMenu(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ReturnToFieldWithOpenMenu);
}

// Not used, uses Charizard glide instead
void CB2_ReturnToPartyMenuFromFlyMap(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, TRUE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ReturnToFieldWithOpenMenu);
}

void CB2_ReturnToPartyMenuFromSummaryScreen(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    gPartyMenu.slotId = GetLastViewedMonIndex();
    CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_DO_WHAT_WITH_MON, Task_TryCreateSelectionWindow);
}

static void Task_DisplayMoveDeleted(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        PlayFanfare(MUS_MOVE_DELETED);
        gTasks[taskId].func = Task_WaitFanfareAndDisplayMoveDeletedMessage;
    }
}

static void CB2_ReturnToPartyMenuFromMoveDelete(void)
{
    CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_NONE, gSpecialVar_0x8005 == MAX_MON_MOVES ? Task_TryCreateSelectionWindow : Task_DisplayMoveDeleted);
}

static void CB2_ReturnToPartyMenuFromReadingMail(void)
{
    gPaletteFade.bufferTransferDisabled = TRUE;
    CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_DO_WHAT_WITH_MON, Task_TryCreateSelectionWindow);
}

static void GiveItemToBagOrPC(u32 item)
{
    if (gPartyMenu.action == PARTY_ACTION_GIVE_ITEM) 
        AddBagItem(item, 1);
    else
        AddPCItem(item, 1);
}

static void CB2_ReturnToPartyOrBagMenuFromWritingMail(void)
{
    struct Pokemon *mon;
    u32 item;

    if (!gSpecialVar_Result) // Canceled writing mail
    {
        mon = &gPlayerParty[gPartyMenu.slotId];
        item = GetMonData(mon, MON_DATA_HELD_ITEM);
        
        TakeMailFromMon(mon);
        SetMonData(mon, MON_DATA_HELD_ITEM, &sPartyMenuItemId);
        RemoveBagItem(sPartyMenuItemId, 1);
        GiveItemToBagOrPC(item);
        SetMainCallback2(gPartyMenu.exitCallback);
    }
    else // Wrote mail
        CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_NONE, Task_DisplayGaveMailFromBagMessage);
}

void ChooseMonToGiveMailFromMailbox(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_GIVE_MAILBOX_MAIL, FALSE, PARTY_MSG_GIVE_TO_WHICH_MON, Task_HandleChooseMonInput, Mailbox_ReturnToMailListAfterDeposit);
}

void InitChooseHalfPartyForBattle(u32 battleType)
{
    ClearSelectedPartyOrder();
    InitPartyMenu(PARTY_MENU_TYPE_CHOOSE_HALF, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, gMain.savedCallback);
    gPartyMenu.chooseMonsBattleType = battleType;
    gPartyMenu.task = Task_ValidateChosenHalfParty;
}

void ChooseMonForTradingBoard(u32 menuType, MainCallback callback)
{
    InitPartyMenu(menuType, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, callback);
}

void ChooseMonForMoveTutor(void)
{
    if (!IsCapeBrinkTutorMove(gSpecialVar_0x8005))
        InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_MOVE_TUTOR, FALSE, PARTY_MSG_TEACH_WHICH_MON, Task_HandleChooseMonInput, CB2_ReturnToFieldContinueScriptPlayMapMusic);
    else
    {
        InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_MOVE_TUTOR, FALSE, PARTY_MSG_NONE, TryTutorSelectedMon, CB2_ReturnToFieldContinueScriptPlayMapMusic);
        gPartyMenu.slotId = gSpecialVar_0x8007;
    }
}

void ChooseMonForWirelessMinigame(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_MINIGAME, PARTY_LAYOUT_SINGLE, PARTY_ACTION_MINIGAME, FALSE, PARTY_MSG_CHOOSE_MON_OR_CANCEL, Task_HandleChooseMonInput, CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void OpenPartyMenuInTutorialBattle(u32 partyAction)
{
    u32 layout = GetPartyLayoutFromBattleType();
    
    if ((gBattleTypeFlags & BATTLE_TYPE_FIRST_BATTLE) && !BtlCtrl_OakOldMan_TestState2Flag(FIRST_BATTLE_MSG_FLAG_PARTY_MENU))
    {
        BtlCtrl_OakOldMan_SetState2Flag(FIRST_BATTLE_MSG_FLAG_PARTY_MENU);
        InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, layout, partyAction, FALSE, PARTY_MSG_NONE, Task_FirstBattleEnterParty_WaitFadeIn, ReshowBattleScreenAfterMenu);
    }
    else
        InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, layout, partyAction, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, ReshowBattleScreenAfterMenu);
    
    UpdatePartyToBattleOrder();
}

void EnterPartyFromItemMenuInBattle(void)
{
    u32 layout = GetPartyLayoutFromBattleType();
    
    if ((gBattleTypeFlags & BATTLE_TYPE_FIRST_BATTLE) && !BtlCtrl_OakOldMan_TestState2Flag(FIRST_BATTLE_MSG_FLAG_PARTY_MENU))
    {
        BtlCtrl_OakOldMan_SetState2Flag(FIRST_BATTLE_MSG_FLAG_PARTY_MENU);
        InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, layout, PARTY_ACTION_USE_ITEM, FALSE, PARTY_MSG_NONE, Task_FirstBattleEnterParty_WaitFadeIn, CB2_BagMenuFromBattle);
    }
    else
    {
        InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, layout, PARTY_ACTION_USE_ITEM, FALSE, PARTY_MSG_USE_ON_WHICH_MON, Task_HandleChooseMonInput,
        (ItemId_GetPocket(gSpecialVar_ItemId) == POCKET_BERRY_POUCH) ? CB2_ReturnToBerryPouchMenu : CB2_BagMenuFromBattle);
    }
    UpdatePartyToBattleOrder();
}

void Pokedude_OpenPartyMenuInBattle(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON, Task_PartyMenu_Pokedude, ReshowBattleScreenAfterMenu);
    UpdatePartyToBattleOrder();
}

void Pokedude_ChooseMonForInBattleItem(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_IN_BATTLE, GetPartyLayoutFromBattleType(), PARTY_ACTION_REUSABLE_ITEM, FALSE, PARTY_MSG_USE_ON_WHICH_MON, Task_PartyMenuFromBag_Pokedude, CB2_BagMenuFromBattle);
    UpdatePartyToBattleOrder();
}

void ShowPartyMenuToShowcaseMultiBattleParty(void)
{
    InitPartyMenu(PARTY_MENU_TYPE_MULTI_SHOWCASE, PARTY_LAYOUT_MULTI_SHOWCASE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_NONE, Task_InitMultiPartnerPartySlideIn, gMain.savedCallback);
}

static void Task_PartyMenuWaitForFade(u32 taskId)
{
    if (IsWeatherNotFadingIn())
    {
        DestroyTask(taskId);
        ScriptContext2_Disable();
        EnableBothScriptContexts();
    }
}

static bool32 CB2_FadeFromPartyMenu(void)
{
    FadeInFromBlack();
    CreateTask(Task_PartyMenuWaitForFade, 10);
    return TRUE;
}

void ChooseMonForDaycare(void)
{
    gFieldCallback2 = CB2_FadeFromPartyMenu;
    InitPartyMenu(PARTY_MENU_TYPE_DAYCARE, PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_MON, FALSE, PARTY_MSG_CHOOSE_MON_FOR_DAYCARE, Task_HandleChooseMonInput, CB2_ReturnToField);
}

static void Task_WaitFadeAndInitChoosePartyPokemon(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        gPaletteFade.bufferTransferDisabled = TRUE;
        gFieldCallback2 = CB2_FadeFromPartyMenu;
        InitPartyMenu(gTasks[taskId].data[0], PARTY_LAYOUT_SINGLE, PARTY_ACTION_CHOOSE_AND_CLOSE, FALSE, PARTY_MSG_CHOOSE_MON, Task_HandleChooseMonInput, CB2_ReturnToField);
        DestroyTask(taskId);
    }
}

void ChoosePartyMon(void)
{
    ScriptContext2_Enable();
    gTasks[CreateTask(Task_WaitFadeAndInitChoosePartyPokemon, 10)].data[0] = PARTY_MENU_TYPE_CHOOSE_MON;
    BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
}

static void CB2_UpdatePartyMenu(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    DoScheduledBgTilemapCopiesToVram();
    UpdatePaletteFade();
}

static void VBlankCB_PartyMenu(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

static void CB2_InitPartyMenu(void)
{
    while (TRUE)
    {
        if (sub_80BF748() || ShowPartyMenu() || MenuHelpers_LinkSomething())
            break;
    }
}

static bool32 ShowPartyMenu(void)
{
    switch (gMain.state)
    {
    case 0:
        SetVBlankHBlankCallbacksToNull();
        ResetVramOamAndBgCntRegs();
        ClearScheduledBgCopiesToVram();
        ++gMain.state;
        break;
    case 1:
        ScanlineEffect_Stop();
        ++gMain.state;
        break;
    case 2:
        ResetPaletteFade();
        gPaletteFade.bufferTransferDisabled = TRUE;
        ++gMain.state;
        break;
    case 3:
        ResetSpriteData();
        ++gMain.state;
        break;
    case 4:
        FreeAllSpritePalettes();
        ++gMain.state;
        break;
    case 5:
        if (!MenuHelpers_LinkSomething())
            ResetTasks();
        ++gMain.state;
        break;
    case 6:
        SetPartyMonsAllowedInMinigame();
        ++gMain.state;
        break;
    case 7:
        if (!AllocPartyMenuBg())
        {
            ExitPartyMenu();
            return TRUE;
        }
        else
        {
            sPartyMenuInternal->data[0] = 0;
            ++gMain.state;
        }
        break;
    case 8:
        if (AllocPartyMenuBgGfx())
            ++gMain.state;
        break;
    case 9:
        InitPartyMenuWindows(gPartyMenu.layout);
        ++gMain.state;
        break;
    case 10:
        InitPartyMenuBoxes(gPartyMenu.layout);
        sPartyMenuInternal->data[0] = 0;
        ++gMain.state;
        break;
    case 11:
        ++gMain.state;
        break;
    case 12:
        LoadPartyMenuPokeballGfx();
        ++gMain.state;
        break;
    case 13:
        LoadPartyMenuAilmentGfx();
        ++gMain.state;
        break;
    case 14:
        LoadMonIconPalettes();
        ++gMain.state;
        break;
    case 15:
        if (CreatePartyMonSpritesLoop())
        {
            sPartyMenuInternal->data[0] = 0;
            ++gMain.state;
        }
        break;
    case 16:
        if (RenderPartyMenuBoxes())
        {
            sPartyMenuInternal->data[0] = 0;
            ++gMain.state;
        }
        break;
    case 17:
        CreateCancelConfirmPokeballSprites();
        ++gMain.state;
        break;
    case 18:
        CreateCancelConfirmWindows(sPartyMenuInternal->chooseHalf);
        ++gMain.state;
        break;
    case 19:
        CreateTask(sPartyMenuInternal->task, 0);
        DisplayPartyMenuStdMessage(sPartyMenuInternal->messageId);
        ++gMain.state;
        break;
    case 20:
        BlendPalettes(PALETTES_ALL, 16, RGB_BLACK);
        ++gMain.state;
        break;
    case 21:
        BeginNormalPaletteFade(PALETTES_ALL, -2, 16, 0, RGB_BLACK);
        gPaletteFade.bufferTransferDisabled = FALSE;
        ++gMain.state;
        break;
    default:
        SetVBlankCallback(VBlankCB_PartyMenu);
        SetMainCallback2(CB2_UpdatePartyMenu);
        return TRUE;
    }
    return FALSE;
}

static void ExitPartyMenu(void)
{
    BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_BLACK);
    CreateTask(Task_ExitPartyMenu, 0);
    SetVBlankCallback(VBlankCB_PartyMenu);
    SetMainCallback2(CB2_UpdatePartyMenu);
}

static void Task_ExitPartyMenu(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        SetMainCallback2(gPartyMenu.exitCallback);
        FreePartyPointers();
        DestroyTask(taskId);
    }
}

static void Task_ClosePartyMenu(u32 taskId)
{
    BeginNormalPaletteFade(PALETTES_ALL, -2, 0, 16, RGB_BLACK);
    gTasks[taskId].func = Task_ClosePartyMenuAndSetCB2;
}

static void Task_ClosePartyMenuAndSetCB2(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
            UpdatePartyToFieldOrder();
        
        if (sPartyMenuInternal->exitCallback != NULL)
            SetMainCallback2(sPartyMenuInternal->exitCallback);
        else
            SetMainCallback2(gPartyMenu.exitCallback);
        
        FreePartyPointers();
        DestroyTask(taskId);
        gMain.inParty = FALSE;
    }
}

static void Task_ClosePartyMenuAfterText(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        if (gPartyMenuUseExitCallback == FALSE)
            sPartyMenuInternal->exitCallback = NULL;
        
        Task_ClosePartyMenu(taskId);
    }
}

static void ResetPartyMenu(void)
{
    sPartyMenuInternal = NULL;
    sPartyBgTilemapBuffer = NULL;
    sPartyMenuBoxes = NULL;
    sPartyBgGfxTilemap = NULL;
}

static bool32 AllocPartyMenuBg(void)
{
    ResetAllBgsCoordinatesAndBgCntRegs();
    
    sPartyBgTilemapBuffer = Alloc(0x800);
    if (sPartyBgTilemapBuffer == NULL)
        return FALSE;
    
    memset(sPartyBgTilemapBuffer, 0, 0x800);
    
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sPartyMenuBgTemplates, ARRAY_COUNT(sPartyMenuBgTemplates));
    SetBgTilemapBuffer(1, sPartyBgTilemapBuffer);
    ScheduleBgCopyTilemapToVram(1);
    
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
    
    return TRUE;
}

static bool32 AllocPartyMenuBgGfx(void)
{
    u32 sizeout;

    switch (sPartyMenuInternal->data[0])
    {
    case 0:
        sPartyBgGfxTilemap = MallocAndDecompress(gPartyMenuBg_Gfx, &sizeout);
        LoadBgTiles(1, sPartyBgGfxTilemap, sizeout, 0);
        ++sPartyMenuInternal->data[0];
        break;
    case 1:
        if (!IsDma3ManagerBusyWithBgCopy())
        {
            LZDecompressWram(gPartyMenuBg_Tilemap, sPartyBgTilemapBuffer);
            ++sPartyMenuInternal->data[0];
        }
        break;
    case 2:
        LoadCompressedPalette(gPartyMenuBg_Pal, 0, 0x160);
        CpuCopy16(gPlttBufferUnfaded, sPartyMenuInternal->palBuffer, 0x160);
        ++sPartyMenuInternal->data[0];
        break;
    case 3:
        PartyPaletteBufferCopy(4);
        ++sPartyMenuInternal->data[0];
        break;
    case 4:
        PartyPaletteBufferCopy(5);
        ++sPartyMenuInternal->data[0];
        break;
    case 5:
        PartyPaletteBufferCopy(6);
        ++sPartyMenuInternal->data[0];
        break;
    case 6:
        PartyPaletteBufferCopy(7);
        ++sPartyMenuInternal->data[0];
        break;
    case 7:
        PartyPaletteBufferCopy(8);
        ++sPartyMenuInternal->data[0];
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

static void FreePartyPointers(void)
{
    if (sPartyMenuInternal)
        Free(sPartyMenuInternal);
    
    if (sPartyBgTilemapBuffer)
        Free(sPartyBgTilemapBuffer);
    
    if (sPartyBgGfxTilemap)
        Free(sPartyBgGfxTilemap);
    
    if (sPartyMenuBoxes)
        Free(sPartyMenuBoxes);
    
    FreeAllWindowBuffers();
}

static void InitPartyMenuBoxes(u32 layout)
{
    u32 i;

    sPartyMenuBoxes = Alloc(sizeof(struct PartyMenuBox[PARTY_SIZE]));
    
    for (i = 0; i < PARTY_SIZE; ++i)
    {
        sPartyMenuBoxes[i].infoRects = &sPartyBoxInfoRects[PARTY_BOX_RIGHT_COLUMN];
        sPartyMenuBoxes[i].spriteCoords = sPartyMenuSpriteCoords[layout][i];
        sPartyMenuBoxes[i].windowId = i;
    }
    // The first party mon goes in the left column
    sPartyMenuBoxes[0].infoRects = &sPartyBoxInfoRects[PARTY_BOX_LEFT_COLUMN];
    
    if (layout == PARTY_LAYOUT_MULTI_SHOWCASE)
        sPartyMenuBoxes[3].infoRects = &sPartyBoxInfoRects[PARTY_BOX_LEFT_COLUMN];
    else if (layout != PARTY_LAYOUT_SINGLE)
        sPartyMenuBoxes[1].infoRects = &sPartyBoxInfoRects[PARTY_BOX_LEFT_COLUMN];
}

static void RenderPartyMenuBox(u32 slot)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
    {
        DisplayPartyPokemonDataForMultiBattle(slot);
        LoadPartyBoxPalette(&sPartyMenuBoxes[slot], PARTY_PAL_MULTI_ALT);
        CopyWindowToVram(sPartyMenuBoxes[slot].windowId, COPYWIN_GFX);
        PutWindowTilemap(sPartyMenuBoxes[slot].windowId);
        ScheduleBgCopyTilemapToVram(2);
    }
    else
    {
        if (!GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES))
        {
            DrawEmptySlot(sPartyMenuBoxes[slot].windowId);
            CopyWindowToVram(sPartyMenuBoxes[slot].windowId, COPYWIN_GFX);
        }
        else
        {
            switch (gPartyMenu.menuType)
            {
                case PARTY_MENU_TYPE_CHOOSE_HALF:
                    DisplayPartyPokemonDataForChooseHalf(slot);
                    break;
                case PARTY_MENU_TYPE_MINIGAME:
                    DisplayPartyPokemonDataForWirelessMinigame(slot);
                    break;
                default:
                    if (!DisplayPartyPokemonDataForTeachMoveOrEvolutionItem(slot))
                        DisplayPartyPokemonData(slot);
                    break;
            }

            if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE)
                AnimatePartySlot(slot, 0);
            else if (gPartyMenu.slotId == slot)
                AnimatePartySlot(slot, 1);
            else
                AnimatePartySlot(slot, 0);
        }
        PutWindowTilemap(sPartyMenuBoxes[slot].windowId);
        ScheduleBgCopyTilemapToVram(0);
    }
}

static bool32 RenderPartyMenuBoxes(void)
{
    RenderPartyMenuBox(sPartyMenuInternal->data[0]);
    
    if (++sPartyMenuInternal->data[0] == PARTY_SIZE)
        return TRUE;
    else
        return FALSE;
}

static void InitPartyMenuWindows(u32 layout)
{
    u32 i;

    switch (layout)
    {
    case PARTY_LAYOUT_SINGLE:
        InitWindows(sSinglePartyMenuWindowTemplate);
        break;
    case PARTY_LAYOUT_DOUBLE:
        InitWindows(sDoublePartyMenuWindowTemplate);
        break;
    case PARTY_LAYOUT_MULTI:
        InitWindows(sMultiPartyMenuWindowTemplate);
        break;
    default:
        InitWindows(sShowcaseMultiPartyMenuWindowTemplate);
        break;
    }
    DeactivateAllTextPrinters();
    
    for (i = 0; i < PARTY_SIZE; ++i)
        FillWindowPixelBuffer(i, PIXEL_FILL(0));
    
    TextWindow_SetUserSelectedFrame(0, 0x4F, 0xD0);
    TextWindow_SetStdFrame0_WithPal(0, 0x58, 0xF0);
    LoadPalette(stdpal_get(2), 0xC0, 0x20);
    LoadPalette(stdpal_get(0), 0xE0, 0x20);
}

static void PartyMenuRemoveWindow(u8 *ptr)
{
    if (*ptr != 0xFF)
    {
        ClearStdWindowAndFrameToTransparent(*ptr, 0);
        RemoveWindow(*ptr);
        *ptr = 0xFF;
        ScheduleBgCopyTilemapToVram(2);
    }
}

static void CreateCancelConfirmWindows(bool32 chooseHalf)
{
    u32 confirmWindowId, cancelWindowId;
    u8 offset;
    const u8 *confirmText;

    if (gPartyMenu.menuType != PARTY_MENU_TYPE_MULTI_SHOWCASE)
    {
        if (chooseHalf)
        {
            confirmWindowId = AddWindow(&sConfirmButtonWindowTemplate);
            FillWindowPixelBuffer(confirmWindowId, PIXEL_FILL(0));
            
            confirmText = COMPOUND_STRING("Ok");
            AddTextPrinterParameterized4(confirmWindowId, 0, (48 - GetStringWidth(0, confirmText, 0)) / 2u, 1, 0, 0, sFontColorTable[0], -1, confirmText);
            
            PutWindowTilemap(confirmWindowId);
            CopyWindowToVram(confirmWindowId, COPYWIN_GFX);
            
            cancelWindowId = AddWindow(&sMultiCancelButtonWindowTemplate);
            offset = 0;
        }
        else
        {
            cancelWindowId = AddWindow(&sCancelButtonWindowTemplate);
            offset = 3;
        }
        FillWindowPixelBuffer(cancelWindowId, PIXEL_FILL(0));
        
        offset += (48 - GetStringWidth(0, gMenuText_Cancel, 0)) / 2;
        AddTextPrinterParameterized3(cancelWindowId, 0, offset, 1, sFontColorTable[0], -1, gMenuText_Cancel);
        PutWindowTilemap(cancelWindowId);
        CopyWindowToVram(cancelWindowId, COPYWIN_GFX);
        ScheduleBgCopyTilemapToVram(0);
    }
}

static bool32 IsMonAllowedInPokemonJump(struct Pokemon *mon)
{
    if (!GetMonData(mon, MON_DATA_IS_EGG) && IsSpeciesAllowedInPokemonJump(GetMonData(mon, MON_DATA_SPECIES)))
        return TRUE;
    return FALSE;
}

static bool32 IsMonAllowedInDodrioBerryPicking(struct Pokemon *mon)
{
    if (!GetMonData(mon, MON_DATA_IS_EGG) && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_DODRIO)
        return TRUE;
    return FALSE;
}

static void SetPartyMonsAllowedInMinigame(void)
{
    u16 *ptr;

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MINIGAME)
    {
        u32 i;

        ptr = &gPartyMenu.data1;
        gPartyMenu.data1 = 0;
        
        switch (gSpecialVar_0x8005)
        {
            case WIRELESS_MINIGAME_POKEMON_JUMP:
                for (i = 0; i < gPlayerPartyCount; ++i)
                    *ptr += IsMonAllowedInPokemonJump(&gPlayerParty[i]) << i;
                break;
            case WIRELESS_MINIGAME_BERRY_PICKING:
                for (i = 0; i < gPlayerPartyCount; ++i)
                    *ptr += IsMonAllowedInDodrioBerryPicking(&gPlayerParty[i]) << i;
                break;
        }
    }
}

////////////////////
// BLIT FUNCTIONS //
////////////////////

static inline u8 *GetPartyMenuBgTile(u16 tileId)
{
    return &sPartyBgGfxTilemap[tileId << 5];
}

static void BlitBitmapToPartyWindow(u32 windowId, const u8 *b, u8 c, u8 x, u8 y, u8 width, u8 height)
{
    u8 *pixels = AllocZeroed(height * width * 32);
    u32 i, j;

    if (pixels != NULL)
    {
        for (i = 0; i < height; ++i)
        {
            for (j = 0; j < width; ++j)
                CpuCopy16(GetPartyMenuBgTile(b[x + j + ((y + i) * c)]), &pixels[(i * width + j) * 32], 32);
        }
        BlitBitmapToWindow(windowId, pixels, x * 8, y * 8, width * 8, height * 8);
        Free(pixels);
    }
}

static void BlitBitmapToPartyWindow_LeftColumn(u32 windowId, u8 x, u8 y, u8 width, u8 height, bool32 isEgg)
{
    if (width == 0 && height == 0)
    {
        width = 10;
        height = 7;
    }
    BlitBitmapToPartyWindow(windowId, isEgg ? sMainSlotTileNums_Egg : sMainSlotTileNums, 10, x, y, width, height);
}

static void BlitBitmapToPartyWindow_RightColumn(u32 windowId, u8 x, u8 y, u8 width, u8 height, bool32 isEgg)
{
    if (width == 0 && height == 0)
    {
        width = 18;
        height = 3;
    }
    BlitBitmapToPartyWindow(windowId, isEgg ? sOtherSlotsTileNums_Egg : sOtherSlotsTileNums, 18, x, y, width, height);
}

static void DrawEmptySlot(u32 windowId)
{
    BlitBitmapToPartyWindow(windowId, sEmptySlotTileNums, 18, 0, 0, 18, 3);
}

/////////////////////
// MESSAGE DISPLAY //
/////////////////////

// Messages like can use item, allowed in minigame, nickname, etc.
static void DisplayPartyPokemonBarDetail(u32 windowId, u32 fontId, const u8 *str, u32 color, const u8 *align)
{
    AddTextPrinterParameterized3(windowId, fontId, align[0], align[1], sFontColorTable[color], 0, str);
}

static void DisplayPartyPokemonNickname(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c)
{
    u8 nickname[POKEMON_NAME_LENGTH + 1];

    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        if (c == 1)
            menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[0] >> 3, menuBox->infoRects->dimensions[1] >> 3, menuBox->infoRects->dimensions[2] >> 3, menuBox->infoRects->dimensions[3] >> 3, FALSE);
        
        GetMonNickname(mon, nickname);
        DisplayPartyPokemonBarDetail(menuBox->windowId, GetFontIdToFit(nickname, 0, 0, 50), nickname, 0, menuBox->infoRects->dimensions);
    }
}

static void DisplayPartyPokemonLevelCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        u32 ailment = GetMonAilment(mon);

        if (ailment == AILMENT_NONE || ailment == AILMENT_PKRS)
        {
            if (c != 0)
                menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[4] >> 3, (menuBox->infoRects->dimensions[5] >> 3) + 1, menuBox->infoRects->dimensions[6] >> 3, menuBox->infoRects->dimensions[7] >> 3, FALSE);
            if (c != 2)
                DisplayPartyPokemonLevel(GetMonData(mon, MON_DATA_LEVEL), menuBox);
        }
    }
}

static void DisplayPartyPokemonLevel(u32 level, struct PartyMenuBox *menuBox)
{
    ConvertIntToDecimalStringN(gStringVar2, level, STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(gStringVar1, COMPOUND_STRING("{LV_2}"));
    StringAppend(gStringVar1, gStringVar2);
    DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gStringVar1, 0, &menuBox->infoRects->dimensions[4]);
}

static void DisplayPartyPokemonGenderBlitFunc(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c)
{
    if (c == 1)
        menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[8] >> 3, (menuBox->infoRects->dimensions[9] >> 3) + 1, menuBox->infoRects->dimensions[10] >> 3, menuBox->infoRects->dimensions[11] >> 3, FALSE);
    
    DisplayPartyPokemonGender(GetMonGender(mon), GetMonData(mon, MON_DATA_SPECIES), menuBox);
}

static void DisplayPartyPokemonGender(u32 gender, u32 species, struct PartyMenuBox *menuBox)
{
    u32 palNum;

    if (!species)
        return;
    
    palNum = GetWindowAttribute(menuBox->windowId, WINDOW_PALETTE_NUM) * 16;
    
    switch (gender)
    {
    case MON_MALE:
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderMalePalIds[0]), sGenderPalOffsets[0] + palNum, 2);
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderMalePalIds[1]), sGenderPalOffsets[1] + palNum, 2);
        DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gText_MaleSymbol, 2, &menuBox->infoRects->dimensions[8]);
        break;
    case MON_FEMALE:
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderFemalePalIds[0]), sGenderPalOffsets[0] + palNum, 2);
        LoadPalette(GetPartyMenuPalBufferPtr(sGenderFemalePalIds[1]), sGenderPalOffsets[1] + palNum, 2);
        DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gText_FemaleSymbol, 2, &menuBox->infoRects->dimensions[8]);
        break;
    }
}

static void DisplayPartyPokemonHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        if (c != 0)
            menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->dimensions[12] >> 3, (menuBox->infoRects->dimensions[13] >> 3) + 1, menuBox->infoRects->dimensions[14] >> 3, menuBox->infoRects->dimensions[15] >> 3, FALSE);
        if (c != 2)
            DisplayPartyPokemonHP(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP), menuBox);
    }
}

static void DisplayParty4DigitsHP(struct PartyMenuBox *menuBox, const u8 *origAlings, u32 toSub)
{
    u8 newAligns[4];
    
    memcpy(newAligns, origAlings, sizeof(newAligns));
    
    newAligns[0] -= toSub; // x, so that the hp fits
    
    DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gStringVar1, 0, newAligns);
}

static void DisplayPartyPokemonHP(u32 hp, u32 maxHp, struct PartyMenuBox *menuBox)
{
    bool32 fourDigits = (maxHp >= 1000);
    u8 *strOut = ConvertIntToDecimalStringN(gStringVar1, hp, STR_CONV_MODE_RIGHT_ALIGN, fourDigits ? 4 : 3);

    strOut[0] = CHAR_SLASH;
    strOut[1] = EOS;
    
    if (fourDigits)
        DisplayParty4DigitsHP(menuBox, &menuBox->infoRects->dimensions[12], 10);
    else
        DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gStringVar1, 0, &menuBox->infoRects->dimensions[12]);
}

static void DisplayPartyPokemonMaxHPCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 c)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        if (c != 0)
            menuBox->infoRects->blitFunc(menuBox->windowId, (menuBox->infoRects->dimensions[16] >> 3) + 1, (menuBox->infoRects->dimensions[17] >> 3) + 1, menuBox->infoRects->dimensions[18] >> 3, menuBox->infoRects->dimensions[19] >> 3, FALSE);
        if (c != 2)
            DisplayPartyPokemonMaxHP(GetMonData(mon, MON_DATA_MAX_HP), menuBox);
    }
}

static void DisplayPartyPokemonMaxHP(u32 maxhp, struct PartyMenuBox *menuBox)
{
    bool32 fourDigits = (maxhp >= 1000);
    
    ConvertIntToDecimalStringN(gStringVar2, maxhp, STR_CONV_MODE_RIGHT_ALIGN, fourDigits ? 4 : 3);
    StringCopy(gStringVar1, COMPOUND_STRING("/"));
    StringAppend(gStringVar1, gStringVar2);
    
    if (fourDigits)
        DisplayParty4DigitsHP(menuBox, &menuBox->infoRects->dimensions[16], 5);
    else
        DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gStringVar1, 0, &menuBox->infoRects->dimensions[16]);
}

static void DisplayPartyPokemonHPBarCheck(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
        DisplayPartyPokemonHPBar(GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP), menuBox);
}

static void DisplayPartyPokemonHPBar(u32 hp, u32 maxhp, struct PartyMenuBox *menuBox)
{
    u32 hpFraction, palNum = GetWindowAttribute(menuBox->windowId, WINDOW_PALETTE_NUM) * 16;

    switch (GetHPBarLevel(hp, maxhp))
    {
    case HP_BAR_GREEN:
    case HP_BAR_FULL:
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarGreenPalIds[0]), sHPBarPalOffsets[0] + palNum, 2);
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarGreenPalIds[1]), sHPBarPalOffsets[1] + palNum, 2);
        break;
    case HP_BAR_YELLOW:
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarYellowPalIds[0]), sHPBarPalOffsets[0] + palNum, 2);
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarYellowPalIds[1]), sHPBarPalOffsets[1] + palNum, 2);
        break;
    default:
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarRedPalIds[0]), sHPBarPalOffsets[0] + palNum, 2);
        LoadPalette(GetPartyMenuPalBufferPtr(sHPBarRedPalIds[1]), sHPBarPalOffsets[1] + palNum, 2);
        break;
    }
    hpFraction = GetScaledHPFraction(hp, maxhp, menuBox->infoRects->dimensions[22]);
    FillWindowPixelRect(menuBox->windowId, sHPBarPalOffsets[1], menuBox->infoRects->dimensions[20], menuBox->infoRects->dimensions[21], hpFraction, 1);
    FillWindowPixelRect(menuBox->windowId, sHPBarPalOffsets[0], menuBox->infoRects->dimensions[20], menuBox->infoRects->dimensions[21] + 1, hpFraction, 2);
    
    if (hpFraction != menuBox->infoRects->dimensions[22])
    {
        // This appears to be an alternating fill
        FillWindowPixelRect(menuBox->windowId, 0x0D, menuBox->infoRects->dimensions[20] + hpFraction, menuBox->infoRects->dimensions[21], menuBox->infoRects->dimensions[22] - hpFraction, 1);
        FillWindowPixelRect(menuBox->windowId, 0x02, menuBox->infoRects->dimensions[20] + hpFraction, menuBox->infoRects->dimensions[21] + 1, menuBox->infoRects->dimensions[22] - hpFraction, 2);
    }
    CopyWindowToVram(menuBox->windowId, COPYWIN_GFX);
}

static void DisplayPartyPokemonDescriptionText(u32 stringId, struct PartyMenuBox *menuBox, u32 c)
{
    if (c != 0)
        menuBox->infoRects->blitFunc(menuBox->windowId, menuBox->infoRects->descTextLeft >> 3, menuBox->infoRects->descTextTop >> 3, menuBox->infoRects->descTextWidth >> 3, menuBox->infoRects->descTextHeight >> 3, TRUE);
    
    if (c != 2)
        AddTextPrinterParameterized3(menuBox->windowId, 1, menuBox->infoRects->descTextLeft, menuBox->infoRects->descTextTop, sFontColorTable[0], 0, sDescriptionStringTable[stringId]);
}

static void DisplayPartyPokemonData(u32 slot)
{
    bool32 isEgg = GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG);
    
    sPartyMenuBoxes[slot].infoRects->blitFunc(sPartyMenuBoxes[slot].windowId, 0, 0, 0, 0, isEgg);
    DisplayPartyPokemonNickname(&gPlayerParty[slot], &sPartyMenuBoxes[slot], 0);
    
    if (!isEgg)
    {
        DisplayPartyPokemonLevelCheck(&gPlayerParty[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonGenderBlitFunc(&gPlayerParty[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonHPCheck(&gPlayerParty[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonMaxHPCheck(&gPlayerParty[slot], &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonHPBarCheck(&gPlayerParty[slot], &sPartyMenuBoxes[slot]);
    }
}

static void DisplayPartyPokemonDescriptionData(u32 slot, u32 stringId)
{
    struct Pokemon *mon = &gPlayerParty[slot];

    sPartyMenuBoxes[slot].infoRects->blitFunc(sPartyMenuBoxes[slot].windowId, 0, 0, 0, 0, TRUE);
    DisplayPartyPokemonNickname(mon, &sPartyMenuBoxes[slot], 0);
    
    if (!GetMonData(mon, MON_DATA_IS_EGG))
    {
        DisplayPartyPokemonLevelCheck(mon, &sPartyMenuBoxes[slot], 0);
        DisplayPartyPokemonGenderBlitFunc(mon, &sPartyMenuBoxes[slot], 0);
    }
    DisplayPartyPokemonDescriptionText(stringId, &sPartyMenuBoxes[slot], 0);
}

static void DisplayPartyPokemonDataForChooseHalf(u32 slot)
{
    u32 i, maxBattlers;
    u8 *order = gSelectedOrderFromParty;
    struct Pokemon *mon = &gPlayerParty[slot];

    if (!GetBattleEntryEligibility(mon))
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE);
    else
    {
        if (gPartyMenu.chooseMonsBattleType == CHOOSE_MONS_FOR_UNION_ROOM_BATTLE)
            maxBattlers = 2;
        else
            maxBattlers = 3;
        
        for (i = 0; i < maxBattlers; ++i)
        {
            if (order[i] != 0 && (order[i] - 1) == slot)
            {
                DisplayPartyPokemonDescriptionData(slot, i + PARTYBOX_DESC_FIRST);
                return;
            }
        }
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_ABLE_3);
    }
}

static void DisplayPartyPokemonDataForWirelessMinigame(u32 slot)
{
    DisplayPartyPokemonDescriptionData(slot, IsMonAllowedInMinigame(slot) ? PARTYBOX_DESC_ABLE : PARTYBOX_DESC_NOT_ABLE);
}

// Returns TRUE if teaching move or cant evolve with item (i.e. description data is shown), FALSE otherwise
static bool32 DisplayPartyPokemonDataForTeachMoveOrEvolutionItem(u32 slot)
{
    switch (gPartyMenu.action)
    {
        case PARTY_ACTION_MOVE_TUTOR:
            gSpecialVar_Result = FALSE;
        
            if (!IsCapeBrinkTutorMove(gSpecialVar_0x8005))
            {
                DisplayPartyPokemonDataToTeachMove(slot, gSpecialVar_0x8005, FALSE);
                return TRUE;
            }
            break;
        case PARTY_ACTION_USE_ITEM:
        {
            u32 item = gSpecialVar_ItemId;
            
            switch (GetItemUseAnimFollowUpCBIdByItemType(item))
            {
                case ITEMUSE_FOLLOWUP_TM:
                    DisplayPartyPokemonDataToTeachMove(slot, ItemId_GetHoldEffectParam(item), TRUE);
                    return TRUE;
                case ITEMUSE_FOLLOWUP_EVOLUTION_ITEM:
                    if (GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG) || !GetEvolutionTargetSpecies(slot, EVO_MODE_ITEM_USE, item, NULL, TRUE))
                    {
                        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NO_USE);
                        return TRUE;
                    }
                    break;
            }
            break;
        }
    }
    return FALSE;
}

static void DisplayPartyPokemonDataToTeachMove(u32 slot, u32 move, bool32 isTM)
{
    switch (CanMonLearnTMOrMoveTutor(&gPlayerParty[slot], move, isTM))
    {
    case CANNOT_LEARN_MOVE:
    case CANNOT_LEARN_MOVE_IS_EGG:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_NOT_ABLE_2);
        break;
    case ALREADY_KNOWS_MOVE:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_LEARNED);
        break;
    default:
        DisplayPartyPokemonDescriptionData(slot, PARTYBOX_DESC_ABLE_2);
        break;
    }
}

static void DisplayPartyPokemonDataForMultiBattle(u32 slot)
{
    struct PartyMenuBox *menuBox = &sPartyMenuBoxes[slot];
    u8 actualSlot = slot - MULTI_PARTY_SIZE;

    if (!gMultiPartnerParty[actualSlot].species)
        DrawEmptySlot(menuBox->windowId);
    else
    {
        menuBox->infoRects->blitFunc(menuBox->windowId, 0, 0, 0, 0, FALSE);
        
        StringCopy(gStringVar1, gMultiPartnerParty[actualSlot].nickname);
        StringGet_Nickname(gStringVar1);
        if (StringLength(gStringVar1) <= 5)
            ConvertInternationalString(gStringVar1, 1);
        
        DisplayPartyPokemonBarDetail(menuBox->windowId, 0, gStringVar1, 0, menuBox->infoRects->dimensions);
        DisplayPartyPokemonLevel(gMultiPartnerParty[actualSlot].level, menuBox);
        DisplayPartyPokemonGender(gMultiPartnerParty[actualSlot].gender, gMultiPartnerParty[actualSlot].species, menuBox);
        DisplayPartyPokemonHP(gMultiPartnerParty[actualSlot].hp, gMultiPartnerParty[actualSlot].maxhp, menuBox);
        DisplayPartyPokemonMaxHP(gMultiPartnerParty[actualSlot].maxhp, menuBox);
        DisplayPartyPokemonHPBar(gMultiPartnerParty[actualSlot].hp, gMultiPartnerParty[actualSlot].maxhp, menuBox);
    }
}

static bool32 IsCapeBrinkTutorMove(u32 move)
{
    u32 i;
    
    for (i = 0; i < ARRAY_COUNT(gCapeBrinkCompatibleSpecies); i++)
    {
        if (move == gCapeBrinkCompatibleSpecies[i].move)
            return TRUE;
    }
    return FALSE;
}

static bool32 CanMonLearnTutorMove(struct Pokemon *mon, u32 move)
{
    u32 i, species = GetMonData(mon, MON_DATA_SPECIES);
    
    // Check Cape Brink moves
    for (i = 0; i < ARRAY_COUNT(gCapeBrinkCompatibleSpecies); i++)
    {
        if (move == gCapeBrinkCompatibleSpecies[i].move)
            return (species == gCapeBrinkCompatibleSpecies[i].species);
    }
    // Check species's tutor moves table
    return CanSpeciesLearnTutorMove(species, move);
}

static u32 CanMonLearnTMOrMoveTutor(struct Pokemon *mon, u32 move, bool32 isTM)
{
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return CANNOT_LEARN_MOVE_IS_EGG;
    
    if (isTM)
    {
        if (!CanMonLearnTM(mon, move))
            return CANNOT_LEARN_MOVE;
    }
    else
    {
        if (!CanMonLearnTutorMove(mon, move))
            return CANNOT_LEARN_MOVE;
    }
    
    if (FindMoveSlotInMoveset(mon, move) != MAX_MON_MOVES)
        return ALREADY_KNOWS_MOVE;
    
    return CAN_LEARN_MOVE;
}

///////////////////
// PARTY SPRITES //
///////////////////

static void CreatePartyMonSprites(u32 slot)
{
    u8 actualSlot;

    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE && slot >= MULTI_PARTY_SIZE)
    {
        actualSlot = slot - MULTI_PARTY_SIZE;
        
        if (gMultiPartnerParty[actualSlot].species)
        {
            CreatePartyMonIconSpriteParameterized(gMultiPartnerParty[actualSlot].species, &sPartyMenuBoxes[slot], 0);
            CreatePartyMonHeldItemSpriteParameterized(slot, gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].heldItem, &sPartyMenuBoxes[slot]);
            CreatePartyMonPokeballSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].pokeball, &sPartyMenuBoxes[slot]);
            CreatePartyMonStatusSpriteParameterized(gMultiPartnerParty[actualSlot].species, gMultiPartnerParty[actualSlot].hp == 0 ? AILMENT_FNT : GetAilmentFromStatus(gMultiPartnerParty[actualSlot].status.id), &sPartyMenuBoxes[slot]);
        }
    }
    else if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES))
    {
        CreatePartyMonIconSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot], slot);
        CreatePartyMonHeldItemSprite(slot, &gPlayerParty[slot], &sPartyMenuBoxes[slot]);
        CreatePartyMonPokeballSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot]);
        CreatePartyMonStatusSprite(&gPlayerParty[slot], &sPartyMenuBoxes[slot]);
    }
}

static bool32 CreatePartyMonSpritesLoop(void)
{
    CreatePartyMonSprites(sPartyMenuInternal->data[0]);
    
    if (++sPartyMenuInternal->data[0] == PARTY_SIZE)
        return TRUE;
    else
        return FALSE;
}

static void CreatePartyMonIconSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox, u32 slot)
{
    CreatePartyMonIconSpriteParameterized(GetMonData(mon, MON_DATA_SPECIES2), menuBox, 1);
    UpdatePartyMonHPBar(menuBox->monSpriteId, mon);
}

static void CreatePartyMonIconSpriteParameterized(u32 species, struct PartyMenuBox *menuBox, u32 priority)
{
    if (species)
    {
        menuBox->monSpriteId = CreateMonIcon(species, SpriteCB_MonIcon, menuBox->spriteCoords[0], menuBox->spriteCoords[1], 4);
        gSprites[menuBox->monSpriteId].oam.priority = priority;
    }
}

static void AnimateSelectedPartyIcon(u32 spriteId, u32 animNum)
{
    gSprites[spriteId].data[0] = 0;
    
    if (animNum == 0)
    {
        if (gSprites[spriteId].x == 16)
        {
            gSprites[spriteId].x2 = 0;
            gSprites[spriteId].y2 = -4;
        }
        else
        {
            gSprites[spriteId].x2 = -4;
            gSprites[spriteId].y2 = 0;
        }
        gSprites[spriteId].callback = SpriteCB_UpdatePartyMonIcon;
    }
    else
    {
        gSprites[spriteId].x2 = 0;
        gSprites[spriteId].y2 = 0;
        gSprites[spriteId].callback = SpriteCB_BouncePartyMonIcon;
    }
}

static void SpriteCB_BouncePartyMonIcon(struct Sprite *sprite)
{
    u32 animCmd = UpdateMonIconFrame(sprite);

    if (animCmd != 0)
    {
        if (animCmd & 1) // % 2 also matches
            sprite->y2 = -3;
        else
            sprite->y2 = 1;
    }
}

static void SpriteCB_UpdatePartyMonIcon(struct Sprite *sprite)
{
    UpdateMonIconFrame(sprite);
}

static void UpdatePartyMonIconSpecies(struct PartyMenuBox *menuBox, u32 species)
{
    u32 priority = gSprites[menuBox->monSpriteId].oam.priority;
    
    DestroyMonIcon(&gSprites[menuBox->monSpriteId]);
    CreatePartyMonIconSpriteParameterized(species, menuBox, priority);
}

void UpdateCurrentPartyMonIconSpecies(u32 species)
{
    UpdatePartyMonIconSpecies(&sPartyMenuBoxes[gPartyMenu.slotId], species);
}

static void CreatePartyMonHeldItemSprite(u32 slot, struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    CreatePartyMonHeldItemSpriteParameterized(slot, GetMonData(mon, MON_DATA_SPECIES), GetMonData(mon, MON_DATA_HELD_ITEM), menuBox);
}

#define GET_ITEM_SPRITE_TAG(slot) (0xD750 + slot)

static void CreatePartyMonHeldItemSpriteParameterized(u32 slot, u32 species, u32 item, struct PartyMenuBox *menuBox)
{
    if (species)
    {
        u32 tag = GET_ITEM_SPRITE_TAG(slot);
        
        menuBox->itemSpriteId = AddItemIconObjectWithCustomObjectTemplate(&sSpriteTemplate_ItemIcon, tag, tag, item);
        gSprites[menuBox->itemSpriteId].x = menuBox->spriteCoords[2];
        gSprites[menuBox->itemSpriteId].y = menuBox->spriteCoords[3];
        gSprites[menuBox->itemSpriteId].invisible = (item == ITEM_NONE);
        gSprites[menuBox->itemSpriteId].oam.priority = gSprites[menuBox->monSpriteId].oam.priority;
    }
}

static void DestroyPartyMonHeldItemSprite(u32 slot, struct PartyMenuBox *menuBox)
{
    u32 tag = GET_ITEM_SPRITE_TAG(slot);
    DestroyItemIconObj(&gSprites[menuBox->itemSpriteId], tag, tag);
}

#undef GET_ITEM_SPRITE_TAG

static void CreateHeldItemSpriteForTrade(u32 spriteId, bool32 isMail)
{
    u32 newSpriteId = Create8x8SymbolSprite(250, 170, gSprites[spriteId].subpriority - 1, SYMBOL_HELDITEM + isMail);
    
    gSprites[newSpriteId].x2 = 4;
    gSprites[newSpriteId].y2 = 10;
    gSprites[newSpriteId].oam.priority = 1;
    gSprites[newSpriteId].data[7] = spriteId;
    gSprites[newSpriteId].callback = SpriteCB_HeldItem;
    gSprites[newSpriteId].callback(&gSprites[newSpriteId]);
}

void DrawHeldItemIconsForTrade(u8 *partyCounts, u8 *partySpriteIds, u32 whichParty)
{
    u32 i, addr = whichParty == TRADE_PLAYER ? 0 : PARTY_SIZE;
    struct Pokemon *party = whichParty == TRADE_PLAYER ? gPlayerParty : gEnemyParty;
    
    for (i = 0; i < partyCounts[whichParty]; i++)
    {
        u32 item = GetMonData(&party[i], MON_DATA_HELD_ITEM);
        
        if (item)
            CreateHeldItemSpriteForTrade(partySpriteIds[i + addr], ItemIsMail(item));
    }
}

static void SpriteCB_HeldItem(struct Sprite *sprite)
{
    u32 otherSpriteId = sprite->data[7];

    if (gSprites[otherSpriteId].invisible)
        sprite->invisible = TRUE;
    else
    {
        sprite->invisible = FALSE;
        sprite->x = gSprites[otherSpriteId].x + gSprites[otherSpriteId].x2;
        sprite->y = gSprites[otherSpriteId].y + gSprites[otherSpriteId].y2;
    }
}

#define tClosePartyMenu data[0]
#define tIsMovingItem   data[1]

static void Task_UpdateHeldItemSprites_Step(u32 taskId)
{
    CreatePartyMonHeldItemSprite(gPartyMenu.slotId, &gPlayerParty[gPartyMenu.slotId], &sPartyMenuBoxes[gPartyMenu.slotId]);
    
    if (gTasks[taskId].tIsMovingItem)
        CreatePartyMonHeldItemSprite(gPartyMenu.slotId2, &gPlayerParty[gPartyMenu.slotId2], &sPartyMenuBoxes[gPartyMenu.slotId2]);
    
    if (gTasks[taskId].tClosePartyMenu)
        Task_ClosePartyMenu(taskId);
    else
        Task_ReturnToChooseMonAfterText(taskId);
}

static void Task_UpdateHeldItemSprite(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        DestroyPartyMonHeldItemSprite(gPartyMenu.slotId, &sPartyMenuBoxes[gPartyMenu.slotId]);
        
        gTasks[taskId].tIsMovingItem = FALSE;
        gTasks[taskId].tClosePartyMenu = FALSE;
        gTasks[taskId].func = Task_UpdateHeldItemSprites_Step;
    }
}

static void Task_UpdateHeldItemSpriteAndClosePartyMenu(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        DestroyPartyMonHeldItemSprite(gPartyMenu.slotId, &sPartyMenuBoxes[gPartyMenu.slotId]);
        
        gTasks[taskId].tIsMovingItem = FALSE;
        gTasks[taskId].tClosePartyMenu = TRUE;
        gTasks[taskId].func = Task_UpdateHeldItemSprites_Step;
    }
}

static void Task_UpdateHeldItemSpritesAfterMoveItems(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        DestroyPartyMonHeldItemSprite(gPartyMenu.slotId, &sPartyMenuBoxes[gPartyMenu.slotId]);
        DestroyPartyMonHeldItemSprite(gPartyMenu.slotId2, &sPartyMenuBoxes[gPartyMenu.slotId2]);
        
        gTasks[taskId].tIsMovingItem = TRUE;
        gTasks[taskId].tClosePartyMenu = FALSE;
        gTasks[taskId].func = Task_UpdateHeldItemSprites_Step;
    }
}

#undef tClosePartyMenu
#undef tIsMovingItem

static inline u32 CreatePartyMonStatusSpriteInternal(struct PartyMenuBox *menuBox)
{
    return CreateSprite(&gSpriteTemplate_StatusIcons, menuBox->spriteCoords[4], menuBox->spriteCoords[5], 0);
}

static void CreatePartyMonStatusSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
    {
        menuBox->statusSpriteId = CreatePartyMonStatusSpriteInternal(menuBox);
        SetPartyMonAilmentGfx(mon, menuBox);
    }
}

static void CreatePartyMonStatusSpriteParameterized(u32 species, u32 status, struct PartyMenuBox *menuBox)
{
    if (species)
    {
        menuBox->statusSpriteId = CreatePartyMonStatusSpriteInternal(menuBox);
        UpdatePartyMonAilmentGfx(status, menuBox);
        gSprites[menuBox->statusSpriteId].oam.priority = 0;
    }
}

static void LoadPokeballSpriteGfx(u32 pokeball)
{
    struct CompressedSpriteSheet spriteSheet = {
        .data = GetPartyMenuPokeballIconGfx(pokeball),
        .size = 0x400,
        .tag = TAG_POKEBALL_ICON + pokeball
    };
    LoadCompressedSpriteSheet(&spriteSheet);
}

static u32 CreatePokeballSprite(u32 pokeball, u32 x, u32 y)
{
    struct SpriteTemplate template = sSpriteTemplate_MenuPokeball;
    
    template.tileTag = TAG_POKEBALL_ICON + pokeball;
    template.paletteTag += GetPartyMenuPokeballIconPaletteIndex(pokeball);
    
    return CreateSprite(&template, x, y, 8);
}

static void LoadPartyMenuPokeballGfx(void)
{
    u32 i;
    
    LoadPokeballSpriteGfx(ITEM_TO_BALL(ITEM_POKE_BALL));
    LoadCompressedSpriteSheet(&sSpriteSheet_MenuPokeballSmall);
    
    for (i = 0; i < ARRAY_COUNT(sSpritePalettes_MenuPokeball); i++)
        LoadCompressedSpritePalette(&sSpritePalettes_MenuPokeball[i]);
}

// For Cancel when Confirm isnt present
static u32 CreatePokeballButtonSprite(u32 x, u32 y)
{
    u32 spriteId = CreatePokeballSprite(ITEM_TO_BALL(ITEM_POKE_BALL), x, y);
    gSprites[spriteId].oam.priority = 2;
    return spriteId;
}

// For Confirm and Cancel when both are present
static inline u32 CreateSmallPokeballButtonSprite(u32 x, u32 y)
{
    return CreateSprite(&sSpriteTemplate_MenuPokeballSmall, x, y, 8);
}

static void DrawCancelConfirmButtons(void)
{
    CopyToBgTilemapBufferRect_ChangePalette(1, sConfirmButton_Tilemap, 23, 16, 7, 2, 17);
    CopyToBgTilemapBufferRect_ChangePalette(1, sCancelButton_Tilemap, 23, 18, 7, 2, 17);
    ScheduleBgCopyTilemapToVram(1);
}

static void CreateCancelConfirmPokeballSprites(void)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_MULTI_SHOWCASE)
    {
        // The showcase has no Cancel/Confirm buttons
        FillBgTilemapBufferRect(1, 14, 23, 17, 7, 2, 1);
    }
    else
    {
        if (sPartyMenuInternal->chooseHalf)
        {
            sPartyMenuInternal->spriteIdConfirmPokeball = CreateSmallPokeballButtonSprite(0xBF, 0x88);
            DrawCancelConfirmButtons();
            sPartyMenuInternal->spriteIdCancelPokeball = CreateSmallPokeballButtonSprite(0xBF, 0x98);
        }
        else
            sPartyMenuInternal->spriteIdCancelPokeball = CreatePokeballButtonSprite(198, 148);

        AnimatePartySlot(gPartyMenu.slotId, 1);
    }
}

static u32 CreatePartyMonPokeballSpriteInternal(u32 pokeball, struct PartyMenuBox *menuBox)
{
    if (GetSpriteTileStartByTag(TAG_POKEBALL_ICON + pokeball) == 0xFFFF)
        LoadPokeballSpriteGfx(pokeball);

    return CreatePokeballSprite(pokeball, menuBox->spriteCoords[6], menuBox->spriteCoords[7]);
}

static void CreatePartyMonPokeballSprite(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    if (GetMonData(mon, MON_DATA_SPECIES))
        menuBox->pokeballSpriteId = CreatePartyMonPokeballSpriteInternal(GetMonData(mon, MON_DATA_POKEBALL), menuBox);
}

static void CreatePartyMonPokeballSpriteParameterized(u32 species, u32 pokeball, struct PartyMenuBox *menuBox)
{
    if (species)
    {
        menuBox->pokeballSpriteId = CreatePartyMonPokeballSpriteInternal(pokeball, menuBox);
        gSprites[menuBox->pokeballSpriteId].oam.priority = 0;
    }
}

void LoadPartyMenuAilmentGfx(void)
{
    LoadCompressedSpriteSheet(&sSpriteSheet_StatusIcons);
    LoadCompressedSpritePalette(&sSpritePalette_StatusIcons);
}

static void UpdatePartyPokemonAilmentGfxAndLevelCheck(struct Pokemon *mon, u32 slot)
{
    struct PartyMenuBox *menuBox = &sPartyMenuBoxes[slot];
    
    SetPartyMonAilmentGfx(mon, menuBox);
    
    if (gSprites[menuBox->statusSpriteId].invisible)
        DisplayPartyPokemonLevelCheck(mon, menuBox, 1);
}

static void SetPartyMonAilmentGfx(struct Pokemon *mon, struct PartyMenuBox *menuBox)
{
    UpdatePartyMonAilmentGfx(GetMonAilment(mon), menuBox);
}

static void UpdatePartyMonAilmentGfx(u32 status, struct PartyMenuBox *menuBox)
{
    switch (status)
    {
    case AILMENT_NONE:
    case AILMENT_PKRS:
        gSprites[menuBox->statusSpriteId].invisible = TRUE;
        break;
    default:
        StartSpriteAnim(&gSprites[menuBox->statusSpriteId], status - 1);
        gSprites[menuBox->statusSpriteId].invisible = FALSE;
        break;
    }
}

static void UpdateMonDisplayInfoAfterLevelUp(u32 slot, struct Pokemon *mon)
{
    struct PartyMenuBox *menuBox = &sPartyMenuBoxes[slot];
    
    DisplayPartyPokemonHPCheck(mon, menuBox, 1);
    DisplayPartyPokemonMaxHPCheck(mon, menuBox, 1);
    DisplayPartyPokemonHPBarCheck(mon, menuBox);
    UpdatePartyMonHPBar(menuBox->monSpriteId, mon);
    AnimatePartySlot(slot, 1);
    ScheduleBgCopyTilemapToVram(0);
}

///////////////////////
// UTILITY FUNCTIONS //
///////////////////////

static struct Pokemon* GetBaseMonForFusedSpecies(void)
{
    return &gSaveBlock1Ptr->fusions[gSpecialVar_0x8001];
}

void UpdatePartyAfterPokemonFusion(void)
{
    *GetBaseMonForFusedSpecies() = gPlayerParty[gPartyMenu.slotId2];
    ZeroMonData(&gPlayerParty[gPartyMenu.slotId2]);
    FillWindowPixelBuffer(sPartyMenuBoxes[gPartyMenu.slotId2].windowId, PIXEL_FILL(0));
    CopyWindowToVram(sPartyMenuBoxes[gPartyMenu.slotId2].windowId, COPYWIN_BOTH);
    PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
    RenderPartyMenuBox(gPartyMenu.slotId2);
    DestroySprite(&gSprites[sPartyMenuBoxes[gPartyMenu.slotId2].pokeballSpriteId]);
    DestroyPartyMonHeldItemSprite(gPartyMenu.slotId2, &sPartyMenuBoxes[gPartyMenu.slotId2]);
    DestroyMonIcon(&gSprites[sPartyMenuBoxes[gPartyMenu.slotId2].monSpriteId]);
    DestroySprite(&gSprites[sPartyMenuBoxes[gPartyMenu.slotId2].statusSpriteId]);
    CompactPartySlots();
}

void CreatePartyMonAfterDefusing(void)
{
    struct Pokemon *baseMon = GetBaseMonForFusedSpecies();
    gPlayerParty[gPlayerPartyCount] = *baseMon;
    memset(baseMon, 0, sizeof(*baseMon));
    CreatePartyMonSprites(gPlayerPartyCount);
    RenderPartyMenuBox(gPlayerPartyCount);
}

static inline bool32 IsMultiPartnerSlot(u32 slot)
{
    return (slot == 1 || slot == 4 || slot == 5);
}

static bool32 SelectedPartnerSlotInMulti(u32 slot)
{
    if ((gBattleTypeFlags & BATTLE_TYPE_MULTI) && IsMultiPartnerSlot(slot))
        return TRUE;
    return FALSE;
}

static u32 GetPartyLayoutFromBattleType(void)
{
    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
        return PARTY_LAYOUT_MULTI;
    else if (!(gBattleTypeFlags & BATTLE_TYPE_DOUBLE) || (gBattleTypeFlags & BATTLE_TYPE_TWO_VS_ONE))
        return PARTY_LAYOUT_SINGLE;
    else
        return PARTY_LAYOUT_DOUBLE;
}

void SwapPartyPokemon(struct Pokemon *mon1, struct Pokemon *mon2)
{
    struct Pokemon *buffer = Alloc(sizeof(struct Pokemon));
    *buffer = *mon1;
    *mon1 = *mon2;
    *mon2 = *buffer;
    Free(buffer);
}

static void GiveItemToMon(struct Pokemon *mon, u32 item)
{
    if (ItemIsMail(item))
    {
        if (GiveMailToMon(mon, item) == 0xFF)
            return;
    }
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
}

static u32 TryTakeMonItem(struct Pokemon *mon, u32 item)
{
    if (!item)
        return 0;
    else if (!AddBagItem(item, 1))
        return 1;
    
    item = ITEM_NONE;
    SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    
    return 2;
}

u32 GetCursorSelectionMonId(void)
{
    return gPartyMenu.slotId;
}

void IsSelectedMonEgg(void)
{
    if (GetMonData(&gPlayerParty[gSpecialVar_0x8004], MON_DATA_IS_EGG))
        gSpecialVar_Result = TRUE;
    else
        gSpecialVar_Result = FALSE;
}

u32 GetPartyMenuType(void)
{
    return gPartyMenu.menuType;
}

static s8 *GetCurrentPartySlotPtr(void)
{
    if (gPartyMenu.action == PARTY_ACTION_SWITCH || gPartyMenu.action == PARTY_ACTION_SOFTBOILED)
        return &gPartyMenu.slotId2;
    else
        return &gPartyMenu.slotId;
}

static void PartyMenuDisplayYesNoMenu(void)
{
    CreateYesNoMenu(&sPartyMenuYesNoWindowTemplate, 2, 0, 2, 0x4F, 13, 0);
}

static void ResetMedicineItemData(u32 initialLevel)
{
    memset(&sMedicineItemData, 0, sizeof(sMedicineItemData));
    sMedicineItemData.oldHP = -1;
    sMedicineItemData.initialLevel = initialLevel;
    sMedicineItemData.savedItemUseCB = gItemUseCB;
}

static void CB2_SetUpExitToBattleScreen(void)
{
    CB2_SetUpReshowBattleScreenAfterMenu();
    SetMainCallback2(ReshowBattleScreenAfterMenu);
}

u32 GetAilmentFromStatus(u32 statusId)
{
    if (statusId)
        return gNonVolatileStatusConditions[statusId - 1].ailmentId;
    return AILMENT_NONE;
}

static u32 GetMonAilment(struct Pokemon *mon)
{
    u32 ailment;

    if (!GetMonData(mon, MON_DATA_HP))
        return AILMENT_FNT;
    
    ailment = GetAilmentFromStatus(GetMonData(mon, MON_DATA_STATUS_ID));
    if (ailment != AILMENT_NONE)
        return ailment;
    
    if (CheckPartyPokerus(mon, 0))
        return AILMENT_PKRS;
    
    return AILMENT_NONE;
}

static bool32 IsMonAllowedInMinigame(u32 slot)
{
    if (!((gPartyMenu.data1 >> slot) & 1))
        return FALSE;
    return TRUE;
}

static u32 CreateLevelUpStatsWindow(void)
{
    sPartyMenuInternal->windowId[0] = AddWindow(&sLevelUpStatsWindowTemplate);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[0], FALSE, 0x4F, 13);
    return sPartyMenuInternal->windowId[0];
}

static void RemoveLevelUpStatsWindow(void)
{
    ClearWindowTilemap(sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
}

static void DisplayLevelUpStatsPg1(u32 taskId)
{
    s16 *arrayPtr = sPartyMenuInternal->data;
    u32 windowIdArrayId = NUM_STATS + NUM_STATS;
    
    arrayPtr[windowIdArrayId] = CreateLevelUpStatsWindow();
    DrawLevelUpWindowPg1(arrayPtr[windowIdArrayId], arrayPtr, &arrayPtr[NUM_STATS], 1, 2, 3);
    CopyWindowToVram(arrayPtr[windowIdArrayId], COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(2);
}

static void Task_DisplayLevelUpStatsPg1(u32 taskId)
{
    if (WaitFanfare(FALSE) && !IsPartyMenuTextPrinterActive() && (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON)))
    {
        PlaySE(SE_SELECT);
        DisplayLevelUpStatsPg1(taskId);
        gTasks[taskId].func = Task_DisplayLevelUpStatsPg2;
    }
}

static void DisplayLevelUpStatsPg2(u32 taskId)
{
    s16 *arrayPtr = sPartyMenuInternal->data;
    u32 windowIdArrayId = NUM_STATS + NUM_STATS;

    DrawLevelUpWindowPg2(arrayPtr[windowIdArrayId], &arrayPtr[NUM_STATS], 1, 2, 3);
    CopyWindowToVram(arrayPtr[windowIdArrayId], COPYWIN_GFX);
    ScheduleBgCopyTilemapToVram(2);
}

static void Task_DisplayLevelUpStatsPg2(u32 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DisplayLevelUpStatsPg2(taskId);
        ++sMedicineItemData.initialLevel;
        gTasks[taskId].func = Task_TryLearnNewMoves;
    }
}

static void Task_TryLearnNewMoves(u32 taskId)
{
    u32 ret;

    if (WaitFanfare(0) && (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON)))
    {
        RemoveLevelUpStatsWindow();
        
        for (; sMedicineItemData.initialLevel <= sMedicineItemData.finalLevel; sMedicineItemData.initialLevel++)
        {
            SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_LEVEL, &sMedicineItemData.initialLevel);
            ret = MonTryLearningNewMove(&gPlayerParty[gPartyMenu.slotId], TRUE);
            gPartyMenu.learnMoveState = 1;
            
            switch (ret)
            {
                case MON_DONT_FIND_MOVE_TO_LEARN:
                    if (sMedicineItemData.initialLevel >= sMedicineItemData.finalLevel)
                        PartyMenuTryEvolution(taskId);
                    break;
                case MON_HAS_MAX_MOVES:
                    DisplayMonNeedsToReplaceMove(taskId);
                    break;
                case MON_ALREADY_KNOWS_MOVE:
                    gTasks[taskId].func = Task_TryLearningNextMove;
                    break;
                default:
                    DisplayMonLearnedMove(taskId, gMoveToLearn);
                    break;
            }
            if (ret != MON_DONT_FIND_MOVE_TO_LEARN)
                break;
        }
    }
}

static void Task_TryLearningNextMove(u32 taskId)
{
    u32 ret;
    
    for (; sMedicineItemData.initialLevel <= sMedicineItemData.finalLevel; sMedicineItemData.initialLevel++)
    {
        SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_LEVEL, &sMedicineItemData.initialLevel);
        ret = MonTryLearningNewMove(&gPlayerParty[gPartyMenu.slotId], FALSE);
        
        switch (ret)
        {
            case MON_DONT_FIND_MOVE_TO_LEARN:
                if (sMedicineItemData.initialLevel >= sMedicineItemData.finalLevel)
                    PartyMenuTryEvolution(taskId);
                break;
            case MON_HAS_MAX_MOVES:
                DisplayMonNeedsToReplaceMove(taskId);
                break;
            case MON_ALREADY_KNOWS_MOVE:
                gTasks[taskId].func = Task_TryLearningNextMove;
                return;
            default:
                DisplayMonLearnedMove(taskId, gMoveToLearn);
                break;
        }
        if (ret != MON_DONT_FIND_MOVE_TO_LEARN)
            break;
    }
}

static void Task_TryLearnPostFormeChangeMove(u32 taskId)
{
    u32 i, movePos, replaceMove, replaceMove2;
    struct Pokemon *mon;
    
    if (!IsPartyMenuTextPrinterActive())
    {
        mon = &gPlayerParty[gPartyMenu.slotId];
        replaceMove = MOVE_NONE;
        replaceMove2 = MOVE_NONE;
        gMoveToLearn = MOVE_NONE;
        
        gPartyMenuUseExitCallback = FALSE;
        
        for (i = 0; i < ARRAY_COUNT(sFormChangeMoves); i++)
        {
            if (GetMonData(mon, MON_DATA_SPECIES) == sFormChangeMoves[i].species)
            {
                gMoveToLearn = sFormChangeMoves[i].moveToLearn;
                replaceMove = sFormChangeMoves[i].replaceMove1;
                replaceMove2 = sFormChangeMoves[i].replaceMove2;
                break;
            }
        }

        if (gMoveToLearn)
        {
            if (replaceMove)
            {
                movePos = FindMoveSlotInMoveset(mon, replaceMove);
                
                if (movePos < MAX_MON_MOVES)
                {
                    SetMonMoveSlot(mon, gMoveToLearn, movePos);
                    DisplayMonLearnedMove(taskId, gMoveToLearn);
                    return;
                }
            }
            if (replaceMove2)
            {
                movePos = FindMoveSlotInMoveset(mon, replaceMove2);
                
                if (movePos < MAX_MON_MOVES)
                {
                    SetMonMoveSlot(mon, gMoveToLearn, movePos);
                    DisplayMonLearnedMove(taskId, gMoveToLearn);
                    return;
                }
            }
            movePos = FindMoveSlotInMoveset(mon, MOVE_NONE); // Find first free slot
            
            if (movePos < MAX_MON_MOVES)
            {
                SetMonMoveSlot(mon, gMoveToLearn, movePos);
                DisplayMonLearnedMove(taskId, gMoveToLearn);
                return;
            }
            DisplayMonNeedsToReplaceMove(taskId);
        }
        else
        {
            if (replaceMove)
            {
                movePos = FindMoveSlotInMoveset(mon, replaceMove);
                if (movePos < MAX_MON_MOVES)
                    DeleteMonMove(mon, movePos);
            }
            if (replaceMove2)
            {
                movePos = FindMoveSlotInMoveset(mon, replaceMove2);
                if (movePos < MAX_MON_MOVES)
                    DeleteMonMove(mon, movePos);
            }
            Task_ClosePartyMenuAfterText(taskId);
        }
    }
}

static void PartyMenuTryEvolution(u32 taskId)
{
    u32 targetSpecies = GetEvolutionTargetSpecies(gPartyMenu.slotId, EVO_MODE_NORMAL, ITEM_NONE, NULL, FALSE);
    
    sMedicineItemData.initialLevel = sMedicineItemData.finalLevel = 0;
    
    if (targetSpecies)
    {
        FreePartyPointers();
        gCB2_AfterEvolution = gPartyMenu.exitCallback;
        BeginEvolutionScene(&gPlayerParty[gPartyMenu.slotId], targetSpecies, TASK_BIT_CAN_STOP, gPartyMenu.slotId);
        DestroyTask(taskId);
    }
    else
        SetMedicineItemFunc(taskId);
}

static bool32 HasPartySlotAlreadyBeenSelected(u32 slot)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(gSelectedOrderFromParty); ++i)
    {
        if (gSelectedOrderFromParty[i] == slot)
            return TRUE;
    }
    return FALSE;
}

// Returns where the mon is eligible or not to a half party's battle
static bool32 GetBattleEntryEligibility(struct Pokemon *mon)
{
    if (GetMonData(mon, MON_DATA_IS_EGG))
        return FALSE;
    
    switch (gPartyMenu.chooseMonsBattleType)
    {
        case CHOOSE_MONS_FOR_UNION_ROOM_BATTLE:
            if (GetMonData(mon, MON_DATA_LEVEL) > 30)
                return FALSE;
            break;
        case CHOOSE_MONS_FOR_CABLE_CLUB_BATTLE:
            if (!GetMonData(mon, MON_DATA_HP))
                return FALSE;
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void ClearSelectedPartyOrder(void)
{
    memset(gSelectedOrderFromParty, 0, sizeof(gSelectedOrderFromParty));
}

// Unused
static void FieldCallback_Waterfall(void)
{
    gFieldEffectArguments[0] = GetCursorSelectionMonId();
    FieldEffectStart(FLDEFF_USE_WATERFALL);
}

// Unused
static bool32 SetUpFieldMove_Waterfall(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    
    if (MetatileBehavior_IsWaterfall(MapGridGetMetatileBehaviorAt(x, y)) && IsPlayerSurfingNorth())
    {
        gFieldCallback2 = FieldCallback_PrepareFadeInFromMenu;
        gPostMenuFieldCallback = FieldCallback_Waterfall;
        return TRUE;
    }
    return FALSE;
}

//////////////////
// BOX PALETTES //
//////////////////

// 0 - normal palette, 1 - selected slot palette
void AnimatePartySlot(u32 slot, u32 animNum)
{
    u32 spriteId;

    switch (slot)
    {
    default:
        if (GetMonData(&gPlayerParty[slot], MON_DATA_SPECIES))
        {
            LoadPartyBoxPalette(&sPartyMenuBoxes[slot], GetPartyBoxPaletteFlags(slot, animNum));
            AnimateSelectedPartyIcon(sPartyMenuBoxes[slot].monSpriteId, animNum);
            StartSpriteAnim(&gSprites[sPartyMenuBoxes[slot].pokeballSpriteId], animNum);
        }
        return;
    case PARTY_SIZE: // Confirm
        SetBgTilemapPalette(1, 23, 16, 7, 2, animNum == 0 ? 1 : 2);
        spriteId = sPartyMenuInternal->spriteIdConfirmPokeball;
        break;
    case PARTY_SIZE + 1: // Cancel
        // The position of the Cancel button changes if Confirm is present
        if (!sPartyMenuInternal->chooseHalf)
            SetBgTilemapPalette(1, 23, 17, 7, 2, animNum == 0 ? 1 : 2);
        else
            SetBgTilemapPalette(1, 23, 18, 7, 2, animNum == 0 ? 1 : 2);
        
        spriteId = sPartyMenuInternal->spriteIdCancelPokeball;
        break;
    }
    StartSpriteAnim(&gSprites[spriteId], animNum);
    ScheduleBgCopyTilemapToVram(1);
}

static u32 GetPartyBoxPaletteFlags(u32 slot, u32 animNum)
{
    u32 palFlags = 0;

    if (animNum == 1)
        palFlags |= PARTY_PAL_SELECTED;
    
    if (GetMonData(&gPlayerParty[slot], MON_DATA_HP) == 0)
        palFlags |= PARTY_PAL_FAINTED;
    
    if (gPartyMenu.layout == PARTY_LAYOUT_MULTI && IsMultiPartnerSlot(slot))
        palFlags |= PARTY_PAL_MULTI_ALT;
    
    if (gPartyMenu.action == PARTY_ACTION_SWITCHING)
        palFlags |= PARTY_PAL_SWITCHING;
    
    if (gPartyMenu.action == PARTY_ACTION_SWITCH)
    {
        if (slot == gPartyMenu.slotId || slot == gPartyMenu.slotId2)
            palFlags |= PARTY_PAL_TO_SWITCH;
    }
    if (gPartyMenu.action == PARTY_ACTION_SOFTBOILED && slot == gPartyMenu.slotId)
        palFlags |= PARTY_PAL_TO_SOFTBOIL;
    
    return palFlags;
}

static void PartyPaletteBufferCopy(u32 offset)
{
    offset *= 16;
    CpuCopy16(&gPlttBufferUnfaded[0x30], &gPlttBufferUnfaded[offset], 32);
    CpuCopy16(&gPlttBufferUnfaded[0x30], &gPlttBufferFaded[offset], 32);
}

static u16 *GetPartyMenuPalBufferPtr(u32 paletteId)
{
    return &sPartyMenuInternal->palBuffer[paletteId];
}

static void LoadPartyBoxPaletteLoader(const u8 *paletteIds, const u8 *paletteOffsets, u32 palNum)
{
    LoadPalette(GetPartyMenuPalBufferPtr(paletteIds[0]), paletteOffsets[0] + palNum, 2);
    LoadPalette(GetPartyMenuPalBufferPtr(paletteIds[1]), paletteOffsets[1] + palNum, 2);
    LoadPalette(GetPartyMenuPalBufferPtr(paletteIds[2]), paletteOffsets[2] + palNum, 2);
}

static void LoadPartyBoxPalette(struct PartyMenuBox *menuBox, u32 palFlags)
{
    u32 palNum = GetWindowAttribute(menuBox->windowId, WINDOW_PALETTE_NUM) * 16;

    if (palFlags & PARTY_PAL_TO_SOFTBOIL)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2, palNum);
        }
        else
        {
            LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds2, sPartyBoxPalOffsets2, palNum);
        }
    }
    else if (palFlags & PARTY_PAL_SWITCHING)
    {
        LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1, palNum);
        LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds2, sPartyBoxPalOffsets2, palNum);
    }
    else if (palFlags & PARTY_PAL_TO_SWITCH)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2, palNum);
        }
        else
        {
            LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds1, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxSelectedForActionPalIds2, sPartyBoxPalOffsets2, palNum);
        }
    }
    else if (palFlags & PARTY_PAL_FAINTED)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionFaintedPalIds, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2, palNum);
        }
        else
        {
            LoadPartyBoxPaletteLoader(sPartyBoxFaintedPalIds1, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxFaintedPalIds2, sPartyBoxPalOffsets2, palNum);
        }
    }
    else if (palFlags & PARTY_PAL_MULTI_ALT)
    {
        if (palFlags & PARTY_PAL_SELECTED)
        {
            LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionMultiPalIds, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2, palNum);
        }
        else
        {
            LoadPartyBoxPaletteLoader(sPartyBoxMultiPalIds1, sPartyBoxPalOffsets1, palNum);
            LoadPartyBoxPaletteLoader(sPartyBoxMultiPalIds2, sPartyBoxPalOffsets2, palNum);
        }
    }
    else if (palFlags & PARTY_PAL_SELECTED)
    {
        LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionPalIds1, sPartyBoxPalOffsets1, palNum);
        LoadPartyBoxPaletteLoader(sPartyBoxCurrSelectionPalIds2, sPartyBoxPalOffsets2, palNum);
    }
    else
    {
        LoadPartyBoxPaletteLoader(sPartyBoxEmptySlotPalIds1, sPartyBoxPalOffsets1, palNum);
        LoadPartyBoxPaletteLoader(sPartyBoxEmptySlotPalIds2, sPartyBoxPalOffsets2, palNum);
    }
}

/////////////////
// INPUT TASKS //
/////////////////

static void MoveCursorToConfirm(void)
{
    AnimatePartySlot(gPartyMenu.slotId, 0);
    gPartyMenu.slotId = PARTY_SIZE;
    AnimatePartySlot(gPartyMenu.slotId, 1);
}

void Task_HandleChooseMonInput(u32 taskId)
{
    if (!gPaletteFade.active && !sub_80BF748())
    {
        s8 *slotPtr = GetCurrentPartySlotPtr();

        switch (PartyMenuButtonHandler(slotPtr))
        {
        case 1: // Selected mon
            HandleChooseMonSelection(taskId, slotPtr);
            break;
        case 2: // Selected Cancel
            HandleChooseMonCancel(taskId, slotPtr);
            break;
        case 8: // Start button
            if (sPartyMenuInternal->chooseHalf)
            {
                PlaySE(SE_SELECT);
                MoveCursorToConfirm();
            }
            break;
        }
    }
}

static bool32 IsSelectedMonNotEgg(u8 *slotPtr)
{
    if (GetMonData(&gPlayerParty[*slotPtr], MON_DATA_IS_EGG))
    {
        PlaySE(SE_FAILURE);
        return FALSE;
    }
    return TRUE;
}

static void HandleChooseMonSelection(u32 taskId, s8 *slotPtr)
{
    if (*slotPtr == PARTY_SIZE)
        gPartyMenu.task(taskId);
    else
    {
        switch (gPartyMenu.action)
        {
        case PARTY_ACTION_SOFTBOILED:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
                Task_TryUseSoftboiledOnPartyMon(taskId);
            break;
        case PARTY_ACTION_USE_ITEM:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
                    sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;
                
                gItemUseCB(taskId, Task_ClosePartyMenuAfterText);
            }
            break;
        case PARTY_ACTION_MOVE_TUTOR:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                TryTutorSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_GIVE_MAILBOX_MAIL:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                TryGiveMailToSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_GIVE_ITEM:
        case PARTY_ACTION_GIVE_PC_ITEM:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
            {
                PlaySE(SE_SELECT);
                TryGiveItemOrMailToSelectedMon(taskId);
            }
            break;
        case PARTY_ACTION_SWITCH:
            PlaySE(SE_SELECT);
            SwitchSelectedMons(taskId);
            break;
        case PARTY_ACTION_CHOOSE_AND_CLOSE:
            PlaySE(SE_SELECT);
            gSpecialVar_0x8004 = *slotPtr;
            Task_ClosePartyMenu(taskId);
            break;
        case PARTY_ACTION_MINIGAME:
            if (IsSelectedMonNotEgg((u8 *)slotPtr))
                TryEnterMonForMinigame(taskId, (u8)*slotPtr);
            break;
        default:
            PlaySE(SE_SELECT);
            Task_TryCreateSelectionWindow(taskId);
            break;
        }
    }
}

static void TryEnterMonForMinigame(u32 taskId, u32 slot)
{
    if (IsMonAllowedInMinigame(slot))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8004 = slot;
        Task_ClosePartyMenu(taskId);
    }
    else
    {
        PlaySE(SE_FAILURE);
        DisplayPartyMenuMessage(COMPOUND_STRING("That Pokémon can't participate.{PAUSE_UNTIL_PRESS}"), FALSE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void TryTutorSelectedMon(u32 taskId)
{
    struct Pokemon *mon;

    if (!gPaletteFade.active)
    {
        mon = &gPlayerParty[gPartyMenu.slotId];
        GetMonNickname(mon, gStringVar1);
        
        gPartyMenu.data1 = gSpecialVar_0x8005;
        StringCopy(gStringVar2, gBattleMoves[gPartyMenu.data1].name);
        gPartyMenu.learnMoveState = 2;
        
        switch (CanMonLearnTMOrMoveTutor(mon, gPartyMenu.data1, FALSE))
        {
            case CANNOT_LEARN_MOVE:
                DisplayLearnMoveMessageAndClose(taskId, sText_PkmnCantLearnMove);
                break;
            case ALREADY_KNOWS_MOVE:
                DisplayLearnMoveMessageAndClose(taskId, sText_PkmnAlreadyKnows);
                break;
            default:
                if (GiveMoveToMon(mon, gPartyMenu.data1) != MON_HAS_MAX_MOVES)
                    Task_LearnedMove(taskId);
                else
                {
                    DisplayLearnMoveMessage(sText_PkmnNeedsToReplaceMove);
                    gTasks[taskId].func = Task_ReplaceMoveYesNo;
                }
                break;
        }
    }
}

static void RemoveItemToGiveFromBag(u32 item)
{
    if (gPartyMenu.action == PARTY_ACTION_GIVE_PC_ITEM) // Unused, never occurs
        RemovePCItem(item, 1);
    else
        RemoveBagItem(item, 1);
}

static void CB2_WriteMailToGiveMonFromBag(void)
{
    GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.bagItem);
    DoEasyChatScreen(EASY_CHAT_TYPE_MAIL, gSaveBlock1Ptr->mail[GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MAIL)].words, CB2_ReturnToPartyOrBagMenuFromWritingMail);
}

static void GiveItemToSelectedMon(u32 taskId)
{
    u32 item;

    if (!gPaletteFade.active)
    {
        item = gPartyMenu.bagItem;
        DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], item, FALSE);
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
        RemoveItemToGiveFromBag(item);
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
    }
}

static void GiveItemOrMailToSelectedMon(u32 taskId)
{
    if (ItemIsMail(gPartyMenu.bagItem))
    {
        RemoveItemToGiveFromBag(gPartyMenu.bagItem);
        sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMonFromBag;
        Task_ClosePartyMenu(taskId);
    }
    else
        GiveItemToSelectedMon(taskId);
}

static void TryGiveItemOrMailToSelectedMon(u32 taskId)
{
    sPartyMenuItemId = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
    
    if (!sPartyMenuItemId)
        GiveItemOrMailToSelectedMon(taskId);
    else if (ItemIsMail(sPartyMenuItemId))
        DisplayItemMustBeRemovedFirstMessage(taskId);
    else
    {
        DisplayAlreadyHoldingItemSwitchMessage(&gPlayerParty[gPartyMenu.slotId], sPartyMenuItemId, TRUE);
        gTasks[taskId].func = Task_SwitchItemsFromBagYesNo;
    }
}

static void TryGiveMailToSelectedMon(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    struct Mail *mail;

    gPartyMenuUseExitCallback = FALSE;
    
    if (GetMonData(mon, MON_DATA_HELD_ITEM))
        DisplayPartyMenuMessage(COMPOUND_STRING("This Pokémon is holding an\nitem. It cannot hold Mail.{PAUSE_UNTIL_PRESS}"), TRUE);
    else
    {
        mail = &gSaveBlock1Ptr->mail[gPlayerPcMenuManager.cursorPos + 6 + gPlayerPcMenuManager.itemsAbove];
        
        GiveMailToMon2(mon, mail);
        ClearMailStruct(mail);
        DisplayPartyMenuMessage(COMPOUND_STRING("Mail was transferred from\nthe Mailbox.{PAUSE_UNTIL_PRESS}"), TRUE);
    }
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
}

static void Task_SwitchItemsFromBagYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSwitchItemsFromBagYesNoInput;
    }
}

static void Task_HandleSwitchItemsFromBagYesNoInput(u32 taskId)
{
    u32 item;

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES: // Yes, switch items
        item = gPartyMenu.bagItem;
        
        RemoveItemToGiveFromBag(item);
        
        if (!AddBagItem(sPartyMenuItemId, 1))
        {
            GiveItemToBagOrPC(item);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        }
        else if (ItemIsMail(item))
        {
            sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMonFromBag;
            Task_ClosePartyMenu(taskId);
        }
        else
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item);
            DisplaySwitchedHeldItemMessage(item, sPartyMenuItemId, TRUE);
            gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO: // No, dont switch items
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
        break;
    }
}

static void HandleChooseMonCancel(u32 taskId, s8 *slotPtr)
{
    switch (gPartyMenu.action)
    {
    case PARTY_ACTION_SEND_OUT:
        PlaySE(SE_FAILURE);
        break;
    case PARTY_ACTION_SWITCH:
    case PARTY_ACTION_SOFTBOILED:
        PlaySE(SE_SELECT);
        FinishTwoMonAction(taskId);
        break;
    case PARTY_ACTION_MINIGAME:
        PlaySE(SE_SELECT);
        CancelParticipationPrompt(taskId);
        break;
    default:
        PlaySE(SE_SELECT);
        
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_CHOOSE_HALF)
            DisplayCancelChooseMonYesNo(taskId);
        else
        {
            if (!MenuHelpers_LinkSomething())
                gSpecialVar_0x8004 = PARTY_SIZE + 1;
            
            gPartyMenuUseExitCallback = FALSE;
            *slotPtr = PARTY_SIZE + 1;
            Task_ClosePartyMenu(taskId);
        }
        break;
    }
}

static u16 PartyMenuButtonHandler(s8 *slotPtr)
{
    s8 movementDir;

    switch (gMain.newAndRepeatedKeys)
    {
    case DPAD_UP:
    case L_BUTTON:
        movementDir = MENU_DIR_UP;
        break;
    case DPAD_DOWN:
    case R_BUTTON:
        movementDir = MENU_DIR_DOWN;
        break;
    case DPAD_LEFT:
        movementDir = MENU_DIR_LEFT;
        break;
    case DPAD_RIGHT:
        movementDir = MENU_DIR_RIGHT;
        break;
    default:
        movementDir = 0;
        break;
    }
    
    if (JOY_NEW(START_BUTTON))
        return 8;
    
    if (movementDir)
    {
        UpdateCurrentPartySelection(slotPtr, movementDir);
        return 0;
    }
    // Pressed Cancel
    if (JOY_NEW(A_BUTTON) && *slotPtr == PARTY_SIZE + 1)
        return 2;
    
    return JOY_NEW(A_BUTTON | B_BUTTON);
}

static void UpdateCurrentPartySelection(s8 *slotPtr, s8 movementDir)
{
    s8 newSlotId = *slotPtr;

    if (gPartyMenu.layout == PARTY_LAYOUT_SINGLE)
        UpdatePartySelectionSingleLayout(slotPtr, movementDir);
    else
        UpdatePartySelectionDoubleLayout(slotPtr, movementDir);
    
    if (*slotPtr != newSlotId)
    {
        PlaySE(SE_SELECT);
        AnimatePartySlot(newSlotId, 0);
        AnimatePartySlot(*slotPtr, 1);
    }
}

static void UpdatePartySelectionSingleLayout(s8 *slotPtr, s8 movementDir)
{
    // PARTY_SIZE + 1 is Cancel, PARTY_SIZE is Confirm
    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (*slotPtr == 0)
            *slotPtr = PARTY_SIZE + 1;
        else if (*slotPtr == PARTY_SIZE)
            *slotPtr = gPlayerPartyCount - 1;
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            if (sPartyMenuInternal->chooseHalf)
                *slotPtr = PARTY_SIZE;
            else
                *slotPtr = gPlayerPartyCount - 1;
        }
        else
            --*slotPtr;
        break;
    case MENU_DIR_DOWN:
        if (*slotPtr == PARTY_SIZE + 1)
            *slotPtr = 0;
        else
        {
            if (*slotPtr == gPlayerPartyCount - 1)
            {
                if (sPartyMenuInternal->chooseHalf)
                    *slotPtr = PARTY_SIZE;
                else
                    *slotPtr = PARTY_SIZE + 1;
            }
            else
                ++*slotPtr;
        }
        break;
    case MENU_DIR_RIGHT:
        if (gPlayerPartyCount != 1 && *slotPtr == 0)
        {
            if (sPartyMenuInternal->lastSelectedSlot == 0)
                *slotPtr = 1;
            else
                *slotPtr = sPartyMenuInternal->lastSelectedSlot;
        }
        break;
    case MENU_DIR_LEFT:
        if (*slotPtr != 0 && *slotPtr != PARTY_SIZE && *slotPtr != PARTY_SIZE + 1)
        {
            sPartyMenuInternal->lastSelectedSlot = *slotPtr;
            *slotPtr = 0;
        }
        break;
    }
}

static s8 GetNewSlotDoubleLayout(s8 slotId, s8 movementDir)
{
    while (TRUE)
    {
        slotId += movementDir;
        
        if ((u8)slotId >= PARTY_SIZE)
            return -1;
        else if (GetMonData(&gPlayerParty[slotId], MON_DATA_SPECIES))
            return slotId;
    }
}

static void UpdatePartySelectionDoubleLayout(s8 *slotPtr, s8 movementDir)
{
    // PARTY_SIZE + 1 is Cancel, PARTY_SIZE is Confirm
    // newSlot is used temporarily as a movement direction during its later assignment
    s8 newSlot = movementDir;

    switch (movementDir)
    {
    case MENU_DIR_UP:
        if (*slotPtr == 0)
        {
            *slotPtr = PARTY_SIZE + 1;
            break;
        }
        else if (*slotPtr == PARTY_SIZE)
        {
            *slotPtr = gPlayerPartyCount - 1;
            break;
        }
        else if (*slotPtr == PARTY_SIZE + 1)
        {
            if (sPartyMenuInternal->chooseHalf)
            {
                *slotPtr = PARTY_SIZE;
                break;
            }
            --*slotPtr;
        }
        newSlot = GetNewSlotDoubleLayout(*slotPtr, newSlot);
        if (newSlot != -1)
            *slotPtr = newSlot;
        break;
    case MENU_DIR_DOWN:
        if (*slotPtr == PARTY_SIZE)
            *slotPtr = PARTY_SIZE + 1;
        else if (*slotPtr == PARTY_SIZE + 1)
            *slotPtr = 0;
        else
        {
            newSlot = GetNewSlotDoubleLayout(*slotPtr, MENU_DIR_DOWN);
            
            if (newSlot == -1)
            {
                if (sPartyMenuInternal->chooseHalf)
                    *slotPtr = PARTY_SIZE;
                else
                    *slotPtr = PARTY_SIZE + 1;
            }
            else
                *slotPtr = newSlot;
        }
        break;
    case MENU_DIR_RIGHT:
        if (*slotPtr == 0)
        {
            if (sPartyMenuInternal->lastSelectedSlot == 3)
            {
                if (GetMonData(&gPlayerParty[3], MON_DATA_SPECIES))
                    *slotPtr = 3;
            }
            else if (GetMonData(&gPlayerParty[2], MON_DATA_SPECIES))
                *slotPtr = 2;
        }
        else if (*slotPtr == 1)
        {
            if (sPartyMenuInternal->lastSelectedSlot == 5)
            {
                if (GetMonData(&gPlayerParty[5], MON_DATA_SPECIES))
                    *slotPtr = 5;
            }
            else if (GetMonData(&gPlayerParty[4], MON_DATA_SPECIES))
                *slotPtr = 4;
        }
        break;
    case MENU_DIR_LEFT:
        if (*slotPtr == 2 || *slotPtr == 3)
        {
            sPartyMenuInternal->lastSelectedSlot = *slotPtr;
            *slotPtr = 0;
        }
        else if (*slotPtr == 4 || *slotPtr == 5)
        {
            sPartyMenuInternal->lastSelectedSlot = *slotPtr;
            *slotPtr = 1;
        }
        break;
    }
}

static void ToggleFieldMoveDescriptionWindow(u32 action)
{
    struct PartyMenuInternal *ptr = sPartyMenuInternal;

    if (action <= MENU_FIELD_MOVES)
    {
        if (ptr->windowId[2] != 0xFF)
        {
            ClearWindowTilemap(ptr->windowId[2]);
            RemoveWindow(ptr->windowId[2]);
            ptr->windowId[2] = 0xFF;
            ScheduleBgCopyTilemapToVram(2);
        }
    }
    else
    {
        if (ptr->windowId[2] == 0xFF)
            ptr->windowId[2] = AddWindow(&gUnknown_845A178);
        
        FillHelpMessageWindow(ptr->windowId[2]);
        AddTextPrinterParameterized4(ptr->windowId[2], 2, 3, 6, GetFontAttribute(2, FONTATTR_LETTER_SPACING), 0, sFontColorTable[5], 0, sHMDescriptionTable[action - MENU_FIELD_MOVES]);
        PutWindowTilemap(ptr->windowId[2]);
        ScheduleBgCopyTilemapToVram(2);
    }
}

static void Task_HandleSelectionMenuInput(u32 taskId)
{
    if (!gPaletteFade.active && !sub_80BF748())
    {
        s8 input;
        s16 *data = gTasks[taskId].data;

        if (sPartyMenuInternal->numActions <= 3)
            input = Menu_ProcessInputNoWrapAround_other();
        else
            input = Menu_ProcessInput_other();
        
        if (data[0] != Menu_GetCursorPos())
            ToggleFieldMoveDescriptionWindow(sPartyMenuInternal->actions[Menu_GetCursorPos()]);
        
        data[0] = Menu_GetCursorPos();
        
        switch (input)
        {
        case MENU_NOTHING_CHOSEN:
            break;
        case MENU_B_PRESSED:
            PlaySE(SE_SELECT);
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);
            
            if (sPartyMenuInternal->actions[sPartyMenuInternal->numActions - 1] >= MENU_FIELD_MOVES)
                CursorCB_FieldMove(taskId);
            else
                sCursorOptions[sPartyMenuInternal->actions[sPartyMenuInternal->numActions - 1]].func(taskId);
            break;
        default:
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);
            
            if (sPartyMenuInternal->actions[input] >= MENU_FIELD_MOVES)
                CursorCB_FieldMove(taskId);
            else
                sCursorOptions[sPartyMenuInternal->actions[input]].func(taskId);
            break;
        }
    }
}

static void DisplayCancelChooseMonYesNo(u32 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Cancel the battle?"));
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_CancelChooseMonYesNo;
}

static void Task_CancelChooseMonYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleCancelChooseMonYesNoInput;
    }
}

static void Task_HandleCancelChooseMonYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES:
        gPartyMenuUseExitCallback = FALSE;
        gPartyMenu.slotId = PARTY_SIZE + 1;
        ClearSelectedPartyOrder();
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static bool32 HandleMedicineItemYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
        case MENU_ACTION_YES:
            return TRUE;
        case MENU_ACTION_NO:
        case MENU_B_PRESSED:
            SetMedicineItemFunc(taskId);
            break;
    }
    return FALSE;
}

static void Task_SwitchHoldItemsPrompt(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        DisplayAlreadyHoldingItemSwitchMessage(&gPlayerParty[gPartyMenu.slotId], sPartyMenuItemId, TRUE);
        gTasks[taskId].func = Task_SwitchItemsYesNo;
    }
}

static void Task_SwitchItemsYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSwitchItemsYesNoInput;
    }
}

static void Task_HandleSwitchItemsYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES: // Yes, switch items
        RemoveBagItem(gSpecialVar_ItemId, 1);
        
        if (!AddBagItem(sPartyMenuItemId, 1)) // No room to return held item to bag
        {
            AddBagItem(gSpecialVar_ItemId, 1);
            BufferBagFullCantTakeItemMessage(sPartyMenuItemId);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        else
        {
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            
            if (ItemIsMail(gSpecialVar_ItemId)) // Giving mail
                gTasks[taskId].func = Task_WriteMailToGiveMonAfterText;
            else // Giving item
            {
                DisplaySwitchedHeldItemMessage(gSpecialVar_ItemId, sPartyMenuItemId, TRUE);
                gTasks[taskId].func = Task_UpdateHeldItemSprite;
            }
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO: // No
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void Task_WriteMailToGiveMonAfterText(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        sPartyMenuInternal->exitCallback = CB2_WriteMailToGiveMon;
        Task_ClosePartyMenu(taskId);
    }
}

static void Task_SendMailToPCYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleSendMailToPCYesNoInput;
    }
}

static void Task_HandleSendMailToPCYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES: // Yes, send to PC
        if (TakeMailFromMon2(&gPlayerParty[gPartyMenu.slotId]) != 0xFF)
        {
            DisplayPartyMenuMessage(COMPOUND_STRING("The Mail was sent to your PC.{PAUSE_UNTIL_PRESS}"), FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        }
        else
        {
            DisplayPartyMenuMessage(COMPOUND_STRING("Your PC's Mailbox is full.{PAUSE_UNTIL_PRESS}"), FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        DisplayPartyMenuMessage(COMPOUND_STRING("If the Mail is removed, the\nmessage will be lost. Okay?"), TRUE);
        gTasks[taskId].func = Task_LoseMailMessageYesNo;
        break;
    }
}

static void Task_LoseMailMessageYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleLoseMailMessageYesNoInput;
    }
}

static void Task_HandleLoseMailMessageYesNoInput(u32 taskId)
{
    u32 item;

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES: // Yes, lose mail message
        item = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
        
        if (AddBagItem(item, 1))
        {
            TakeMailFromMon(&gPlayerParty[gPartyMenu.slotId]);
            DisplayPartyMenuMessage(COMPOUND_STRING("Mail was taken from the\nPokémon.{PAUSE_UNTIL_PRESS}"), FALSE);
            gTasks[taskId].func = Task_UpdateHeldItemSprite;
        }
        else
        {
            BufferBagFullCantTakeItemMessage(item);
            DisplayPartyMenuMessage(gStringVar4, FALSE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void DisplayFieldMoveExitAreaMessage(u32 taskId)
{
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_FieldMoveExitAreaYesNo;
}

static void Task_FieldMoveExitAreaYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleFieldMoveExitAreaYesNoInput;
    }
}

static void Task_HandleFieldMoveExitAreaYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES:
        gPartyMenu.exitCallback = CB2_ReturnToField;
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        gFieldCallback2 = NULL;
        gPostMenuFieldCallback = NULL;
        Task_ReturnToChooseMonAfterText(taskId);
        break;
    }
}

static void CancelParticipationPrompt(u32 taskId)
{
    DisplayPartyMenuMessage(COMPOUND_STRING("Cancel participation?"), TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_CancelParticipationYesNo;
}

static void Task_CancelParticipationYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleCancelParticipationYesNoInput;
    }
}

static void Task_HandleCancelParticipationYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES:
        gSpecialVar_0x8004 = PARTY_SIZE + 1;
        Task_ClosePartyMenu(taskId);
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        break;
    }
}

static void Task_ReplaceMoveYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleReplaceMoveYesNoInput;
    }
}

static void Task_ReturnToPartyMenuWhileLearningMove(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        if (GetMoveSlotToReplace() != MAX_MON_MOVES)
            DisplayPartyMenuForgotMoveMessage(taskId);
        else
            StopLearningMovePrompt(taskId);
    }
}

static void ItemUseCB_ReplaceMove(u32 taskId, UNUSED TaskFunc func)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 moveIdx = GetMoveSlotToReplace();
    
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gBattleMoves[GetMonData(mon, moveIdx + MON_DATA_MOVE1)].name);
    RemoveMonPPBonus(mon, moveIdx);
    SetMonMoveSlot(mon, gPartyMenu.data1, moveIdx);
    Task_LearnedMove(taskId);
}

static void CB2_ReturnToPartyMenuWhileLearningMove(void)
{
    u32 moveIdx = GetMoveSlotToReplace();
    
    if (sMedicineItemData.finalLevel)
        SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_LEVEL, &sMedicineItemData.finalLevel);
    
    if (gPartyMenu.learnMoveState == 0 && moveIdx != MAX_MON_MOVES)
    {
        StartUseItemAnim_ForgetMoveAndLearnTMorHM(gPartyMenu.slotId, gSpecialVar_ItemId, GetMonData(&gPlayerParty[gPartyMenu.slotId], moveIdx + MON_DATA_MOVE1), CB2_UseTMItemAfterForgetingMove);
        gItemUseCB = ItemUseCB_ReplaceMove;
        gPartyMenu.action = gPartyMenu.learnMoveState;
    }
    else
    {
        bool32 repeatMedicine = (gPartyMenu.action == PARTY_ACTION_USE_ITEM && ShouldUseMedicineItemAgain());
        InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, repeatMedicine ? PARTY_ACTION_USE_ITEM : PARTY_ACTION_CHOOSE_MON, TRUE, PARTY_MSG_NONE, Task_ReturnToPartyMenuWhileLearningMove, gPartyMenu.exitCallback);
    }
}

static void CB2_ShowSummaryScreenToForgetMove(void)
{
    ShowSelectMovePokemonSummaryScreen(gPlayerParty, gPartyMenu.slotId, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuWhileLearningMove, gPartyMenu.data1);
}

static void Task_ShowSummaryScreenToForgetMove(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        sPartyMenuInternal->exitCallback = CB2_ShowSummaryScreenToForgetMove;
        Task_ClosePartyMenu(taskId);
    }
}

static void Task_HandleReplaceMoveYesNoInput(u32 taskId)
{
    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES:
        DisplayPartyMenuMessage(COMPOUND_STRING("Which move should be forgotten?{PAUSE_UNTIL_PRESS}"), TRUE);
        gTasks[taskId].func = Task_ShowSummaryScreenToForgetMove;
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        StopLearningMovePrompt(taskId);
        break;
    }
}

static void StopLearningMovePrompt(u32 taskId)
{
    StringCopy(gStringVar2, gBattleMoves[gPartyMenu.data1].name);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Stop trying to teach\n{STR_VAR_2}?"));
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_StopLearningMoveYesNo;
}

static void Task_StopLearningMoveYesNo(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PartyMenuDisplayYesNoMenu();
        gTasks[taskId].func = Task_HandleStopLearningMoveYesNoInput;
    }
}

static void Task_TryLearningNextMoveAfterText(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
        Task_TryLearningNextMove(taskId);
}

static void Task_HandleStopLearningMoveYesNoInput(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    switch (Menu_ProcessInputNoWrapClearOnChoose())
    {
    case MENU_ACTION_YES:
        GetMonNickname(mon, gStringVar1);
        StringCopy(gStringVar2, gBattleMoves[gPartyMenu.data1].name);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} did not learn the\nmove {STR_VAR_2}.{PAUSE_UNTIL_PRESS}"));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        
        if (gPartyMenu.learnMoveState == 1)
            gTasks[taskId].func = Task_TryLearningNextMoveAfterText;
        else
        {
            if (gPartyMenu.learnMoveState == 2) // never occurs
                gSpecialVar_Result = FALSE;
            
            if (gPartyMenu.action == PARTY_ACTION_USE_ITEM)
                SetMedicineItemFunc(taskId);
            else
                gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        break;
    case MENU_B_PRESSED:
        PlaySE(SE_SELECT);
        // fallthrough
    case MENU_ACTION_NO:
        GetMonNickname(mon, gStringVar1);
        StringCopy(gStringVar2, gBattleMoves[gPartyMenu.data1].name);
        DisplayLearnMoveMessage(sText_PkmnNeedsToReplaceMove);
        gTasks[taskId].func = Task_ReplaceMoveYesNo;
        break;
    }
}

static u32 CheckBattleEntriesAndGetMessage(void)
{
    switch (gPartyMenu.chooseMonsBattleType)
    {
        case CHOOSE_MONS_FOR_UNION_ROOM_BATTLE:
            if (gSelectedOrderFromParty[1] == 0)
                return PARTY_MSG_TWO_MONS_ARE_NEEDED;
            break;
    }
    return 0xFF;
}

static void Task_ValidateChosenHalfParty(u32 taskId)
{
    u32 msgId = CheckBattleEntriesAndGetMessage();

    if (msgId != 0xFF)
    {
        PlaySE(SE_FAILURE);
        DisplayPartyMenuStdMessage(msgId);
        gTasks[taskId].func = Task_ContinueChoosingHalfParty;
    }
    else
    {
        if (gSelectedOrderFromParty[0] != 0)
        {
            PlaySE(SE_SELECT);
            Task_ClosePartyMenu(taskId);
        }
        else
        {
            PlaySE(SE_FAILURE);
            DisplayPartyMenuStdMessage(PARTY_MSG_NO_MON_FOR_BATTLE);
            gTasks[taskId].func = Task_ContinueChoosingHalfParty;
        }
    }
}

static void Task_ContinueChoosingHalfParty(u32 taskId)
{
    if (JOY_NEW(A_BUTTON) || JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

/////////////////////
// PARTY MENU TEXT //
/////////////////////

// Messages of the dialogue and std box

static void PartyMenuPrintText(const u8 *text)
{
    DrawStdFrameWithCustomTileAndPalette(6, FALSE, 0x4F, 13);
    gTextFlags.canABSpeedUpPrint = TRUE;
    AddTextPrinterParameterized2(6, 2, text, GetTextSpeedSetting(), 0, 2, 1, 3);
}

#define tKeepOpen  data[0]

void DisplayPartyMenuMessage(const u8 *str, bool32 keepOpen)
{
    PartyMenuPrintText(str);
    gTasks[CreateTask(Task_PrintAndWaitForText, 1)].tKeepOpen = keepOpen;
}

static void Task_PrintAndWaitForText(u32 taskId)
{
    if (!RunTextPrinters_CheckActive(6))
    {
        if (!gTasks[taskId].tKeepOpen)
        {
            ClearStdWindowAndFrameToTransparent(6, 0);
            ClearWindowTilemap(6);
        }
        DestroyTask(taskId);
    }
}

#undef tKeepOpen

bool32 IsPartyMenuTextPrinterActive(void)
{
    return FuncIsActiveTask(Task_PrintAndWaitForText);
}

static void Task_WaitForLinkAndReturnToChooseMon(u32 taskId)
{
    if (!sub_80BF748())
    {
        DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static void Task_ReturnToChooseMonAfterText(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        ClearStdWindowAndFrameToTransparent(6, 0);
        ClearWindowTilemap(6);
        
        if (MenuHelpers_LinkSomething())
            gTasks[taskId].func = Task_WaitForLinkAndReturnToChooseMon;
        else
        {
            DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
        }
    }
}

static void Task_WaitForLinkAndReturnToChooseMonForUseMedicineItem(u32 taskId)
{
    if (!sub_80BF748())
    {
        DisplayPartyMenuStdMessage(PARTY_MSG_USE_ON_WHICH_MON);
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

static void Task_ReturnToChooseMonForUseMedicineItem(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        ClearStdWindowAndFrameToTransparent(6, 0);
        ClearWindowTilemap(6);
        gItemUseCB = sMedicineItemData.savedItemUseCB;
        
        if (MenuHelpers_LinkSomething())
            gTasks[taskId].func = Task_WaitForLinkAndReturnToChooseMonForUseMedicineItem;
        else
        {
            DisplayPartyMenuStdMessage(PARTY_MSG_USE_ON_WHICH_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
        }
    }
}

static void DisplayGaveHeldItemMessage(struct Pokemon *mon, u32 item, bool32 keepOpen)
{
    GetMonNickname(mon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} was given the\n{STR_VAR_2} to hold.{PAUSE_UNTIL_PRESS}"));
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayTookHeldItemMessage(struct Pokemon *mon, u32 item, bool32 keepOpen)
{
    GetMonNickname(mon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Received the {STR_VAR_2}\nfrom {STR_VAR_1}.{PAUSE_UNTIL_PRESS}"));
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayAlreadyHoldingItemSwitchMessage(struct Pokemon *mon, u32 item, bool32 keepOpen)
{
    GetMonNickname(mon, gStringVar1);
    CopyItemName(item, gStringVar2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} is already holding\none {STR_VAR_2}.\pWould you like to switch the\ntwo items?"));
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplaySwitchedHeldItemMessage(u32 item, u32 item2, bool32 keepOpen)
{
    CopyItemName(item, gStringVar1);
    CopyItemName(item2, gStringVar2);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("The {STR_VAR_2} was taken and\nreplaced with the {STR_VAR_1}.{PAUSE_UNTIL_PRESS}"));
    DisplayPartyMenuMessage(gStringVar4, keepOpen);
    ScheduleBgCopyTilemapToVram(2);
}

static void ItemUseDoEffectsAndDisplayMessage(u32 taskId, const u8 *str)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    PlaySE(SE_USE_ITEM);
    RemoveBagItem(gSpecialVar_ItemId, 1);
    
    gPartyMenuUseExitCallback = TRUE;
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringExpandPlaceholders(gStringVar4, str);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    
    SetMedicineItemFunc(taskId);
}

static void BufferBagFullCantTakeItemMessage(u32 itemId)
{
    const u8 *string;

    switch (ItemId_GetPocket(itemId))
    {
    default:
        string = COMPOUND_STRING("Bag");
        break;
    case POCKET_TM_CASE:
        string = ItemId_GetName(ITEM_TM_CASE);
        break;
    case POCKET_BERRY_POUCH:
        string = ItemId_GetName(ITEM_BERRY_POUCH);
        break;
    }
    StringCopy(gStringVar1, string);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("The {STR_VAR_1} is full. The Pokémon's\nitem could not be removed.{PAUSE_UNTIL_PRESS}"));
}

static void DisplayCantUseFlashMessage(void)
{
    if (FlagGet(FLAG_SYS_FLASH_ACTIVE))
        DisplayPartyMenuStdMessage(PARTY_MSG_ALREADY_IN_USE);
    else
        DisplayPartyMenuStdMessage(PARTY_MSG_CANT_USE_HERE);
}

static void Task_WaitFanfareAndDisplayMoveDeletedMessage(u32 taskId)
{
    if (IsFanfareTaskInactive())
    {
        struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
        GetMonNickname(mon, gStringVar1);
        StringCopy(gStringVar2, gBattleMoves[GetMonData(mon, MON_DATA_MOVE1 + gSpecialVar_0x8005)].name);
        DeleteMonMove(mon, gSpecialVar_0x8005);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} forgot\n{STR_VAR_2}.{PAUSE_UNTIL_PRESS}"));
        DisplayPartyMenuMessage(gStringVar4, FALSE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void DisplayHPRestoredMessage(void)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1}'s HP was restored\nby {STR_VAR_2} point(s).{PAUSE_UNTIL_PRESS}"));
    DisplayPartyMenuMessage(gStringVar4, FALSE);
    ScheduleBgCopyTilemapToVram(2);
}

static void Task_DisplayHPRestoredMessage(u32 taskId)
{
    DisplayHPRestoredMessage();
    HandleBattleLowHpMusicChange();
    SetMedicineItemFunc(taskId);
}

static void Task_SacredAshDisplayHPRestored(u32 taskId)
{
    DisplayHPRestoredMessage();
    gTasks[taskId].func = Task_SacredAshLoop;
}

static void DisplayLearnMoveMessage(const u8 *str)
{
    StringExpandPlaceholders(gStringVar4, str);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
}

static void DisplayLearnMoveMessageAndClose(u32 taskId, const u8 *str)
{
    DisplayLearnMoveMessage(str);
    gTasks[taskId].func = Task_ClosePartyMenuAfterText;
}

static void DisplayMonNeedsToReplaceMove(u32 taskId)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringCopy(gStringVar2, gBattleMoves[gMoveToLearn].name);
    StringExpandPlaceholders(gStringVar4, sText_PkmnNeedsToReplaceMove);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gPartyMenu.data1 = gMoveToLearn;
    gTasks[taskId].func = Task_ReplaceMoveYesNo;
}

static void DisplayMonLearnedMove(u32 taskId, u32 move)
{
    GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
    StringCopy(gStringVar2, gBattleMoves[move].name);
    StringExpandPlaceholders(gStringVar4, sText_PkmnLearnedMove);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gPartyMenu.data1 = move;
    gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
}

static void Task_DoLearnedMoveFanfareAfterText(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        PlayFanfare(MUS_LEVEL_UP);
        gTasks[taskId].func = Task_LearnNextMoveOrClosePartyMenu;
    }
}

static void Task_LearnNextMoveOrClosePartyMenu(u32 taskId)
{
    if (IsFanfareTaskInactive() && ((gMain.newKeys & A_BUTTON) || (gMain.newKeys & B_BUTTON)))
    {
        if (gPartyMenu.learnMoveState == 1)
            Task_TryLearningNextMove(taskId);
        else
        {
            if (gPartyMenu.learnMoveState == 2) // never occurs
                gSpecialVar_Result = TRUE;
            
            if (gPartyMenu.action == PARTY_ACTION_USE_ITEM)
                SetMedicineItemFunc(taskId);
            else
                Task_ClosePartyMenu(taskId);
        }
    }
}

static void Task_PartyMenuReplaceMove(u32 taskId)
{
    struct Pokemon *mon;
    u32 oldPP, moveSlot;

    if (!IsPartyMenuTextPrinterActive())
    {
        mon = &gPlayerParty[gPartyMenu.slotId];
        moveSlot = GetMoveSlotToReplace();
        
        RemoveMonPPBonus(mon, moveSlot);
        
        oldPP = GetMonData(mon, MON_DATA_PP1 + moveSlot, NULL);

        SetMonMoveSlot(mon, gPartyMenu.data1, moveSlot);
        
#if DONT_REPLENISH_MOVE_PP
        if (GetMonData(mon, MON_DATA_PP1 + moveSlot, NULL) > oldPP)
            SetMonData(mon, MON_DATA_PP1 + moveSlot, &oldPP);
#endif

        Task_LearnedMove(taskId);
    }
}

static void DisplayPartyMenuForgotMoveMessage(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gBattleMoves[GetMonData(mon, MON_DATA_MOVE1 + GetMoveSlotToReplace())].name);
    DisplayLearnMoveMessage(COMPOUND_STRING("1, {PAUSE 0x0F}2, and{PAUSE 0x0F}‥ {PAUSE 0x0F}‥ {PAUSE 0x0F}‥ {PAUSE 0x0F}{PLAY_SE SE_BALL_BOUNCE_1}Poof!\p"
                                            "{STR_VAR_1} forgot how to\nuse {STR_VAR_2}.\pAnd...{PAUSE_UNTIL_PRESS}"));
    gTasks[taskId].func = Task_PartyMenuReplaceMove;
}

static void DisplayItemMustBeRemovedFirstMessage(u32 taskId)
{
    DisplayPartyMenuMessage(COMPOUND_STRING("Mail must be removed before\nholding an item.{PAUSE_UNTIL_PRESS}"), TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
}

static bool32 ShouldUseChooseMonText(void)
{
    u32 i, numAliveMons;

    if (gPartyMenu.action == PARTY_ACTION_SEND_OUT)
        return TRUE;
    
    for (i = 0, numAliveMons = 0; i < PARTY_SIZE; ++i)
    {
        if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) && (GetMonData(&gPlayerParty[i], MON_DATA_HP) || GetMonData(&gPlayerParty[i], MON_DATA_IS_EGG)))
            ++numAliveMons;
        
        if (numAliveMons > 1)
            return TRUE;
    }
    return FALSE;
}

void DisplayPartyMenuStdMessage(u32 stringId)
{
    u8 *windowPtr = &sPartyMenuInternal->windowId[1];

    if (*windowPtr != 0xFF)
        PartyMenuRemoveWindow(windowPtr);

    if (stringId != PARTY_MSG_NONE)
    {
        switch (stringId)
        {
        case PARTY_MSG_DO_WHAT_WITH_MON:
            *windowPtr = AddWindow(&sDoWhatWithMonMsgWindowTemplate);
            break;
        case PARTY_MSG_DO_WHAT_WITH_ITEM:
        case PARTY_MSG_DO_WHAT_WITH_MOVES:
            *windowPtr = AddWindow(&sDoWhatWithItemMsgWindowTemplate);
            break;
        case PARTY_MSG_DO_WHAT_WITH_MAIL:
            *windowPtr = AddWindow(&sDoWhatWithMailMsgWindowTemplate);
            break;
        case PARTY_MSG_RESTORE_WHICH_MOVE:
        case PARTY_MSG_BOOST_PP_WHICH_MOVE:
            *windowPtr = AddWindow(&sWhichMoveMsgWindowTemplate);
            break;
        default:
            *windowPtr = AddWindow(&sDefaultPartyMsgWindowTemplate);
            break;
        }

        if (stringId == PARTY_MSG_CHOOSE_MON)
        {
            if (sPartyMenuInternal->chooseHalf)
                stringId = PARTY_MSG_CHOOSE_MON_AND_CONFIRM;
            else if (!ShouldUseChooseMonText())
                stringId = PARTY_MSG_CHOOSE_MON_OR_CANCEL;
        }
        DrawStdFrameWithCustomTileAndPalette(*windowPtr, FALSE, 0x58, 0xF);
        StringExpandPlaceholders(gStringVar4, sActionStringTable[stringId]);
        AddTextPrinterParameterized(*windowPtr, 2, gStringVar4, 0, 2, 0, 0);
        ScheduleBgCopyTilemapToVram(2);
    }
}

///////////////
// HP BUFFER //
///////////////

// Updates the Hp bar graphics

#define tHP           data[0]
#define tMaxHP        data[1]
#define tHPIncrement  data[2]
#define tHPToAdd      data[3]
#define tPartyId      data[4]
#define tStartHP      data[5]

static void Task_PartyMenuModifyHP(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    tHP += tHPIncrement;
    --tHPToAdd;
    
    SetMonData(&gPlayerParty[tPartyId], MON_DATA_HP, &tHP);
    DisplayPartyPokemonHPCheck(&gPlayerParty[tPartyId], &sPartyMenuBoxes[tPartyId], 1);
    DisplayPartyPokemonHPBarCheck(&gPlayerParty[tPartyId], &sPartyMenuBoxes[tPartyId]);
    
    if (tHPToAdd == 0 || tHP == 0 || tHP == tMaxHP)
    {
        // If HP was recovered, buffer the amount recovered
        if (tHP > tStartHP)
            ConvertIntToDecimalStringN(gStringVar2, tHP - tStartHP, STR_CONV_MODE_LEFT_ALIGN, 3);
        
        SwitchTaskToFollowupFunc(taskId);
    }
}

void PartyMenuModifyHP(u32 taskId, u32 slot, s8 hpIncrement, s16 hpDifference, TaskFunc task)
{
    struct Pokemon *mon = &gPlayerParty[slot];
    s16 *data = gTasks[taskId].data;

    tHP = GetMonData(mon, MON_DATA_HP);
    tMaxHP = GetMonData(mon, MON_DATA_MAX_HP);
    tHPIncrement = hpIncrement;
    tHPToAdd = hpDifference;
    tPartyId = slot;
    tStartHP = tHP;
    SetTaskFuncWithFollowupFunc(taskId, Task_PartyMenuModifyHP, task);
}

static void ResetHPTaskData(u32 taskId, u32 hp)
{
    gTasks[taskId].tHP = hp;
    gTasks[taskId].tStartHP = hp;
}

static void UpdateHPBar(u32 spriteId, u32 hp, u32 maxhp)
{
    switch (GetHPBarLevel(hp, maxhp))
    {
    case HP_BAR_FULL:
        SetPartyHPBarSprite(&gSprites[spriteId], 0);
        break;
    case HP_BAR_GREEN:
        SetPartyHPBarSprite(&gSprites[spriteId], 1);
        break;
    case HP_BAR_YELLOW:
        SetPartyHPBarSprite(&gSprites[spriteId], 2);
        break;
    case HP_BAR_RED:
        SetPartyHPBarSprite(&gSprites[spriteId], 3);
        break;
    default:
        SetPartyHPBarSprite(&gSprites[spriteId], 4);
        break;
    }
}

static void UpdatePartyMonHPBar(u32 spriteId, struct Pokemon *mon)
{
    UpdateHPBar(spriteId, GetMonData(mon, MON_DATA_HP), GetMonData(mon, MON_DATA_MAX_HP));
}

#undef tHP
#undef tMaxHP
#undef tHPIncrement
#undef tHPToAdd
#undef tPartyId
#undef tStartHP

//////////////////////////////
// TUTORIAL BATTLE MESSAGES //
//////////////////////////////

static void PartyMenu_Oak_PrintText(u32 windowId, const u8 *str)
{
    StringExpandPlaceholders(gStringVar4, str);
    gTextFlags.canABSpeedUpPrint = TRUE;
    AddTextPrinterParameterized2(windowId, 4, gStringVar4, GetTextSpeedSetting(), NULL, 2, 1, 3);
}

static u32 FirstBattleEnterParty_CreateWindowAndMsg1Printer(void)
{
    u32 windowId = AddWindow(&sWindowTemplate_FirstBattleOakVoiceover);

    TextWindow_LoadResourcesStdFrame0(windowId, 0x4F, 0xE0);
    DrawDialogFrameWithCustomTileAndPalette(windowId, 1, 0x4F, 0xE);
    PartyMenu_Oak_PrintText(windowId, COMPOUND_STRING("Oak: It's important to get to know\nyour Pokémon thoroughly.\p"));
    
    return windowId;
}

static void FirstBattleEnterParty_DestroyVoiceoverWindow(u32 windowId)
{
    ClearWindowTilemap(windowId);
    ClearDialogWindowAndFrameToTransparent(windowId, FALSE);
    RemoveWindow(windowId);
    ScheduleBgCopyTilemapToVram(2);
}

static void Task_FirstBattleEnterParty_WaitFadeIn(u32 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_FirstBattleEnterParty_DarkenScreen;
}

static void Task_FirstBattleEnterParty_DarkenScreen(u32 taskId)
{
    BeginNormalPaletteFade(0xFFFF1FFF, 4, 0, 6, RGB_BLACK);
    gTasks[taskId].func = Task_FirstBattleEnterParty_WaitDarken;
}

static void Task_FirstBattleEnterParty_WaitDarken(u32 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_FirstBattleEnterParty_CreatePrinter;
}

static void Task_FirstBattleEnterParty_CreatePrinter(u32 taskId)
{
    gTasks[taskId].data[0] = FirstBattleEnterParty_CreateWindowAndMsg1Printer();
    gTasks[taskId].func = Task_FirstBattleEnterParty_RunPrinterMsg1;
}

static void Task_FirstBattleEnterParty_RunPrinterMsg1(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!RunTextPrinters_CheckActive((u8)data[0]))
        gTasks[taskId].func = Task_FirstBattleEnterParty_LightenFirstMonIcon;
}

static void Task_FirstBattleEnterParty_LightenFirstMonIcon(u32 taskId)
{
    BeginNormalPaletteFade(0xFFFF0008, 4, 6, 0, RGB_BLACK);
    gTasks[taskId].func = Task_FirstBattleEnterParty_WaitLightenFirstMonIcon;
}

static void Task_FirstBattleEnterParty_WaitLightenFirstMonIcon(u32 taskId)
{
    if (!gPaletteFade.active)
        gTasks[taskId].func = Task_FirstBattleEnterParty_StartPrintMsg2;
}

static void Task_FirstBattleEnterParty_StartPrintMsg2(u32 taskId)
{
    s16 *data = gTasks[taskId].data;
    PartyMenu_Oak_PrintText(data[0], COMPOUND_STRING("This is a list of your Pokémon,\n{PLAYER}.\pOpen this to check the skills\nand moves of your Pokémon.\p"
                                                     "You also choose Pokémon here if\nyou want to use an item on one.{PAUSE_UNTIL_PRESS}"));
    gTasks[taskId].func = Task_FirstBattleEnterParty_RunPrinterMsg2;
}

static void Task_FirstBattleEnterParty_RunPrinterMsg2(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!RunTextPrinters_CheckActive((u8)data[0]))
    {
        FirstBattleEnterParty_DestroyVoiceoverWindow((u8)data[0]);
        gTasks[taskId].func = Task_FirstBattleEnterParty_FadeNormal;
    }
}

static void Task_FirstBattleEnterParty_FadeNormal(u32 taskId)
{
    BeginNormalPaletteFade(0x0000FFF7, 4, 6, 0, RGB_BLACK);
    gTasks[taskId].func = Task_FirstBattleEnterParty_WaitFadeNormal;
}

static void Task_FirstBattleEnterParty_WaitFadeNormal(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        TextWindow_SetUserSelectedFrame(0, 0x4F, 0xD0);
        TextWindow_SetStdFrame0_WithPal(0, 0x58, 0xF0);
        
        DisplayPartyMenuStdMessage(gPartyMenu.action == PARTY_ACTION_USE_ITEM ? PARTY_MSG_USE_ON_WHICH_MON : PARTY_MSG_CHOOSE_MON);
        
        gTasks[taskId].func = Task_HandleChooseMonInput;
    }
}

//////////////////////
// POKEDUDE ACTIONS //
//////////////////////

static void PartyMenuHandlePokedudeCancel(void)
{
    FreeRestoreBattleData();
    LoadPlayerParty();
    SetTeachyTvControllerModeToResume();
    SetMainCallback2(CB2_ReturnToTeachyTV);
}

static bool32 PartyMenuPokedudeIsCancelled(u32 taskId)
{
    if (JOY_NEW(B_BUTTON))
    {
        sPartyMenuInternal->exitCallback = PartyMenuHandlePokedudeCancel;
        Task_ClosePartyMenu(taskId);
        return TRUE;
    }
    return FALSE;
}

#define tStep data[0]

// Pokedude switches Pokemon
static void Task_PartyMenu_Pokedude(u32 taskId)
{
    gTasks[taskId].tStep = 0;
    gTasks[taskId].func = Task_PartyMenu_PokedudeStep;
}

static void Task_PartyMenu_PokedudeStep(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active && !PartyMenuPokedudeIsCancelled(taskId))
    {
        switch (tStep)
        {
        case 80:
            UpdateCurrentPartySelection(&gPartyMenu.slotId, MENU_DIR_RIGHT);
            break;
        case 160:
            PlaySE(SE_SELECT);
            CreateSelectionWindow();
            break;
        case 240:
            PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[2]);
            sCursorOptions[sPartyMenuInternal->actions[0]].func(taskId);
            break;
        }
        ++tStep;
    }
}

// Pokedude uses item on his own Pokemon
static void Task_PartyMenuFromBag_Pokedude(u32 taskId)
{
    gTasks[taskId].tStep = 0;
    gTasks[taskId].func = Task_PartyMenuFromBag_PokedudeStep;
}

static void Task_PartyMenuFromBag_PokedudeStep(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (!gPaletteFade.active && !PartyMenuPokedudeIsCancelled(taskId))
    {
        if (tStep != 80)
            ++tStep;
        else
        {
            sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;
            gItemUseCB(taskId, Task_ClosePartyMenuAfterText);
        }
    }
}

#undef tStep

/////////////////////
// ACTIONS SUBMENU //
/////////////////////

static u32 DisplaySelectionWindow(u32 windowType)
{
    struct WindowTemplate window;
    u32 i, cursorDimension, fontAttribute;

    switch (windowType)
    {
    case SELECTWINDOW_ACTIONS:
        window = SetWindowTemplateFields(2, 19, 19 - (sPartyMenuInternal->numActions * 2), 10, sPartyMenuInternal->numActions * 2, 14, 0x2BF);
        break;
    case SELECTWINDOW_ITEM:
        window = sItemGiveTakeWindowTemplate;
        break;
    case SELECTWINDOW_MAIL:
        window = sMailReadTakeWindowTemplate;
        break;
    case SELECTWINDOW_MOVES:
        window = sMoveSelectWindowTemplate;
        break;
    case SELECTWINDOW_MOVE:
        window = sMoveRelearnDeleteWindowTemplate;
        break;
    }
    sPartyMenuInternal->windowId[0] = AddWindow(&window);
    DrawStdFrameWithCustomTileAndPalette(sPartyMenuInternal->windowId[0], FALSE, 0x4F, 13);
    
    if (windowType == SELECTWINDOW_MOVES)
        return sPartyMenuInternal->windowId[0];
    
    cursorDimension = GetMenuCursorDimensionByFont(2, 0);
    fontAttribute = GetFontAttribute(2, FONTATTR_LETTER_SPACING);
    
    for (i = 0; i < sPartyMenuInternal->numActions; ++i)
    {
        u32 action = sPartyMenuInternal->actions[i];
        bool32 isFieldMove = (action >= MENU_FIELD_MOVES);
        const u8 *text = isFieldMove ? gBattleMoves[sFieldMoves[action - MENU_FIELD_MOVES]].name : sCursorOptions[action].text;
        
        AddTextPrinterParameterized4(sPartyMenuInternal->windowId[0], 2, cursorDimension, (i * 16) + 2, fontAttribute, 0, sFontColorTable[isFieldMove ? 4 : 3], 0, text);
    }
    Menu_InitCursorInternal(sPartyMenuInternal->windowId[0], 2, 0, 2, 16, sPartyMenuInternal->numActions, 0, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    
    return sPartyMenuInternal->windowId[0];
}

static void SetPartyMonSelectionActions(struct Pokemon *mons, u32 slotId, u32 action)
{
    u32 i;

    if (action == ACTIONS_NONE)
        SetPartyMonFieldSelectionActions(mons, slotId);
    else
    {
        sPartyMenuInternal->numActions = sPartyMenuActionCounts[action];
        
        for (i = 0; i < sPartyMenuInternal->numActions; ++i)
            sPartyMenuInternal->actions[i] = sPartyMenuActions[action][i];
    }
}

static void AppendToList(u8 *list, u8 *cursor, u32 newEntry)
{
    list[*cursor] = newEntry;
    (*cursor)++;
}

static void SetPartyMonFieldSelectionActions(struct Pokemon *mons, u32 slotId)
{
    u32 i;

    sPartyMenuInternal->numActions = 0;
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SUMMARY);
    
    if (!IsTradedMon(&mons[slotId]))
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_NICKNAME);
    
    // Add field moves to action list
    for (i = 0; sFieldMoves[i] != FIELD_MOVE_END; ++i)
    {
        if (FindMoveSlotInMoveset(&mons[slotId], sFieldMoves[i]) != MAX_MON_MOVES)
            AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, i + MENU_FIELD_MOVES);
    }
    
    if (GetMonData(&mons[1], MON_DATA_SPECIES))
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_SWITCH);
    
    if (ItemIsMail(GetMonData(&mons[slotId], MON_DATA_HELD_ITEM)))
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MAIL);
    else
        AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_ITEM);
    
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_MOVES);
    
    AppendToList(sPartyMenuInternal->actions, &sPartyMenuInternal->numActions, MENU_CANCEL1);
}

static u32 GetPartySlotEntryStatus(s8 slot)
{
    if (!GetBattleEntryEligibility(&gPlayerParty[slot]))
        return 2;
    else if (HasPartySlotAlreadyBeenSelected(slot + 1))
        return 1;
    else
        return 0;
}

static u32 GetPartyMenuActionsTypeInBattle(struct Pokemon *mon)
{
    if (!GetMonData(&gPlayerParty[1], MON_DATA_SPECIES) || GetMonData(mon, MON_DATA_IS_EGG))
        return ACTIONS_SUMMARY_ONLY;
    else if (gPartyMenu.action == PARTY_ACTION_SEND_OUT)
        return ACTIONS_SEND_OUT;
    else
        return ACTIONS_SHIFT;
}

static u32 GetPartyMenuActionsType(struct Pokemon *mon)
{
    u32 actionType;

    switch (gPartyMenu.menuType)
    {
    case PARTY_MENU_TYPE_FIELD:
        if (GetMonData(mon, MON_DATA_IS_EGG))
            actionType = ACTIONS_SWITCH;
        else
            actionType = ACTIONS_NONE; // actions populated by SetPartyMonFieldSelectionActions
        break;
    case PARTY_MENU_TYPE_IN_BATTLE:
        actionType = GetPartyMenuActionsTypeInBattle(mon);
        break;
    case PARTY_MENU_TYPE_CHOOSE_HALF:
        switch (GetPartySlotEntryStatus(gPartyMenu.slotId))
        {
        default: // Not eligible
            actionType = ACTIONS_SUMMARY_ONLY;
            break;
        case 0: // Eligible
            actionType = ACTIONS_ENTER;
            break;
        case 1: // Already selected
            actionType = ACTIONS_NO_ENTRY;
            break;
        }
        break;
    case PARTY_MENU_TYPE_DAYCARE:
        actionType = GetMonData(mon, MON_DATA_IS_EGG) ? ACTIONS_SUMMARY_ONLY : ACTIONS_STORE;
        break;
    case PARTY_MENU_TYPE_UNION_ROOM_REGISTER:
        actionType = ACTIONS_REGISTER;
        break;
    case PARTY_MENU_TYPE_UNION_ROOM_TRADE:
        actionType = ACTIONS_TRADE;
        break;
    // The following have no selection actions (i.e. they exit immediately upon selection)
    default:
        actionType = ACTIONS_NONE;
        break;
    }
    return actionType;
}

static void CreateSelectionWindow(void)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];

    GetMonNickname(mon, gStringVar1);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(mon));
    DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MON);
}

static void Task_TryCreateSelectionWindow(u32 taskId)
{
    CreateSelectionWindow();
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void ShowMoveSelectWindow(u32 slot)
{
    u32 i, windowId = DisplaySelectionWindow(SELECTWINDOW_MOVES);
    u32 move, moveCount = 0, fontId = 2;

    for (i = 0; i < MAX_MON_MOVES; ++i)
    {
        move = GetMonData(&gPlayerParty[slot], MON_DATA_MOVE1 + i);
        
        AddTextPrinterParameterized(windowId, fontId, gBattleMoves[move].name,
                                    GetFontAttribute(fontId, FONTATTR_MAX_LETTER_WIDTH) + GetFontAttribute(fontId, FONTATTR_LETTER_SPACING),
                                    (i * 16) + 2, TEXT_SPEED_FF, NULL);
                                    
        if (move)
            ++moveCount;
    }
    Menu_InitCursor(windowId, fontId, 0, 2, 16, moveCount, FALSE);
    ScheduleBgCopyTilemapToVram(2);
}

static void CB2_ShowPokemonSummaryScreen(void)
{
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
        UpdatePartyToBattleOrder();
    
    ShowPokemonSummaryScreen(gPlayerParty, gPartyMenu.slotId, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuFromSummaryScreen, PSS_MODE_NORMAL);
}

static void CursorCB_Summary(u32 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_ShowPokemonSummaryScreen;
    Task_ClosePartyMenu(taskId);
}

static void CB2_ChangePokemonNicknamePartyScreen(void)
{
    SetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_NICKNAME, gStringVar2);
    CB2_ReturnToPartyMenuFromSummaryScreen();
}

static void CB2_ShowNicknameScreen(void)
{
    GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_NICKNAME, gStringVar3);
    GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_NICKNAME, gStringVar2);
    DoNamingScreen(NAMING_SCREEN_NAME_RATER, gStringVar2, GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES), GetMonGender(&gPlayerParty[gPartyMenu.slotId]), CB2_ChangePokemonNicknamePartyScreen);
}

static void CursorCB_Nickname(u32 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_ShowNicknameScreen;
    Task_ClosePartyMenu(taskId);
}

static void CursorCB_Moves(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_MOVES);
    DisplaySelectionWindow(SELECTWINDOW_MOVE);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MOVES);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CursorCB_RelearnMove(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    
    PlaySE(SE_SELECT);
    
    if (GetNumberOfRelearnableMoves(mon) == 0)
    {
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} has no moves\nto remember.{PAUSE_UNTIL_PRESS}"));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
    else
    {
        gSpecialVar_0x8004 = gPartyMenu.slotId;
        sPartyMenuInternal->exitCallback = ShowMoveTutorMenu;
        Task_ClosePartyMenu(taskId);
    }
}

static void CB2_DeleteMoveFromPartyMenu(void)
{
    ShowSelectMovePokemonSummaryScreen(gPlayerParty, gPartyMenu.slotId, gPlayerPartyCount - 1, CB2_ReturnToPartyMenuFromMoveDelete, 0);
    SetPokemonSummaryScreenMode(PSS_MODE_FORGET_MOVE);
}

static void CursorCB_DeleteMove(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    
    PlaySE(SE_SELECT);
    
    if (FindMoveSlotInMoveset(mon, MOVE_NONE) == 1) // Only knows one move
    {
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} can't forget\nthe only move it has.{PAUSE_UNTIL_PRESS}"));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
    else
    {
        sPartyMenuInternal->exitCallback = CB2_DeleteMoveFromPartyMenu;
        Task_ClosePartyMenu(taskId);
    }
}

static void CursorCB_Switch(u32 taskId)
{
    PlaySE(SE_SELECT);
    gPartyMenu.action = PARTY_ACTION_SWITCH;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    DisplayPartyMenuStdMessage(PARTY_MSG_MOVE_TO_WHERE);
    AnimatePartySlot(gPartyMenu.slotId, 1);
    gPartyMenu.slotId2 = gPartyMenu.slotId;
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void CursorCB_Cancel1(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    DisplayPartyMenuStdMessage(gPartyMenu.menuType == PARTY_MENU_TYPE_DAYCARE ? PARTY_MSG_CHOOSE_MON_FOR_DAYCARE : PARTY_MSG_CHOOSE_MON);
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void CursorCB_Item(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_ITEM);
    DisplaySelectionWindow(SELECTWINDOW_ITEM);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_ITEM);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void Task_GiveHoldItem(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId, FALSE);
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
        RemoveBagItem(gSpecialVar_ItemId, 1);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

void CB2_GiveHoldItem(void)
{
    if (!gSpecialVar_ItemId)
        CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_NONE, Task_TryCreateSelectionWindow);
    else
    {
        sPartyMenuItemId = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
        
        if (sPartyMenuItemId) // Already holding item
            CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_NONE, Task_SwitchHoldItemsPrompt);
        else if (ItemIsMail(gSpecialVar_ItemId)) // Give mail
        {
            RemoveBagItem(gSpecialVar_ItemId, 1);
            GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId);
            CB2_WriteMailToGiveMon();
        }
        else // Give item
            CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_NONE, Task_GiveHoldItem);
    }
}

static void Task_DisplayGaveMailFromPartyMessage(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        if (!sPartyMenuItemId)
            DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], gSpecialVar_ItemId, FALSE);
        else
            DisplaySwitchedHeldItemMessage(gSpecialVar_ItemId, sPartyMenuItemId, FALSE);
        
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

static void Task_DisplayGaveMailFromBagMessage(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        if (sPartyMenuItemId)
            DisplaySwitchedHeldItemMessage(gPartyMenu.bagItem, sPartyMenuItemId, FALSE);
        else
            DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId], gPartyMenu.bagItem, FALSE);
        
        gTasks[taskId].func = Task_UpdateHeldItemSpriteAndClosePartyMenu;
    }
}

static void CB2_ReturnToPartyMenuFromWritingMail(void)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    TaskFunc func;
    
    if (!gSpecialVar_Result) // Canceled writing mail
    {
        u32 item = GetMonData(mon, MON_DATA_HELD_ITEM);
        
        TakeMailFromMon(mon);
        SetMonData(mon, MON_DATA_HELD_ITEM, &sPartyMenuItemId);
        RemoveBagItem(sPartyMenuItemId, 1);
        AddBagItem(item, 1);
        func = Task_TryCreateSelectionWindow;
    }
    else // Wrote mail
        func = Task_DisplayGaveMailFromPartyMessage;
        
    CB2_ReturnToPartyMenuWithFollowUpTask(PARTY_MSG_CHOOSE_MON, func);
}

static void CB2_WriteMailToGiveMon(void)
{
    DoEasyChatScreen(EASY_CHAT_TYPE_MAIL, gSaveBlock1Ptr->mail[GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MAIL)].words, CB2_ReturnToPartyMenuFromWritingMail);
}

void CB2_SelectBagItemToGive(void)
{
    GoToBagMenu(ITEMMENULOCATION_PARTY, OPEN_BAG_LAST, CB2_GiveHoldItem);
}

static void CursorCB_Give(u32 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_SelectBagItemToGive;
    Task_ClosePartyMenu(taskId);
}

static void CursorCB_TakeItem(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 item = GetMonData(mon, MON_DATA_HELD_ITEM);

    PlaySE(SE_SELECT);
    
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    
    switch (TryTakeMonItem(mon, item))
    {
    case 0: // Not holding item
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, sText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        break;
    case 1: // No room to take item
        BufferBagFullCantTakeItemMessage(item);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        break;
    default: // Took item
        DisplayTookHeldItemMessage(mon, item, TRUE);
        break;
    }
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_UpdateHeldItemSprite;
}

static void Task_MoveItem(u32 taskId)
{
    s8 *slotPtr;
    u8 buffer[100];
    u32 species, newSpecies, item1, item2;
    
    if (gPaletteFade.active || sub_80BF748())
        return;
    
    slotPtr = GetCurrentPartySlotPtr();
    
    switch (PartyMenuButtonHandler(slotPtr))
    {
    case 1: // Selected mon
        if (GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_IS_EGG) || gPartyMenu.slotId == gPartyMenu.slotId2)
        {
            PlaySE(SE_FAILURE);
            return;
        }
        PlaySE(SE_SELECT);
    
        gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
        
        item1 = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_HELD_ITEM);
        item2 = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_HELD_ITEM);
        
        species = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_SPECIES);
    
        if (ItemIsMail(item2))
            TakeMailFromMon(&gPlayerParty[gPartyMenu.slotId2]);
            
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId], item2);
        
        gMain.inParty = FALSE; // Temporary disable it for second mon sprite icon reload
        GiveItemToMon(&gPlayerParty[gPartyMenu.slotId2], item1);
        newSpecies = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_SPECIES);
    
        if (newSpecies != species)
        {
            UpdatePartyMonIconSpecies(&sPartyMenuBoxes[gPartyMenu.slotId2], newSpecies); // Update second mon species
            PlayCry_Normal(newSpecies, 0);
        }
    
        gMain.inParty = TRUE;
    
        if (!item2)
            DisplayGaveHeldItemMessage(&gPlayerParty[gPartyMenu.slotId2], item1, TRUE);
        else
        {
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId], gStringVar1);
            CopyItemName(item1, gStringVar2);
            StringExpandPlaceholders(buffer, COMPOUND_STRING("{STR_VAR_1}'s {STR_VAR_2} and\l"));
            StringAppend(buffer, COMPOUND_STRING("{STR_VAR_1}'s\l{STR_VAR_2} were swapped!{PAUSE_UNTIL_PRESS}"));
            GetMonNickname(&gPlayerParty[gPartyMenu.slotId2], gStringVar1);
            CopyItemName(item2, gStringVar2);
            StringExpandPlaceholders(gStringVar4, buffer);
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
        }
        AnimatePartySlot(gPartyMenu.slotId2, 0);
        AnimatePartySlot(gPartyMenu.slotId, 1);
        
        gTasks[taskId].func = Task_UpdateHeldItemSpritesAfterMoveItems;
        break;
    case 2: // Selected Cancel
        HandleChooseMonCancel(taskId, slotPtr);
        break;
    }
}

static void CursorCB_MoveItem(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    
    if (GetMonData(mon, MON_DATA_HELD_ITEM))
    {
        gPartyMenu.action = PARTY_ACTION_SWITCH;
        DisplayPartyMenuStdMessage(PARTY_MSG_MOVE_TO_WHERE);
        AnimatePartySlot(gPartyMenu.slotId, 1);
        gPartyMenu.slotId2 = gPartyMenu.slotId;
        gTasks[taskId].func = Task_MoveItem;
    }
    else
    {
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, sText_PkmnNotHolding);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_UpdateHeldItemSprite;
    }
}

static void CursorCB_Mail(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, ACTIONS_MAIL);
    DisplaySelectionWindow(SELECTWINDOW_MAIL);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MAIL);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static void CB2_ReadHeldMail(void)
{
    ReadMail(&gSaveBlock1Ptr->mail[GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_MAIL)], CB2_ReturnToPartyMenuFromReadingMail, TRUE);
}

static void CursorCB_Read(u32 taskId)
{
    PlaySE(SE_SELECT);
    sPartyMenuInternal->exitCallback = CB2_ReadHeldMail;
    Task_ClosePartyMenu(taskId);
}

static void CursorCB_TakeMail(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    DisplayPartyMenuMessage(COMPOUND_STRING("Send the removed Mail to\nyour PC?"), TRUE);
    gTasks[taskId].func = Task_SendMailToPCYesNo;
}

static void CursorCB_Cancel2(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    SetPartyMonSelectionActions(gPlayerParty, gPartyMenu.slotId, GetPartyMenuActionsType(&gPlayerParty[gPartyMenu.slotId]));
    DisplaySelectionWindow(SELECTWINDOW_ACTIONS);
    DisplayPartyMenuStdMessage(PARTY_MSG_DO_WHAT_WITH_MON);
    gTasks[taskId].data[0] = 0xFF;
    gTasks[taskId].func = Task_HandleSelectionMenuInput;
}

static bool32 TrySwitchInPokemon(void)
{
    u32 i, newSlot, battlePartySlot, slot = gPartyMenu.slotId;

    if (SelectedPartnerSlotInMulti(slot))
    {
        StringCopy(gStringVar1, GetTrainerPartnerName());
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("You can't switch {STR_VAR_1}'s\nPokémon with one of yours!{PAUSE_UNTIL_PRESS}"));
        return FALSE;
    }
    else if (!GetMonData(&gPlayerParty[slot], MON_DATA_HP))
    {
        GetMonNickname(&gPlayerParty[slot], gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} has no energy\nleft to battle!{PAUSE_UNTIL_PRESS}"));
        return FALSE;
    }
    battlePartySlot = GetPartyIdFromBattleSlot(slot);
    
    for (i = 0; i < gBattlersCount; ++i)
    {
        if ((gBattleTypeFlags & BATTLE_TYPE_TWO_VS_ONE) && GetBattlerPosition(i) == B_POSITION_PLAYER_RIGHT)
            continue;
        
        if (GetBattlerSide(i) == B_SIDE_PLAYER && battlePartySlot == gBattlerPartyIndexes[i])
        {
            GetMonNickname(&gPlayerParty[slot], gStringVar1);
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} is already\nin battle!{PAUSE_UNTIL_PRESS}"));
            return FALSE;
        }
    }
    
    if (GetMonData(&gPlayerParty[slot], MON_DATA_IS_EGG))
    {
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("An Egg can't battle!{PAUSE_UNTIL_PRESS}"));
        return FALSE;
    }
    else if (battlePartySlot == gBattleStruct->playerPartyIdx)
    {
        GetMonNickname(&gPlayerParty[slot], gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} has already been\nselected.{PAUSE_UNTIL_PRESS}"));
        return FALSE;
    }
    else if (gPartyMenu.action == PARTY_ACTION_ABILITY_PREVENTS)
    {
        SetMonPreventsSwitchingString();
        return FALSE;
    }
    else if (gPartyMenu.action == PARTY_ACTION_CANT_SWITCH)
    {
        GetMonNickname(&gPlayerParty[GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[gBattlerInMenuId])], gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} can't be switched\nout!{PAUSE_UNTIL_PRESS}"));
        return FALSE;
    }
    else
    {
        gSelectedMonPartyId = battlePartySlot;
        gPartyMenuUseExitCallback = TRUE;
        newSlot = GetPartyIdFromBattlePartyId(gBattlerPartyIndexes[gBattlerInMenuId]);
        SwitchPartyMonSlots(newSlot, slot);
        SwapPartyPokemon(&gPlayerParty[newSlot], &gPlayerParty[slot]);
        return TRUE;
    }
}

static void CursorCB_SendMon(u32 taskId)
{
    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    
    if (TrySwitchInPokemon())
        Task_ClosePartyMenu(taskId);
    else
    {
        // gStringVar4 below is the error message buffered by TrySwitchInPokemon
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
}

static void CursorCB_Enter(u32 taskId)
{
    u32 i, maxBattlers;
    const u8 *str;
    
    if (gPartyMenu.chooseMonsBattleType == CHOOSE_MONS_FOR_UNION_ROOM_BATTLE)
    {
        maxBattlers = 2;
        str = COMPOUND_STRING("No more than two Pokémon\nmay enter.{PAUSE_UNTIL_PRESS}");
    }
    else
    {
        maxBattlers = 3;
        str = COMPOUND_STRING("No more than three Pokémon\nmay enter.{PAUSE_UNTIL_PRESS}");
    }
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    
    for (i = 0; i < maxBattlers; ++i)
    {
        if (gSelectedOrderFromParty[i] == 0)
        {
            PlaySE(SE_SELECT);
            
            gSelectedOrderFromParty[i] = gPartyMenu.slotId + 1;
            
            DisplayPartyPokemonDescriptionText(i + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
            
            if (i == (maxBattlers - 1))
                MoveCursorToConfirm();
            
            DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
            gTasks[taskId].func = Task_HandleChooseMonInput;
            return;
        }
    }
    PlaySE(SE_FAILURE);
    DisplayPartyMenuMessage(str, TRUE);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void CursorCB_NoEntry(u32 taskId)
{
    u32 i;

    PlaySE(SE_SELECT);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    
    for (i = 0; i < 3; ++i)
    {
        if (gSelectedOrderFromParty[i] == gPartyMenu.slotId + 1)
        {
            gSelectedOrderFromParty[i] = 0;
            
            switch (i)
            {
            case 0:
                gSelectedOrderFromParty[0] = gSelectedOrderFromParty[1];
                gSelectedOrderFromParty[1] = gSelectedOrderFromParty[2];
                gSelectedOrderFromParty[2] = 0;
                break;
            case 1:
                gSelectedOrderFromParty[1] = gSelectedOrderFromParty[2];
                gSelectedOrderFromParty[2] = 0;
                break;
            }
            break;
        }
    }
    DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_ABLE_3, &sPartyMenuBoxes[gPartyMenu.slotId], 1);
    
    if (gSelectedOrderFromParty[0] != 0)
        DisplayPartyPokemonDescriptionText(PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gSelectedOrderFromParty[0] - 1], 1);
    
    if (gSelectedOrderFromParty[1] != 0)
        DisplayPartyPokemonDescriptionText(1 + PARTYBOX_DESC_FIRST, &sPartyMenuBoxes[gSelectedOrderFromParty[1] - 1], 1);
    
    DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

static void CursorCB_Store(u32 taskId)
{
    PlaySE(SE_SELECT);
    gSpecialVar_0x8004 = gPartyMenu.slotId;
    Task_ClosePartyMenu(taskId);
}

// Register mon for the Trading Board in Union Room
static void CursorCB_Register(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    
    switch (CanRegisterMonForTradingBoard(*(struct GFtgtGnameSub *)GetHostRFUtgtGname(), GetMonData(mon, MON_DATA_SPECIES2), GetMonData(mon, MON_DATA_SPECIES)))
    {
    case CANT_REGISTER_MON:
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("That Pokémon can't be traded\nnow."));
        break;
    case CANT_REGISTER_EGG:
        StringExpandPlaceholders(gStringVar4, gText_EggCantBeTradedNow);
        break;
    default:
        PlaySE(SE_SELECT);
        Task_ClosePartyMenu(taskId);
        return;
    }
    PlaySE(SE_FAILURE);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    StringAppend(gStringVar4, sText_PauseUntilPress);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

static void CursorCB_Trade1(u32 taskId)
{
    u32 species = GetMonData(&gPlayerParty[gPartyMenu.slotId], MON_DATA_SPECIES2);
    u32 stringId = GetUnionRoomTradeMessageId(*(struct GFtgtGnameSub *)GetHostRFUtgtGname(), gPartnerTgtGnameSub, species, gUnionRoomOfferedSpecies, gUnionRoomRequestedMonType);

    if (stringId != UR_TRADE_MSG_NONE)
    {
        StringExpandPlaceholders(gStringVar4, sUnionRoomTradeMessages[stringId - 1]);
        PlaySE(SE_FAILURE);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
        PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
        StringAppend(gStringVar4, sText_PauseUntilPress);
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
    }
    else
    {
        PlaySE(SE_SELECT);
        Task_ClosePartyMenu(taskId);
    }
}

static void Task_CancelAfterAorBPress(u32 taskId)
{
    if ((gMain.newKeys & A_BUTTON) || (gMain.newKeys & B_BUTTON))
        CursorCB_Cancel1(taskId);
}

static void CursorCB_FieldMove(u32 taskId)
{
    u32 fieldMove = sPartyMenuInternal->actions[Menu_GetCursorPos()] - MENU_FIELD_MOVES;

    PlaySE(SE_SELECT);
    
    if (sFieldMoveCursorCallbacks[fieldMove].fieldMoveFunc == NULL)
        return;
    
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    
    if (MenuHelpers_LinkSomething() || InUnionRoom())
    {
        if (fieldMove == FIELD_MOVE_MILK_DRINK || fieldMove == FIELD_MOVE_SOFT_BOILED)
            DisplayPartyMenuStdMessage(PARTY_MSG_CANT_USE_HERE);
        else
            DisplayPartyMenuStdMessage(sFieldMoveCursorCallbacks[fieldMove].msgId);
        
        gTasks[taskId].func = Task_CancelAfterAorBPress;
    }
    else
    {
        // All field moves before WATERFALL are HMs.
        if (fieldMove < FIELD_MOVE_WATERFALL && !FlagGet(FLAG_BADGE01_GET + fieldMove))
        {
            DisplayPartyMenuMessage(COMPOUND_STRING("This can't be used until a new\nBadge is obtained.{PAUSE_UNTIL_PRESS}"), TRUE);
            gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
        }
        else if (sFieldMoveCursorCallbacks[fieldMove].fieldMoveFunc()) // Can use the field move
        {
            switch (fieldMove)
            {
            case FIELD_MOVE_MILK_DRINK:
            case FIELD_MOVE_SOFT_BOILED:
                ChooseMonForSoftboiled(taskId);
                break;
            case FIELD_MOVE_TELEPORT:
                GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->lastHealLocation.mapGroup, gSaveBlock1Ptr->lastHealLocation.mapNum)->regionMapSectionId);
                StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Want to return to the healing spot\nused last in {STR_VAR_1}?"));
                DisplayFieldMoveExitAreaMessage(taskId);
                sPartyMenuInternal->data[0] = fieldMove;
                break;
            case FIELD_MOVE_DIG:
                GetMapName(gStringVar1, Overworld_GetMapHeaderByGroupAndId(gSaveBlock1Ptr->escapeWarp.mapGroup, gSaveBlock1Ptr->escapeWarp.mapNum)->regionMapSectionId);
                StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Want to escape from here and return\nto {STR_VAR_1}?"));
                DisplayFieldMoveExitAreaMessage(taskId);
                sPartyMenuInternal->data[0] = fieldMove;
                break;
            default:
                gPartyMenu.exitCallback = CB2_ReturnToField;
                Task_ClosePartyMenu(taskId);
                break;
            }
        }
        else // Cant use field move
        {
            switch (fieldMove)
            {
            case FIELD_MOVE_FLASH:
                DisplayCantUseFlashMessage();
                break;
            default:
                DisplayPartyMenuStdMessage(sFieldMoveCursorCallbacks[fieldMove].msgId);
                break;
            }
            gTasks[taskId].func = Task_CancelAfterAorBPress;
        }
    }
}

/////////////////////
// SWITCHING SLOTS //
/////////////////////

#define tSlot1Left     data[0]
#define tSlot1Top      data[1]
#define tSlot1Width    data[2]
#define tSlot1Height   data[3]
#define tSlot2Left     data[4]
#define tSlot2Top      data[5]
#define tSlot2Width    data[6]
#define tSlot2Height   data[7]
#define tSlot1Offset   data[8]
#define tSlot2Offset   data[9]
#define tSlot1SlideDir data[10]
#define tSlot2SlideDir data[11]

static void SwitchSelectedMons(u32 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 windowIds[2];

    if (gPartyMenu.slotId2 == gPartyMenu.slotId)
        FinishTwoMonAction(taskId);
    else
    {
        // Initialize switching party mons slide animation
        windowIds[0] = sPartyMenuBoxes[gPartyMenu.slotId].windowId;
        tSlot1Left = GetWindowAttribute(windowIds[0], WINDOW_TILEMAP_LEFT);
        tSlot1Top = GetWindowAttribute(windowIds[0], WINDOW_TILEMAP_TOP);
        tSlot1Width = GetWindowAttribute(windowIds[0], WINDOW_WIDTH);
        tSlot1Height = GetWindowAttribute(windowIds[0], WINDOW_HEIGHT);
        tSlot1Offset = 0;
        if (tSlot1Width == 10)
            tSlot1SlideDir = -1;
        else
            tSlot1SlideDir = 1;
        
        windowIds[1] = sPartyMenuBoxes[gPartyMenu.slotId2].windowId;
        tSlot2Left = GetWindowAttribute(windowIds[1], WINDOW_TILEMAP_LEFT);
        tSlot2Top = GetWindowAttribute(windowIds[1], WINDOW_TILEMAP_TOP);
        tSlot2Width = GetWindowAttribute(windowIds[1], WINDOW_WIDTH);
        tSlot2Height = GetWindowAttribute(windowIds[1], WINDOW_HEIGHT);
        tSlot2Offset = 0;
        if (tSlot2Width == 10)
            tSlot2SlideDir = -1;
        else
            tSlot2SlideDir = 1;
        
        sSlot1TilemapBuffer = Alloc(tSlot1Width * (tSlot1Height << 1));
        sSlot2TilemapBuffer = Alloc(tSlot2Width * (tSlot2Height << 1));
        
        CopyToBufferFromBgTilemap(0, sSlot1TilemapBuffer, tSlot1Left, tSlot1Top, tSlot1Width, tSlot1Height);
        CopyToBufferFromBgTilemap(0, sSlot2TilemapBuffer, tSlot2Left, tSlot2Top, tSlot2Width, tSlot2Height);
        
        ClearWindowTilemap(windowIds[0]);
        ClearWindowTilemap(windowIds[1]);
        
        gPartyMenu.action = PARTY_ACTION_SWITCHING;
        
        AnimatePartySlot(gPartyMenu.slotId, 1);
        AnimatePartySlot(gPartyMenu.slotId2, 1);
        
        SlidePartyMenuBoxOneStep(taskId);
        
        gTasks[taskId].func = Task_SlideSelectedSlotsOffscreen;
    }
}

void SwitchPartyMonSlots(u32 slot, u32 slot2)
{
    u32 partyId = GetPartyIdFromBattleSlot(slot);
    SetPartyIdAtBattleSlot(slot, GetPartyIdFromBattleSlot(slot2));
    SetPartyIdAtBattleSlot(slot2, partyId);
}

// returns FALSE if the slot has slid fully offscreen / back onscreen
static bool32 TryMovePartySlot(s16 x, s16 width, u8 *leftMove, u8 *newX, u8 *newWidth)
{
    if ((x + width) < 0)
        return FALSE;
    else if (x > 31)
        return FALSE;
    
    if (x < 0)
    {
        *leftMove = x * -1;
        *newX = 0;
        *newWidth = width + x;
    }
    else
    {
        *leftMove = 0;
        *newX = x;
        if ((x + width) > 31)
            *newWidth = 32 - x;
        else
            *newWidth = width;
    }
    return TRUE;
}

static void MoveAndBufferPartySlot(const void *rectSrc, s16 x, s16 y, s16 width, s16 height, s16 dir)
{
    // The use of the dimension parameters here is a mess
    u8 leftMove, newX, newWidth; // leftMove is used as a srcX, newX is used as both x and srcHeight, newWidth is used as both width and destY

    if (TryMovePartySlot(x, width, &leftMove, &newX, &newWidth))
    {
        FillBgTilemapBufferRect_Palette0(0, 0, newX, y, newWidth, height);
        
        if (TryMovePartySlot(x + dir, width, &leftMove, &newX, &newWidth))
            CopyRectToBgTilemapBufferRect(0, rectSrc, leftMove, 0, width, height, newX, y, newWidth, height, 17, 0, 0);
    }
}

static void MovePartyMenuBoxSprites(struct PartyMenuBox *menuBox, s16 offset)
{
    gSprites[menuBox->pokeballSpriteId].x2 += offset * 8;
    gSprites[menuBox->itemSpriteId].x2 += offset * 8;
    gSprites[menuBox->monSpriteId].x2 += offset * 8;
    gSprites[menuBox->statusSpriteId].x2 += offset * 8;
}

static void SlidePartyMenuBoxSpritesOneStep(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tSlot1SlideDir != 0)
        MovePartyMenuBoxSprites(&sPartyMenuBoxes[gPartyMenu.slotId], tSlot1SlideDir);
    
    if (tSlot2SlideDir != 0)
        MovePartyMenuBoxSprites(&sPartyMenuBoxes[gPartyMenu.slotId2], tSlot2SlideDir);
}

static void SlidePartyMenuBoxOneStep(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (tSlot1SlideDir != 0)
        MoveAndBufferPartySlot(sSlot1TilemapBuffer, tSlot1Left + tSlot1Offset, tSlot1Top, tSlot1Width, tSlot1Height, tSlot1SlideDir);
    
    if (tSlot2SlideDir != 0)
        MoveAndBufferPartySlot(sSlot2TilemapBuffer, tSlot2Left + tSlot2Offset, tSlot2Top, tSlot2Width, tSlot2Height, tSlot2SlideDir);
    
    ScheduleBgCopyTilemapToVram(0);
}

static void Task_SlideSelectedSlotsOffscreen(u32 taskId)
{
    s16 *data = gTasks[taskId].data;
    u16 slidingSlotPositions[2];

    SlidePartyMenuBoxOneStep(taskId);
    SlidePartyMenuBoxSpritesOneStep(taskId);
    
    tSlot1Offset += tSlot1SlideDir;
    tSlot2Offset += tSlot2SlideDir;
    
    slidingSlotPositions[0] = tSlot1Left + tSlot1Offset;
    slidingSlotPositions[1] = tSlot2Left + tSlot2Offset;
    
    // Both slots have slid offscreen
    if (slidingSlotPositions[0] > 33 && slidingSlotPositions[1] > 33)
    {
        tSlot1SlideDir *= -1;
        tSlot2SlideDir *= -1;
        
        SwitchPartyMon();
        
        DisplayPartyPokemonData(gPartyMenu.slotId);
        DisplayPartyPokemonData(gPartyMenu.slotId2);
        
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        
        CopyToBufferFromBgTilemap(0, sSlot1TilemapBuffer, tSlot1Left, tSlot1Top, tSlot1Width, tSlot1Height);
        CopyToBufferFromBgTilemap(0, sSlot2TilemapBuffer, tSlot2Left, tSlot2Top, tSlot2Width, tSlot2Height);
        
        ClearWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        ClearWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        
        gTasks[taskId].func = Task_SlideSelectedSlotsOnscreen;
    }
}

static void Task_SlideSelectedSlotsOnscreen(u32 taskId)
{
    s16 *data = gTasks[taskId].data;

    SlidePartyMenuBoxOneStep(taskId);
    SlidePartyMenuBoxSpritesOneStep(taskId);

    // Both slots have slide back onscreen
    if (tSlot1SlideDir == 0 && tSlot2SlideDir == 0)
    {
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId].windowId);
        PutWindowTilemap(sPartyMenuBoxes[gPartyMenu.slotId2].windowId);
        
        ScheduleBgCopyTilemapToVram(0);
        
        Free(sSlot1TilemapBuffer);
        Free(sSlot2TilemapBuffer);
        
        FinishTwoMonAction(taskId);
    }
    else // Continue sliding
    {
        tSlot1Offset += tSlot1SlideDir;
        tSlot2Offset += tSlot2SlideDir;
        
        if (tSlot1Offset == 0)
            tSlot1SlideDir = 0;
        
        if (tSlot2Offset == 0)
            tSlot2SlideDir = 0;
    }
}

static void SwitchMenuBoxSprites(u8 *spriteIdPtr1, u8 *spriteIdPtr2)
{
    u32 spriteIdBuffer = *spriteIdPtr1;
    u16 xBuffer1, yBuffer1, xBuffer2, yBuffer2;

    *spriteIdPtr1 = *spriteIdPtr2;
    *spriteIdPtr2 = spriteIdBuffer;
    
    xBuffer1 = gSprites[*spriteIdPtr1].x;
    yBuffer1 = gSprites[*spriteIdPtr1].y;
    
    xBuffer2 = gSprites[*spriteIdPtr1].x2;
    yBuffer2 = gSprites[*spriteIdPtr1].y2;
    
    gSprites[*spriteIdPtr1].x = gSprites[*spriteIdPtr2].x;
    gSprites[*spriteIdPtr1].y = gSprites[*spriteIdPtr2].y;
    
    gSprites[*spriteIdPtr1].x2 = gSprites[*spriteIdPtr2].x2;
    gSprites[*spriteIdPtr1].y2 = gSprites[*spriteIdPtr2].y2;
    
    gSprites[*spriteIdPtr2].x = xBuffer1;
    gSprites[*spriteIdPtr2].y = yBuffer1;
    
    gSprites[*spriteIdPtr2].x2 = xBuffer2;
    gSprites[*spriteIdPtr2].y2 = yBuffer2;
}

static void SwitchPartyMon(void)
{
    struct PartyMenuBox *menuBoxes[2];

    menuBoxes[0] = &sPartyMenuBoxes[gPartyMenu.slotId];
    menuBoxes[1] = &sPartyMenuBoxes[gPartyMenu.slotId2];
    
    SwapPartyPokemon(&gPlayerParty[gPartyMenu.slotId], &gPlayerParty[gPartyMenu.slotId2]);
    
    SwitchMenuBoxSprites(&menuBoxes[0]->pokeballSpriteId, &menuBoxes[1]->pokeballSpriteId);
    SwitchMenuBoxSprites(&menuBoxes[0]->itemSpriteId, &menuBoxes[1]->itemSpriteId);
    SwitchMenuBoxSprites(&menuBoxes[0]->monSpriteId, &menuBoxes[1]->monSpriteId);
    SwitchMenuBoxSprites(&menuBoxes[0]->statusSpriteId, &menuBoxes[1]->statusSpriteId);
}

// Finish switching mons or using Softboiled
static void FinishTwoMonAction(u32 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[1]);
    gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
    AnimatePartySlot(gPartyMenu.slotId, 0);
    gPartyMenu.slotId = gPartyMenu.slotId2;
    AnimatePartySlot(gPartyMenu.slotId2, 1);
    DisplayPartyMenuStdMessage(PARTY_MSG_CHOOSE_MON);
    gTasks[taskId].func = Task_HandleChooseMonInput;
}

#undef tSlot1Left
#undef tSlot1Top
#undef tSlot1Width
#undef tSlot1Height
#undef tSlot2Left
#undef tSlot2Top
#undef tSlot2Width
#undef tSlot2Height
#undef tSlot1Offset
#undef tSlot2Offset
#undef tSlot1SlideDir
#undef tSlot2SlideDir

//////////////
// ITEM USE //
//////////////

void CB2_ShowPartyMenuForItemUse(void)
{
    MainCallback callback = CB2_ReturnToBagMenu;
    u32 i, partyLayout, menuType, msgId;
    TaskFunc task;

    if (gMain.inBattle)
    {
        menuType = PARTY_MENU_TYPE_IN_BATTLE;
        partyLayout = GetPartyLayoutFromBattleType();
    }
    else
    {
        menuType = PARTY_MENU_TYPE_FIELD;
        partyLayout = PARTY_LAYOUT_SINGLE;
    }

    if (ItemId_GetFieldFunc(gSpecialVar_ItemId) == FieldUseFunc_SacredAsh)
    {
        gPartyMenu.slotId = 0;
        for (i = 0; i < PARTY_SIZE; ++i)
        {
            if (GetMonData(&gPlayerParty[i], MON_DATA_SPECIES) && !GetMonData(&gPlayerParty[i], MON_DATA_HP))
            {
                gPartyMenu.slotId = i;
                break;
            }
        }
        
        if (ItemId_GetPocket(gSpecialVar_ItemId) == POCKET_BERRY_POUCH)
            callback = CB2_ReturnToBerryPouchMenu;
        
        task = Task_SetSacredAshCB;
        msgId = PARTY_MSG_NONE;
    }
    else
    {
        switch (ItemId_GetPocket(gSpecialVar_ItemId))
        {
        default:
            msgId = PARTY_MSG_USE_ON_WHICH_MON;
            break;
        case POCKET_TM_CASE:
            msgId = PARTY_MSG_TEACH_WHICH_MON;
            callback = CB2_ReturnToTMCaseMenu;
            break;
        case POCKET_BERRY_POUCH:
            msgId = PARTY_MSG_USE_ON_WHICH_MON;
            callback = CB2_ReturnToBerryPouchMenu;
            break;
        }
        task = Task_HandleChooseMonInput;
    }
    InitPartyMenu(menuType, partyLayout, PARTY_ACTION_USE_ITEM, TRUE, msgId, task, callback);
}

u32 GetItemUseAnimFollowUpCBIdByItemType(u32 itemId)
{
    if (ItemId_GetPocket(itemId) == POCKET_TM_CASE)
        return ITEMUSE_FOLLOWUP_TM;
    else if (ItemId_GetFieldFunc(itemId) == FieldUseFunc_EvoItem)
        return ITEMUSE_FOLLOWUP_EVOLUTION_ITEM;
    else
        return ITEMUSE_FOLLOWUP_MEDICINE;
}

static void CB2_DoUseItemAnim(void)
{
    StartUseItemAnim_Normal(gPartyMenu.slotId, gSpecialVar_ItemId, sItemUseAnimFollowUpCallbacks[GetItemUseAnimFollowUpCBIdByItemType(gSpecialVar_ItemId)]);
}

static void Task_DoUseItemAnim(u32 taskId)
{
    sPartyMenuInternal->exitCallback = CB2_DoUseItemAnim;
    Task_ClosePartyMenu(taskId);
}

static void CB2_UseMedicineItem(void)
{
    InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, ShouldUseMedicineItemAgain() ? PARTY_ACTION_USE_ITEM : PARTY_ACTION_CHOOSE_MON, gPartyMenu.slotId, PARTY_MSG_NONE, Task_SetSacredAshCB, gPartyMenu.exitCallback);
}

static void CB2_UseTMItem(void)
{
    if (PSA_IsCancelDisabled())
    {
        AdjustFriendship(&gPlayerParty[gPartyMenu.slotId], FRIENDSHIP_EVENT_LEARN_TMHM);
        SetMainCallback2(gPartyMenu.exitCallback);
    }
    else
        CB2_UseMedicineItem();
}

static void CB2_UseTMItemAfterForgetingMove(void)
{
    if (PSA_IsCancelDisabled())
    {
        struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
        u32 moveIdx = GetMoveSlotToReplace();
        
        RemoveMonPPBonus(mon, moveIdx);
        SetMonMoveSlot(mon, ItemId_GetHoldEffectParam(gSpecialVar_ItemId), moveIdx);
        AdjustFriendship(mon, FRIENDSHIP_EVENT_LEARN_TMHM);
        SetMainCallback2(gPartyMenu.exitCallback);
    }
    else
        InitPartyMenu(gPartyMenu.menuType, KEEP_PARTY_LAYOUT, gPartyMenu.action, gPartyMenu.slotId, PARTY_MSG_NONE, Task_SetSacredAshCB, gPartyMenu.exitCallback);
}

static void CB2_UseEvolutionItem(void)
{
    u32 slot = gPartyMenu.slotId;
    gCB2_AfterEvolution = gPartyMenu.exitCallback;
    BeginEvolutionScene(&gPlayerParty[slot], GetEvolutionTargetSpecies(slot, EVO_MODE_ITEM_USE, gSpecialVar_ItemId, NULL, FALSE), 0, slot);
    RemoveBagItem(gSpecialVar_ItemId, 1);
}

static void Task_WaitFormChangeAnim(u32 taskId)
{
    struct Pokemon *mon;
    
    if (IsFormChangeAnimFinished())
    {
        mon = (struct Pokemon*)GetWordTaskArg(taskId, 1);
        
        SetMonData(mon, MON_DATA_SPECIES, &gTasks[taskId].data[0]);
        CalculateMonStats(mon);
        TrySetMonFormChangeCountdown(mon);
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("{STR_VAR_1} changed Forme!{PAUSE_UNTIL_PRESS}"));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = Task_TryLearnPostFormeChangeMove;
    }
}

// fusionState's
// 0 = no fusion
// 1 = fuse
// 2 = defuse
static void DoUseItemFormChangeAnim(u32 taskId, struct Pokemon *mon, u32 newSpecies, u32 fusionState)
{
    struct Sprite *sprite1 = &gSprites[sPartyMenuBoxes[gPartyMenu.slotId].monSpriteId];
    struct Sprite *sprite2 = fusionState == 1 ? &gSprites[sPartyMenuBoxes[gPartyMenu.slotId2].monSpriteId] : NULL;
    
    DoFormChangeAnim(ItemId_GetHoldEffectParam(gSpecialVar_ItemId), newSpecies, (fusionState != 0), sprite1, sprite2);
    gTasks[taskId].data[0] = newSpecies;
    SetWordTaskArg(taskId, 1, (u32)mon);
    gTasks[taskId].func = Task_WaitFormChangeAnim;
}

static void Task_SetSacredAshCB(u32 taskId)
{
    if (!gPaletteFade.active)
    {
        if (gPartyMenu.menuType == PARTY_MENU_TYPE_IN_BATTLE)
            sPartyMenuInternal->exitCallback = CB2_SetUpExitToBattleScreen;
        
        gItemUseCB(taskId, Task_ClosePartyMenuAfterText);
    }
}

// Restore mon's HP
static void ItemUseDoHPHeal(struct Pokemon *mon, u16 oldHP, u16 newHP, u16 healAmount, u32 battleMon)
{
    if (battleMon != MAX_BATTLERS_COUNT) // Use HP heal item in battle, hp restore are handled in the battle script
        gBattleMoveDamage = -healAmount;
    else
    {
        if (newHP > GetMonData(mon, MON_DATA_MAX_HP))
            newHP = GetMonData(mon, MON_DATA_MAX_HP);
        
        if (sMedicineItemData.savedItemUseCB == ItemUseCB_Medicine && !gMain.inBattle)
        {
            sMedicineItemData.oldHP = oldHP;
            sMedicineItemData.newHP = newHP;
        }
        else // Basically for Sacred Ash
            SetMonData(mon, MON_DATA_HP, &newHP);
    }
}

// Revives a mon
static void ItemUseDoRevive(struct Pokemon *mon, u16 newHP, u32 battleMon)
{
    if (battleMon != MAX_BATTLERS_COUNT)
    {
        if (IsDoubleBattleForBattler(gBattlerInMenuId))
            gBattleStruct->battlers[gBattlerInMenuId].usedReviveItem = TRUE; // for revive mon in battle
    }
    ItemUseDoHPHeal(mon, 0, newHP, newHP, battleMon);
}

// Restore mon's move PP
static bool32 ItemUseRestoreMovePP(struct Pokemon *mon, u32 moveIndex, u32 amount, u32 battleMon)
{
    u32 move = GetMonData(mon, MON_DATA_MOVE1 + moveIndex);
    u32 pp = GetMonData(mon, MON_DATA_PP1 + moveIndex), ppWithBonus = CalculatePPWithBonus(move, GetMonData(mon, MON_DATA_PP_BONUSES), moveIndex);
    
    if (pp != ppWithBonus)
    {
        pp += amount;
        if (pp > ppWithBonus)
            pp = ppWithBonus;
        
        SetMonData(mon, MON_DATA_PP1 + moveIndex, &pp);
        
        if (battleMon != MAX_BATTLERS_COUNT && MOVE_IS_PERMANENT(battleMon, moveIndex))
            gBattleMons[battleMon].pp[moveIndex] = pp;
        
        return TRUE;
    }
    return FALSE;
}

// Try cure mon's primary status
static bool32 ItemUseTryCureStatus(struct Pokemon *mon, u32 statusToHeal, u32 battlerId)
{
    u32 monStatusId = GetMonData(mon, MON_DATA_STATUS_ID);
    
    // Heals all status or a specific one
    if ((statusToHeal == STATUS1_ANY && monStatusId != STATUS1_NONE) || statusToHeal == monStatusId || (statusToHeal == STATUS1_POISON && monStatusId == STATUS1_TOXIC_POISON))
    {
        if (battlerId == MAX_BATTLERS_COUNT) // Heal the status on the battle script otherwise
            sMedicineItemData.healStatusId = statusToHeal;
        
        return TRUE;
    }
    return FALSE;
}

#define SET_STRING_TO_PRINT(stringId)        \
    if (itemUse->messagePrinted == FALSE)    \
    {                                        \
        itemUse->messagePrinted = TRUE;      \
        itemUse->stringToPrintId = stringId; \
    }

#define SET_STRING_TO_COPY_DATA(stringId, data)  \
    if (itemUse->dataCopied == FALSE)            \
    {                                            \
        itemUse->dataCopied = TRUE;              \
        itemUse->specialStringCopyId = stringId; \
        itemUse->stringCopyData = data;          \
    }

static inline u32 GetArg(const u8 *effectTable, u32 *i, u32 size)
{
    u32 val;
    
    if (size == 2)
        val = READ_16(effectTable + *i);
    else if (size == 4)
        val = READ_32(effectTable + *i);
    else
        val = effectTable[*i];
    
    *i += size;
    
    return val;
}

#define GET_ARG(size) GetArg(effectTable, &i, size)

bool32 PokemonUseItemEffects(struct Pokemon *mon, u32 item, u32 partyIndex, u32 battleMonId)
{
    u32 i, stringId;
    struct ItemUseData *itemUse = AllocZeroed(sizeof(struct ItemUseData));
    const u8 *effectTable = ItemId_GetItemEffect(item);
    bool32 increaseStat, failed = TRUE;
    
    ResetMedicineItemData(GetMonData(mon, MON_DATA_LEVEL));
    
    if (effectTable != NULL)
    {
        i = 0;
        while (GET_ARG(0) != ITEMEFFECT_END)
        {
            switch (GET_ARG(1))
            {
                case ITEMEFFECT_HEAL_HP:
                {
                    u32 hp = GetMonData(mon, MON_DATA_HP), maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                    u32 newHP, healAmount = GET_ARG(1);
                    
                    if (hp && hp != maxHP)
                    {
                        switch (healAmount)
                        {
                            case 0xFF: // restore full HP
                                newHP = maxHP;
                                break;
                            default: // restore HP amount
                                maxHP = healAmount;
                                newHP = hp + maxHP;
                                break;
                        }
                        ItemUseDoHPHeal(mon, hp, newHP, maxHP, battleMonId);
                        itemUse->messagePrinted = TRUE; // string are handled separated
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_HEAL_HP_PERCENT:
                {
                    u32 hp = GetMonData(mon, MON_DATA_HP), maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                    u32 hpPercent = GET_ARG(1);

                    if (hp && hp != maxHP)
                    {
                        // percent HP amount
                        maxHP = (maxHP * hpPercent) / 100;
                        if (maxHP == 0)
                            maxHP = 1;
                        
                        ItemUseDoHPHeal(mon, hp, hp + maxHP, maxHP, battleMonId);
                        itemUse->messagePrinted = TRUE; // string are handled separated
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_REVIVE:
                {
                    u32 hp = GetMonData(mon, MON_DATA_HP), newHP, divisor = GET_ARG(1);

                    if (!hp)
                    {
                        newHP = GetMonData(mon, MON_DATA_MAX_HP) / divisor;
                        if (newHP == 0)
                            newHP = 1;
                        
                        ItemUseDoRevive(mon, newHP, battleMonId);
                        itemUse->messagePrinted = TRUE; // string are handled separated
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_CURE_STATUS:
                {
                    u32 statusId, statusToCure;
                    bool32 statusHealed = FALSE, curedAllMainStatus = FALSE, curedConfusion = FALSE;
                    
                    while ((statusId = GET_ARG(1)) != ITEMEFFECT_END)
                    {
                        switch (statusId)
                        {
                            case ID_STATUS1:
                                statusToCure = GET_ARG(1);

                                if (statusToCure)
                                {
                                    statusHealed = ItemUseTryCureStatus(mon, statusToCure, battleMonId);
                                    
                                    if (statusHealed)
                                    {
                                        if (statusToCure == STATUS1_ANY) // Heals any status
                                        {
                                            curedAllMainStatus = TRUE;
                                            stringId = gNonVolatileStatusConditions[GetMonData(mon, MON_DATA_STATUS_ID) - 1].statusCuredByItemMsgId;
                                        }
                                        else
                                            stringId = gNonVolatileStatusConditions[statusToCure - 1].statusCuredByItemMsgId;
                                    }
                                }
                                break;
                            case ID_STATUS2:
                                statusToCure = GET_ARG(4);
                                
                                if (statusToCure && battleMonId != MAX_BATTLERS_COUNT && (gBattleMons[battleMonId].status2 & statusToCure))
                                {
                                    gBattleMons[battleMonId].status2 &= ~(statusToCure);
                                    
                                    if (statusToCure & STATUS2_CONFUSION)
                                    {
                                        curedConfusion = TRUE;
                                        stringId = ITEMUSE_STRING_SNAPPED_CONFUSION;
                                    }
                                    else if (statusToCure & STATUS2_INFATUATION)
                                        stringId = ITEMUSE_STRING_OVER_INFATUATION;
                                    
                                    statusHealed = TRUE;
                                }
                                break;
                        }
                        
                        if (curedAllMainStatus && curedConfusion) // Print diferent string if tries to cure all main status + confusion at a time
                            stringId = ITEMUSE_STRING_BECAME_HEALTHY;
                    }

                    if (statusHealed)
                    {
                        SET_STRING_TO_PRINT(stringId)
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_CHANGE_FRIENDSHIP:
                {
                    u32 j, flags = GET_ARG(1);
                    bool32 friendshipChanged, isMainUse = (flags & ITEMEFFECT_FRIENDSHIP_MAIN);
                    s8 changeVals[3], changeAmount;
                    
                    for (j = 0; j < 3; j++)
                        changeVals[j] = GET_ARG(1);
                    
                    // if it's use ins't the main use(like the Pomeg Berry), only apply it's effect if was't failed
                    if (!gMain.inBattle && (isMainUse || !failed))
                    {
                        if ((flags & ITEMEFFECT_FRIENDSHIP_LOW) && GetMonData(mon, MON_DATA_FRIENDSHIP) < 100 && ModifyMonFriendship(mon, (changeAmount = changeVals[0])))
                            friendshipChanged = TRUE;
                        else if ((flags & ITEMEFFECT_FRIENDSHIP_MID) && GetMonData(mon, MON_DATA_FRIENDSHIP) >= 100 && ModifyMonFriendship(mon, (changeAmount = changeVals[1])))
                            friendshipChanged = TRUE;
                        else if ((flags & ITEMEFFECT_FRIENDSHIP_HIGH) && GetMonData(mon, MON_DATA_FRIENDSHIP) >= 200 && ModifyMonFriendship(mon, (changeAmount = changeVals[2])))
                            friendshipChanged = TRUE;
                        else
                            friendshipChanged = FALSE;
                           
                        if (friendshipChanged && isMainUse)
                        {
                            SET_STRING_TO_PRINT(ITEMUSE_STRING_FRIENDSHIP_CHANGED)
                            SET_STRING_TO_COPY_DATA(ITEMUSE_COPY_INCREASED_OR_DECREASED, changeAmount > 0 ? TRUE : FALSE)
                            failed = FALSE;
                        }
                    }
                    break;
                }
                case ITEMEFFECT_RESTORE_PP:
                {
                    u32 j, ppAmount = GET_ARG(1);
                    bool32 ppRestored = FALSE;
                    
                    if (gPartyMenu.data1 == MAX_MON_MOVES) // Restore all moves PP
                    {
                        for (j = 0; j < MAX_MON_MOVES; j++)
                        {
                            if (ItemUseRestoreMovePP(mon, j, ppAmount, battleMonId))
                                ppRestored = TRUE;
                        }
                    }
                    else if (ItemUseRestoreMovePP(mon, gPartyMenu.data1, ppAmount, battleMonId)) // Restore one move PP
                        ppRestored = TRUE;
                    
                    if (ppRestored)
                    {
                        SET_STRING_TO_PRINT(ITEMUSE_STRING_PP_RESTORED)
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_UP_DYNAMAX_LEVEL:
                {
                    u32 currLevel = GetMonData(mon, MON_DATA_DYNAMAX_LEVEL), upAmount = GET_ARG(1);
                    
                    if (currLevel < MAX_DYNAMAX_LEVEL)
                    {
                        currLevel += upAmount;
                        if (currLevel > MAX_DYNAMAX_LEVEL)
                            currLevel = MAX_DYNAMAX_LEVEL;
                        SetMonData(mon, MON_DATA_DYNAMAX_LEVEL, &currLevel);
                        
                        SET_STRING_TO_PRINT(ITEMUSE_STRING_RAISE_DYNAMAX_LEVEL)
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_CHANGE_EV:
                {
                    u32 statId = GET_ARG(1);
                    s8 amount = GET_ARG(1);
                    u32 newVal, toAdd, monTotalEvs = GetMonEVCount(mon);
                    
                    if (gMain.inBattle || monTotalEvs >= MAX_TOTAL_EVS || (statId == STAT_HP && GetMonData(mon, MON_DATA_SPECIES) == SPECIES_SHEDINJA))
                        break;
                    
                    newVal = GetMonData(mon, MON_DATA_HP_EV + statId);
                    
                    if (newVal < MAX_PER_VITAMIN_EVS)
                    {
                        if (newVal + amount > MAX_PER_VITAMIN_EVS)
                            toAdd = MAX_PER_VITAMIN_EVS - (newVal + amount) + amount;
                        else
                            toAdd = amount;
                        
                        if (monTotalEvs + toAdd > MAX_TOTAL_EVS)
                            toAdd += MAX_TOTAL_EVS - (monTotalEvs + toAdd);
                        
                        newVal += toAdd;
                        SetMonData(mon, MON_DATA_HP_EV + statId, &newVal);
                        CalculateMonStats(mon);
                        
                        SET_STRING_TO_PRINT(ITEMUSE_STRING_STAT_CHANGED)
                        SET_STRING_TO_COPY_DATA(ITEMUSE_COPY_STAT_NAME, statId)
                        increaseStat = (amount > 0);
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_GIVE_EXPERIENCE:
                {
                    u32 species, maxLevel, newExp, expAmount = GET_ARG(2);
                    
#if EXP_ITEM_LEVEL_CAP
                    maxLevel = GetCurrentLevelCapLevel();
#else
                    maxLevel = MAX_LEVEL;
#endif

                    if (sMedicineItemData.initialLevel != maxLevel)
                    {
                        // save the mon old stats
                        GetMonLevelUpWindowStats(mon, sPartyMenuInternal->data);
                        
                        species = GetMonData(mon, MON_DATA_SPECIES);
                        
                        if (expAmount == 0) // level up
                        {
                            stringId = ITEMUSE_STRING_LEVELED_UP;
                            newExp = gExperienceTables[gSpeciesInfo[species].growthRate][sMedicineItemData.initialLevel + 1];
                        }
                        else // add amount of exp
                        {
                            stringId = ITEMUSE_STRING_GAINED_EXP;
                            
                            newExp = GetMonData(mon, MON_DATA_EXP) + expAmount;
                            if (newExp > gExperienceTables[gSpeciesInfo[species].growthRate][maxLevel])
                                newExp = gExperienceTables[gSpeciesInfo[species].growthRate][maxLevel];
                        }
                        SetMonData(mon, MON_DATA_EXP, &newExp);
                        CalculateMonStats(mon);
                        
#if EXP_ITEM_REVIVE
                        if (!GetMonData(mon, MON_DATA_HP))
                            ItemUseDoRevive(mon, 1, battleMonId);
#endif
                        
                        sMedicineItemData.finalLevel = GetMonData(mon, MON_DATA_LEVEL);
                        
                        // if leveled up gaining a fixed amount of exp, print a diferent string
                        if (sMedicineItemData.initialLevel != sMedicineItemData.finalLevel && expAmount != 0)
                            stringId = ITEMUSE_STRING_GAINED_EXP_LEVELED_UP;
                        
                        SET_STRING_TO_PRINT(stringId)
                        SET_STRING_TO_COPY_DATA(ITEMUSE_COPY_EXP_AND_LEVEL, expAmount)
                        failed = FALSE;
                    }
                    else if (maxLevel != MAX_LEVEL)
                        SET_STRING_TO_PRINT(ITEMUSE_STRING_CANT_BYPASS_LEVEL_CAP)

                    break;
                }
                case ITEMEFFECT_INCREASE_PP:
                {
                    u8 ppBonuses = GetMonData(mon, MON_DATA_PP_BONUSES);
                    u32 newPPBonus = (ppBonuses & gPPUpGetMask[gPartyMenu.data1]) >> (gPartyMenu.data1 * 2);
                    u32 moveId = GetMonData(mon, MON_DATA_MOVE1 + gPartyMenu.data1);
                    u32 currPPWithBonus = CalculatePPWithBonus(moveId, ppBonuses, gPartyMenu.data1);
                    bool32 ppIncreased = FALSE, ppMaxEffect = GET_ARG(1);

                    if (ppMaxEffect) // PP max
                    {
                        if (newPPBonus < 3)
                        {
                            newPPBonus = (ppBonuses & gPPUpSetMask[gPartyMenu.data1]);
                            newPPBonus += gPPUpAddMask[gPartyMenu.data1] * 3;
                            ppIncreased = TRUE;
                        }
                    }
                    else // PP up
                    {
                        if (newPPBonus < 3 && currPPWithBonus > 4)
                        {
                            newPPBonus = ppBonuses + gPPUpAddMask[gPartyMenu.data1];
                            ppIncreased = TRUE;
                        }
                    }
                    
                    if (ppIncreased)
                    {
                        SetMonData(mon, MON_DATA_PP_BONUSES, &newPPBonus);
                        newPPBonus = (CalculatePPWithBonus(moveId, newPPBonus, gPartyMenu.data1) - currPPWithBonus) + GetMonData(mon, MON_DATA_PP1 + gPartyMenu.data1);
                        SetMonData(mon, MON_DATA_PP1 + gPartyMenu.data1, &newPPBonus);
                        
                        SET_STRING_TO_PRINT(ITEMUSE_STRING_PP_INCREASED)
                        failed = FALSE;
                    }
                    break;
                }
                case ITEMEFFECT_GIVE_GMAX_FACTOR:
                {
                    bool32 newVal = GetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR) ^ TRUE; // switch g max factor bit
                    SetMonData(mon, MON_DATA_GIGANTAMAX_FACTOR, &newVal);
                    SET_STRING_TO_PRINT(ITEMUSE_STRING_CHANGE_GMAX_FACTOR)
                    SET_STRING_TO_COPY_DATA(ITEMUSE_COPY_GAINED_OR_LOSES, newVal)
                    failed = FALSE;
                    break;
                }
                case ITEMEFFECT_SET_TERA_TYPE:
                {
                    u32 type = GET_ARG(1);
                    
                    if (GetSpeciesFixedTeraType(GetMonData(mon, MON_DATA_SPECIES)) == NUMBER_OF_MON_TYPES && GetMonData(mon, MON_DATA_TERA_TYPE) != type)
                    {
                        SetMonData(mon, MON_DATA_TERA_TYPE, &type);
                        SET_STRING_TO_PRINT(ITEMUSE_STRING_CHANGED_TERA_TYPE)
                        SET_STRING_TO_COPY_DATA(ITEMUSE_COPY_TYPE_NAME, type)
                        failed = FALSE;
                    }
                    break;
                }
            }
        }
    }
    
    if (!gMain.inBattle)
    {
        switch (itemUse->specialStringCopyId)
        {
            case ITEMUSE_COPY_STAT_NAME: // copy stat id name
                StringCopy(gStringVar2, sEvItemUseStatNames[itemUse->stringCopyData]);
                StringCopy(gStringVar3, increaseStat ? COMPOUND_STRING("increased") : COMPOUND_STRING("decreased"));
                break;
            case ITEMUSE_COPY_EXP_AND_LEVEL: // copy exp amount and level
                ConvertIntToDecimalStringN(gStringVar2, sMedicineItemData.finalLevel, STR_CONV_MODE_LEFT_ALIGN, 3);
                ConvertIntToDecimalStringN(gStringVar3, itemUse->stringCopyData, STR_CONV_MODE_LEFT_ALIGN, 5);
                break;
            case ITEMUSE_COPY_GAINED_OR_LOSES: // copy "gained" or "loses"
                StringCopy(gStringVar2, itemUse->stringCopyData ? COMPOUND_STRING("gained") : COMPOUND_STRING("loses"));
                break;
            case ITEMUSE_COPY_TYPE_NAME: // copy type name
                StringCopy(gStringVar2, gTypesInfo[itemUse->stringCopyData].name);
                break;
            case ITEMUSE_COPY_INCREASED_OR_DECREASED:
                StringCopy(gStringVar2, itemUse->stringCopyData ? COMPOUND_STRING("increased") : COMPOUND_STRING("decreased"));
                break;
        }
        GetMonNickname(mon, gStringVar1);
        StringExpandPlaceholders(gStringVar4, sItemUseStrings[itemUse->stringToPrintId]);
    }
    Free(itemUse);
    
    return failed;
}

static void ItemUseCB_MedicineStep(u32 taskId, TaskFunc func)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 newHp = sMedicineItemData.newHP;
    bool32 leveledUp;
    
    gPartyMenuUseExitCallback = TRUE;
    
    if (gSpecialVar_ItemId == ITEM_BLUE_FLUTE || gSpecialVar_ItemId == ITEM_RED_FLUTE || gSpecialVar_ItemId == ITEM_YELLOW_FLUTE)
        PlaySE(SE_GLASS_FLUTE);
    else
        PlaySE(SE_USE_ITEM);
    
    // For pokedude battles
    if (gPartyMenu.action != PARTY_ACTION_REUSABLE_ITEM)
        RemoveBagItem(gSpecialVar_ItemId, 1);
    
    // HP restored
    if (newHp)
        SetMonData(mon, MON_DATA_HP, &newHp);
    
    // Status cured
    if (sMedicineItemData.healStatusId)
    {
        sMedicineItemData.healStatusId = STATUS1_NONE;
        SetMonData(mon, MON_DATA_STATUS_ID, &sMedicineItemData.healStatusId);
    }
    UpdatePartyPokemonAilmentGfxAndLevelCheck(mon, gPartyMenu.slotId);
    
    // Slot was revived
    if (sMedicineItemData.oldHP == 0)
        AnimatePartySlot(gPartyMenu.slotId, 1);
    
    leveledUp = (sMedicineItemData.finalLevel && sMedicineItemData.initialLevel != sMedicineItemData.finalLevel);
    
    if (newHp && !leveledUp)
    {
        PartyMenuModifyHP(taskId, gPartyMenu.slotId, 1, GetMonData(mon, MON_DATA_HP) - sMedicineItemData.oldHP, Task_DisplayHPRestoredMessage);
        ResetHPTaskData(taskId, sMedicineItemData.oldHP);
    }
    else
    {
        if (leveledUp)
            UpdateMonDisplayInfoAfterLevelUp(gPartyMenu.slotId, mon);
        
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        
        if (leveledUp)
        {
            GetMonLevelUpWindowStats(mon, &sPartyMenuInternal->data[NUM_STATS]);
            PlayFanfareByFanfareNum(FANFARE_LEVEL_UP);
            gTasks[taskId].func = Task_DisplayLevelUpStatsPg1;
        }
        else
            SetMedicineItemFunc(taskId);
    }
}

void ItemUseCB_Medicine(u32 taskId, TaskFunc func)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 item = gSpecialVar_ItemId;
    
    PlaySE(SE_SELECT);
    
    if (ExecuteTableBasedItemEffect(gPartyMenu.slotId, item))
    {
        sMedicineItemData.initialLevel = sMedicineItemData.finalLevel = 0;
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        SetMedicineItemFunc(taskId);
    }
    else
    {
        if (gMain.inBattle)
        {
            SetBattlerUsedItemForBattleScript(item, FALSE);
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
        }
        else
        {
            Task_DoUseItemAnim(taskId);
            gItemUseCB = ItemUseCB_MedicineStep;
        }
    }
}

static bool32 ShouldUseMedicineItemAgain(void)
{
#if REPEATED_MEDICINE_USE
    if (gPartyMenu.menuType == PARTY_MENU_TYPE_FIELD && CheckBagHasItem(gSpecialVar_ItemId, 1))
        return TRUE;
#endif
    return FALSE;
}

// Sets return to choose mon or close party menu task based if can or not use an medicine item again
static void SetMedicineItemFunc(u32 taskId)
{
    gTasks[taskId].func = ShouldUseMedicineItemAgain() ? Task_ReturnToChooseMonForUseMedicineItem : Task_ClosePartyMenuAfterText;
}

// Battle scripts called in HandleAction_UseItem
void ItemUseCB_BattleScript(u32 taskId, TaskFunc func)
{
    PlaySE(SE_SELECT);
    
    if (!CanUseItemInBattle(FALSE, gSpecialVar_ItemId))
    {
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
    }
    else
    {
        SetBattlerUsedItemForBattleScript(gSpecialVar_ItemId, FALSE);
        gPartyMenuUseExitCallback = TRUE;
    }
    gTasks[taskId].func = func;
}

void SetBattlerUsedItemForBattleScript(u32 item, bool32 fromBagMenu)
{
    gBattleStruct->battlers[gBattlerInMenuId].itemPartyIndex = fromBagMenu ? gBattlerPartyIndexes[gBattlerInMenuId] : GetPartyIdFromBattleSlot(gPartyMenu.slotId);
    RemoveBagItem(item, 1);
}

static void ReturnToUseOnWhichMon(u32 taskId)
{
    gTasks[taskId].func = Task_HandleChooseMonInput;
    sPartyMenuInternal->exitCallback = NULL;
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    DisplayPartyMenuStdMessage(PARTY_MSG_USE_ON_WHICH_MON);
}

static void SetSelectedMoveForItem(u32 taskId)
{
    PartyMenuRemoveWindow(&sPartyMenuInternal->windowId[0]);
    gPartyMenu.data1 = Menu_GetCursorPos();
    gItemUseCB = ItemUseCB_Medicine;
}

static void Task_HandleWhichMoveInput(u32 taskId)
{
    s8 input = Menu_ProcessInput();

    if (input != MENU_NOTHING_CHOSEN)
    {
        if (input == MENU_B_PRESSED)
        {
            PlaySE(SE_SELECT);
            ReturnToUseOnWhichMon(taskId);
        }
        else
            SetSelectedMoveForItem(taskId);
    }
}

void ItemUseCB_PPRecoveryOneMove(u32 taskId, UNUSED TaskFunc func)
{
    PlaySE(SE_SELECT);
    DisplayPartyMenuStdMessage(PARTY_MSG_RESTORE_WHICH_MOVE);
    ShowMoveSelectWindow(gPartyMenu.slotId);
    gTasks[taskId].func = Task_HandleWhichMoveInput;
}

void ItemUseCB_PPRecoveryAllMoves(u32 taskId, UNUSED TaskFunc func)
{
    gPartyMenu.data1 = MAX_MON_MOVES;
    gItemUseCB = ItemUseCB_Medicine;
}

void ItemUseCB_PPUp(u32 taskId, UNUSED TaskFunc func)
{
    PlaySE(SE_SELECT);
    DisplayPartyMenuStdMessage(PARTY_MSG_BOOST_PP_WHICH_MOVE);
    ShowMoveSelectWindow(gPartyMenu.slotId);
    gTasks[taskId].func = Task_HandleWhichMoveInput;
}

static void Task_LearnedMove(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    
    if (gPartyMenu.learnMoveState == 0)
        AdjustFriendship(mon, FRIENDSHIP_EVENT_LEARN_TMHM);
    
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gBattleMoves[gPartyMenu.data1].name);
    StringExpandPlaceholders(gStringVar4, sText_PkmnLearnedMove);
    DisplayPartyMenuMessage(gStringVar4, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_DoLearnedMoveFanfareAfterText;
}

static void ItemUseCB_TMStep(u32 taskId, UNUSED TaskFunc func)
{
    Task_LearnedMove(taskId);
}

void ItemUseCB_TM(u32 taskId, UNUSED TaskFunc func)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 move = ItemId_GetHoldEffectParam(gSpecialVar_ItemId);
    
    PlaySE(SE_SELECT);
    
    GetMonNickname(mon, gStringVar1);
    StringCopy(gStringVar2, gBattleMoves[move].name);
    
    switch (CanMonLearnTMOrMoveTutor(mon, move, TRUE))
    {
        case CANNOT_LEARN_MOVE:
            DisplayLearnMoveMessageAndClose(taskId, sText_PkmnCantLearnMove);
            break;
        case ALREADY_KNOWS_MOVE:
            DisplayLearnMoveMessageAndClose(taskId, sText_PkmnAlreadyKnows);
            break;
        default:
            gPartyMenu.data1 = move;
            gPartyMenu.learnMoveState = 0;
        
            if (GiveMoveToMon(mon, move) != MON_HAS_MAX_MOVES)
            {
                Task_DoUseItemAnim(taskId);
                gItemUseCB = ItemUseCB_TMStep;
            }
            else
            {
                DisplayLearnMoveMessage(sText_PkmnNeedsToReplaceMove);
                gTasks[taskId].func = Task_ReplaceMoveYesNo;
            }
            break;
    }
}

#define tUsedOnSlot   data[0]
#define tHadEffect    data[1]
#define tLastSlotUsed data[2]

static void Task_SacredAshLoop(u32 taskId)
{
    if (!IsPartyMenuTextPrinterActive())
    {
        if (sPartyMenuInternal->tUsedOnSlot)
        {
            sPartyMenuInternal->tUsedOnSlot = FALSE;
            sPartyMenuInternal->tLastSlotUsed = gPartyMenu.slotId;
        }
        
        if (++gPartyMenu.slotId == PARTY_SIZE)
        {
            if (!sPartyMenuInternal->tHadEffect)
            {
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
                ScheduleBgCopyTilemapToVram(2);
            }
            else
            {
                gPartyMenuUseExitCallback = TRUE;
                RemoveBagItem(gSpecialVar_ItemId, 1);
            }
            gTasks[taskId].func = Task_ClosePartyMenuAfterText;
            gPartyMenu.slotId = 0;
        }
        else
            UseSacredAsh(taskId);
    }
}

static void UseSacredAsh(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 hp;

    if (!GetMonData(mon, MON_DATA_SPECIES))
        gTasks[taskId].func = Task_SacredAshLoop;
    else
    {
        hp = GetMonData(mon, MON_DATA_HP); // Hp before it was restored
        
        if (PokemonUseItemEffects(mon, gSpecialVar_ItemId, gPartyMenu.slotId, MAX_BATTLERS_COUNT))
            gTasks[taskId].func = Task_SacredAshLoop;
        else
        {
            PlaySE(SE_USE_ITEM);
            
            UpdatePartyPokemonAilmentGfxAndLevelCheck(mon, gPartyMenu.slotId);
            
            AnimatePartySlot(sPartyMenuInternal->tLastSlotUsed, 0);
            AnimatePartySlot(gPartyMenu.slotId, 1);
            
            PartyMenuModifyHP(taskId, gPartyMenu.slotId, 1, GetMonData(mon, MON_DATA_HP) - hp, Task_SacredAshDisplayHPRestored);
            ResetHPTaskData(taskId, hp);
            
            sPartyMenuInternal->tUsedOnSlot = TRUE;
            sPartyMenuInternal->tHadEffect = TRUE;
        }
    }
}

void ItemUseCB_SacredAsh(u32 taskId, UNUSED TaskFunc func)
{
    sPartyMenuInternal->tUsedOnSlot = FALSE;
    sPartyMenuInternal->tHadEffect = FALSE;
    sPartyMenuInternal->tLastSlotUsed = gPartyMenu.slotId;
    UseSacredAsh(taskId);
}

#undef tUsedOnSlot
#undef tHadEffect
#undef tLastSlotUsed

void ItemUseCB_EvolutionStone(u32 taskId, TaskFunc func)
{
    PlaySE(SE_SELECT);
    
    if (!GetEvolutionTargetSpecies(gPartyMenu.slotId, EVO_MODE_ITEM_USE, gSpecialVar_ItemId, NULL, FALSE))
    {
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = func;
    }
    else
        Task_DoUseItemAnim(taskId);
}

void ItemUseCB_FormChange(u32 taskId, TaskFunc func)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 species = GetMonData(mon, MON_DATA_SPECIES), newSpecies = GetMonFormChangeSpecies(mon, species, FORM_CHANGE_USE_ITEM);
    
    PlaySE(SE_SELECT);
    
    if (newSpecies != species)
    {
        switch (gSpecialVar_ItemId)
        {
            case ITEM_GRACIDEA:
                if (GetDNSTimeLapseDayOrNight() == TIME_NIGHT || GetAilmentFromStatus(GetMonData(mon, MON_DATA_STATUS_ID)) == AILMENT_FRZ)
                    goto NO_EFFECT;
                break;
        }
        if (ItemId_GetPocket(gSpecialVar_ItemId) != POCKET_KEY_ITEMS) // comsume items that are not key items, like nectars
            RemoveBagItem(gSpecialVar_ItemId, 1);

        DoUseItemFormChangeAnim(taskId, mon, newSpecies, 0);
        return;
    }
    NO_EFFECT:
    gPartyMenuUseExitCallback = FALSE;
    DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = func;
}

static void Task_FormChangeListMenu_HandleInput(u32 taskId)
{
    s32 input = ListMenu_ProcessInput(gTasks[taskId].data[14]);
    
    switch (input)
    {
    case -1:
        break;
    case -2:
        input = 0x7F;
        // fallthrough
    default:
        gSpecialVar_Result = input;
        PlaySE(SE_SELECT);
        Task_DestroyListMenu(taskId, FALSE);
        break;
    }
}

static void Task_FormChangeListMenu(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 newSpecies;
    
    switch (gTasks[taskId].data[0])
    {
        case 0:
            PlaySE(SE_SELECT);
            
            if (GetMonFormChangeSpecies(mon, GetMonData(mon, MON_DATA_SPECIES), FORM_CHANGE_USE_ITEM))
            {
                gPartyMenuUseExitCallback = TRUE;
                GetMonNickname(mon, gStringVar1);
                StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Choose {STR_VAR_1} Forme."));
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                ScheduleBgCopyTilemapToVram(2);
                ++gTasks[taskId].data[0];
                return;
            }
            break;
        case 1:
            if (!IsPartyMenuTextPrinterActive())
            {
                gTasks[InitFormChangeListMenu(gSpecialVar_0x8000)].func = Task_FormChangeListMenu_HandleInput;
                ++gTasks[taskId].data[0];
            }
            return;
        case 2:
            if (FuncIsActiveTask(Task_FormChangeListMenu_HandleInput))
                return;
            
            switch (gSpecialVar_Result)
            {
                case 0x7F:
                    Task_ReturnToChooseMonAfterText(taskId);
                    return;
                default:
                    newSpecies = GetFormChangeListMenuSpecies(gSpecialVar_0x8000);
                    
                    if (GetMonData(mon, MON_DATA_SPECIES) != newSpecies)
                    {
                        DoUseItemFormChangeAnim(taskId, mon, newSpecies, 0);
                        return;
                    }
                    break;
            }
            break;
    }
    gPartyMenuUseExitCallback = FALSE;
    DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
    ScheduleBgCopyTilemapToVram(2);
    gTasks[taskId].func = Task_ReturnToChooseMonAfterText;
}

void ItemUseCB_FormChangeListMenu(u32 taskId, TaskFunc func)
{
    gTasks[taskId].data[0] = 0;
    gTasks[taskId].func = Task_FormChangeListMenu;
}

static u32 GetFusionData(u32 caseId, u32 data)
{
    u32 i;
    
    for (i = 0; gFusionsTable[i].masterSpecies != SPECIES_NONE; i++)
    {
        if (gFusionsTable[i].item == gSpecialVar_ItemId)
        {
            gSpecialVar_0x8001 = gFusionsTable[i].id;
            
            switch (caseId)
            {
                case 0: // Is master species
                    if (gFusionsTable[i].masterSpecies == data)
                        return TRUE;
                    break;
                case 1: // Is fusion species
                    if (gFusionsTable[i].targetSpecies == data)
                        return gFusionsTable[i].masterSpecies;
                    break;
                case 2: // Is the other species
                    if (gFusionsTable[i].masterSpecies == gSpecialVar_0x8000 && gFusionsTable[i].otherSpecies == data)
                        return gFusionsTable[i].targetSpecies;
                    break;
            }
        }
    }
    return SPECIES_NONE;
}

static bool32 CheckMonAlreadyFusedWithSpecies(u32 masterSpecies, u32 otherSpecies)
{
    struct Pokemon *mon = GetBaseMonForFusedSpecies();
    
    if (mon != NULL && GetMonData(mon, MON_DATA_SPECIES))
    {
        gPartyMenuUseExitCallback = FALSE;
        GetSpeciesName(gStringVar1, masterSpecies);
        GetSpeciesName(gStringVar2, otherSpecies);
        StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("You already have a {STR_VAR_1}\nfused with a {STR_VAR_2}.{PAUSE_UNTIL_PRESS}"));
        DisplayPartyMenuMessage(gStringVar4, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        return TRUE;
    }
    return FALSE;
}

static void Task_FusionItemStep(u32 taskId)
{
    u32 species, newSpecies;
    
    if (!gPaletteFade.active && !sub_80BF748())
    {
        switch (PartyMenuButtonHandler(GetCurrentPartySlotPtr()))
        {
            case 1:
                PlaySE(SE_SELECT);
                gPartyMenu.action = PARTY_ACTION_CHOOSE_MON;
                AnimatePartySlot(gPartyMenu.slotId, 1);
                AnimatePartySlot(gPartyMenu.slotId2, 0);
                species = GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_SPECIES);
                
                if (!GetMonData(&gPlayerParty[gPartyMenu.slotId2], MON_DATA_IS_EGG) && (newSpecies = GetFusionData(2, species)))
                {
                    if (!CheckMonAlreadyFusedWithSpecies(gSpecialVar_0x8000, species))
                    {
                        DoUseItemFormChangeAnim(taskId, &gPlayerParty[gPartyMenu.slotId], newSpecies, 1);
                        return;
                    }
                    else
                        goto END;
                }
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(COMPOUND_STRING("It cannot be fused with\nthat Pokémon.{PAUSE_UNTIL_PRESS}"), TRUE);
                ScheduleBgCopyTilemapToVram(2);
                // fallthrough
            case 2:
            END:
                gTasks[taskId].func = Task_ClosePartyMenuAfterText;
                break;
        }
    }
}

void ItemUseCB_Fusion(u32 taskId, TaskFunc func)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 masterSpecies, species = GetMonData(mon, MON_DATA_SPECIES);
    
    PlaySE(SE_SELECT);
    
    if (GetFusionData(0, species)) // try fuse
    {
        gSpecialVar_0x8000 = species;
        gPartyMenu.action = PARTY_ACTION_SWITCH;
        DisplayPartyMenuStdMessage(PARTY_MSG_FUSE_WITH_WHICH);
        AnimatePartySlot(gPartyMenu.slotId, 1);
        gPartyMenu.slotId2 = gPartyMenu.slotId;
        gTasks[taskId].func = Task_FusionItemStep;
    }
    else if ((masterSpecies = GetFusionData(1, species)) && GetMonData(GetBaseMonForFusedSpecies(), MON_DATA_SPECIES)) // try defuse
    {
        if (gPlayerPartyCount == PARTY_SIZE)
        {
            GetMonNickname(mon, gStringVar1);
            StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("You have no room to\nseparate the Pokémon.{PAUSE_UNTIL_PRESS}"));
            DisplayPartyMenuMessage(gStringVar4, TRUE);
            ScheduleBgCopyTilemapToVram(2);
            gTasks[taskId].func = func;
        }
        else
            DoUseItemFormChangeAnim(taskId, mon, masterSpecies, 2);
    }
    else
    {
        gPartyMenuUseExitCallback = FALSE;
        DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
        ScheduleBgCopyTilemapToVram(2);
        gTasks[taskId].func = func;
    }
}

#define tStep data[0]

static void ItemUseCB_ChangeAbilityStep(u32 taskId, TaskFunc func)
{
    StringCopy(gStringVar2, gAbilities[sMedicineItemData.stringData].name);
    ItemUseDoEffectsAndDisplayMessage(taskId, COMPOUND_STRING("{STR_VAR_1}'s ability became\n{STR_VAR_2}!{PAUSE_UNTIL_PRESS}"));
}

static void Task_AbilityChange(u32 taskId)
{
    u32 species;
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    bool32 failed, toHidden = ItemId_GetHoldEffectParam(gSpecialVar_ItemId), isHidden = GetMonData(mon, MON_DATA_ABILITY_HIDDEN);
    u32 abilityNum = GetMonData(mon, MON_DATA_ABILITY_NUM), newAbilityNum = abilityNum ^ 1;
    
    switch (sPartyMenuInternal->tStep)
    {
        case 0:
            PlaySE(SE_SELECT);
            
            species = GetMonData(mon, MON_DATA_SPECIES);
            
            if (!toHidden)
                failed = (gSpeciesInfo[species].abilities[0] == gSpeciesInfo[species].abilities[1]); // Ability Capsule fail check
            else
                failed = (gSpeciesInfo[species].hiddenAbility == ABILITY_NONE); // Ability Patch fail check

            if (failed)
            {
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
                SetMedicineItemFunc(taskId);
            }
            else
            {
                sMedicineItemData.stringData = GetAbilityBySpecies(species, toHidden ? (isHidden ? 0 : abilityNum) : newAbilityNum, toHidden ? isHidden ^ TRUE : FALSE);
                
                gPartyMenuUseExitCallback = TRUE;
                GetMonNickname(mon, gStringVar1);
                StringCopy(gStringVar2, gAbilities[sMedicineItemData.stringData].name);
                StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Would you like to change {STR_VAR_1}'s\nability to {STR_VAR_2}?"));
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                ++sPartyMenuInternal->tStep;
            }
            ScheduleBgCopyTilemapToVram(2);
            break;
        case 1:
            if (!IsPartyMenuTextPrinterActive())
            {
                PartyMenuDisplayYesNoMenu();
                ++sPartyMenuInternal->tStep;
            }
            break;
        case 2:
            if (HandleMedicineItemYesNoInput(taskId))
            {
                if (toHidden) // Toggle betwen ability hidden and first slot
                {
                    isHidden ^= TRUE;
                    SetMonData(mon, MON_DATA_ABILITY_HIDDEN, &isHidden);
                    
                    if (!isHidden)
                    {
                        newAbilityNum = 0; // If changed from hidden, set ability num to 0 by default
                        SetMonData(mon, MON_DATA_ABILITY_NUM, &newAbilityNum);
                    }
                }
                else
                    SetMonData(mon, MON_DATA_ABILITY_NUM, &newAbilityNum);
                
                Task_DoUseItemAnim(taskId);
                gItemUseCB = ItemUseCB_ChangeAbilityStep;
            }
            break;
    }
}

void ItemUseCB_ChangeAbility(u32 taskId, TaskFunc func)
{
    ResetMedicineItemData(0);
    sPartyMenuInternal->tStep = 0;
    gTasks[taskId].func = Task_AbilityChange;
}

static void ItemUseCB_NatureChangeStep(u32 taskId, TaskFunc func)
{
    StringCopy(gStringVar2, gNaturesInfo[sMedicineItemData.stringData].name);
    ItemUseDoEffectsAndDisplayMessage(taskId, COMPOUND_STRING("{STR_VAR_1}'s nature became\n{STR_VAR_2}!{PAUSE_UNTIL_PRESS}"));
}

static void Task_NatureChange(u32 taskId)
{
    struct Pokemon *mon = &gPlayerParty[gPartyMenu.slotId];
    u32 newNature = ItemId_GetHoldEffectParam(gSpecialVar_ItemId);
    
    switch (sPartyMenuInternal->tStep)
    {
        case 0:
            PlaySE(SE_SELECT);
            
            if (GetMonData(mon, MON_DATA_NATURE) == newNature)
            {
                gPartyMenuUseExitCallback = FALSE;
                DisplayPartyMenuMessage(gText_WontHaveEffect, TRUE);
                SetMedicineItemFunc(taskId);
            }
            else
            {
                sMedicineItemData.stringData = newNature;
                
                gPartyMenuUseExitCallback = TRUE;
                GetMonNickname(mon, gStringVar1);
                StringCopy(gStringVar2, gNaturesInfo[newNature].name);
                StringExpandPlaceholders(gStringVar4, COMPOUND_STRING("Would you like to change {STR_VAR_1}'s\nnature to {STR_VAR_2}?"));
                DisplayPartyMenuMessage(gStringVar4, TRUE);
                ++sPartyMenuInternal->tStep;
            }
            ScheduleBgCopyTilemapToVram(2);
            break;
        case 1:
            if (!IsPartyMenuTextPrinterActive())
            {
                PartyMenuDisplayYesNoMenu();
                ++sPartyMenuInternal->tStep;
            }
            break;
        case 2:
            if (HandleMedicineItemYesNoInput(taskId))
            {
                SetMonData(mon, MON_DATA_NATURE, &newNature);
                CalculateMonStats(mon);
                
                Task_DoUseItemAnim(taskId);
                gItemUseCB = ItemUseCB_NatureChangeStep;
            }
            break;
    }
}

void ItemUseCB_Mint(u32 taskId, TaskFunc func)
{
    ResetMedicineItemData(0);
    sPartyMenuInternal->tStep = 0;
    gTasks[taskId].func = Task_NatureChange;
}

#undef tStep

//////////////////////
// EXTERN FUNCTIONS //
//////////////////////

// Giving an item by selecting Give from the bag menu
// As opposted to by selecting Give in the party menu, which is handled by CursorCB_Give
void CB2_ChooseMonToGiveItem(void)
{
    MainCallback callback;

    switch (ItemId_GetPocket(gSpecialVar_ItemId))
    {
    default:
        callback = CB2_ReturnToBagMenu;
        break;
    case POCKET_TM_CASE:
        callback = CB2_ReturnToTMCaseMenu;
        break;
    case POCKET_BERRY_POUCH:
        callback = CB2_ReturnToBerryPouchMenu;
        break;
    }
    InitPartyMenu(PARTY_MENU_TYPE_FIELD, PARTY_LAYOUT_SINGLE, PARTY_ACTION_GIVE_ITEM, FALSE, PARTY_MSG_GIVE_TO_WHICH_MON, Task_HandleChooseMonInput, callback);
    gPartyMenu.bagItem = gSpecialVar_ItemId;
}

static void CB2_ReturnToBagMenu(void)
{
    GoToBagMenu(ITEMMENULOCATION_LAST, OPEN_BAG_LAST, NULL);
}

static void CB2_ReturnToTMCaseMenu(void)
{
    InitTMCase(TMCASE_NA, NULL, 0xFF);
}

static void CB2_ReturnToBerryPouchMenu(void)
{
    InitBerryPouch(BERRYPOUCH_NA, NULL, 0xFF);
}

/////////////////
// PARTY ORDER //
/////////////////

static void BufferBattlePartyCurrentOrderInternal(u8 *partyBattleOrder, u32 flankId, u32 leftBattler, u32 rightBattler)
{
    u32 i, j;
    u8 partyIds[PARTY_SIZE];

    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        // Party ids are packed in 4 bits at a time
        // i.e. the party id order below would be 0, 3, 5, 4, 2, 1, and the two parties would be 0,5,4 and 3,2,1
        if (flankId != 0)
        {
            partyBattleOrder[0] = 0 | (3 << 4);
            partyBattleOrder[1] = 5 | (4 << 4);
            partyBattleOrder[2] = 2 | (1 << 4);
        }
        else
        {
            partyBattleOrder[0] = 3 | (0 << 4);
            partyBattleOrder[1] = 2 | (1 << 4);
            partyBattleOrder[2] = 5 | (4 << 4);
        }
        return;
    }
    else if (!IsDoubleBattleForBattler(leftBattler))
    {
        partyIds[0] = gBattlerPartyIndexes[leftBattler];
        
        for (i = 0, j = 1; i < PARTY_SIZE; ++i)
        {
            if (i != partyIds[0])
            {
                partyIds[j] = i;
                ++j;
            }
        }
    }
    else
    {
        partyIds[0] = gBattlerPartyIndexes[leftBattler];
        partyIds[1] = gBattlerPartyIndexes[rightBattler];
        
        for (i = 0, j = 2; i < PARTY_SIZE; ++i)
        {
            if (i != partyIds[0] && i != partyIds[1])
            {
                partyIds[j] = i;
                ++j;
            }
        }
    }
    for (i = 0; i < ARRAY_COUNT(gBattlePartyCurrentOrder); ++i)
        partyBattleOrder[i] = (partyIds[0 + (i * 2)] << 4) | partyIds[1 + (i * 2)];
}

// This is only used for the player party
void BufferBattlePartyCurrentOrder(void)
{
    BufferBattlePartyCurrentOrderInternal(gBattlePartyCurrentOrder, GetLinkTrainerFlankId(GetMultiplayerId()), GetBattlerAtPosition(B_POSITION_PLAYER_LEFT), GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT));
}

void BufferBattlePartyCurrentOrderBySide(u32 battlerId, u32 flankId)
{
    u32 leftBattler, rightBattler;
    
    if (GetBattlerSide(battlerId) == B_SIDE_PLAYER)
    {
        leftBattler = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
        rightBattler = GetBattlerAtPosition(B_POSITION_PLAYER_RIGHT);
    }
    else
    {
        leftBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
        rightBattler = GetBattlerAtPosition(B_POSITION_OPPONENT_RIGHT);
    }
    BufferBattlePartyCurrentOrderInternal(gBattleStruct->battlerPartyOrders[battlerId], flankId, leftBattler, rightBattler);
}

void SwitchPartyOrderLinkMulti(u32 battlerId, u32 slot, u32 slot2)
{
    u8 partyIds[PARTY_SIZE], *partyBattleOrder;
    u32 i, j, partyIdBuffer, tempSlot = 0;

    if (gBattleTypeFlags & BATTLE_TYPE_MULTI)
    {
        partyBattleOrder = gBattleStruct->battlerPartyOrders[battlerId];
        
        for (i = j = 0; i < ARRAY_COUNT(gBattlePartyCurrentOrder); ++j, ++i)
        {
            partyIds[j] = partyBattleOrder[i] >> 4;
            ++j;
            partyIds[j] = partyBattleOrder[i] & 0xF;
        }
        partyIdBuffer = partyIds[slot2];
        
        for (i = 0; i < PARTY_SIZE; ++i)
        {
            if (partyIds[i] == slot)
            {
                tempSlot = partyIds[i];
                partyIds[i] = partyIdBuffer;
                break;
            }
        }
        
        if (i != PARTY_SIZE)
        {
            partyIds[slot2] = tempSlot;
            partyBattleOrder[0] = (partyIds[0] << 4) | partyIds[1];
            partyBattleOrder[1] = (partyIds[2] << 4) | partyIds[3];
            partyBattleOrder[2] = (partyIds[4] << 4) | partyIds[5];
        }
    }
}

u8 GetPartyIdFromBattleSlot(u32 slot)
{
    u8 partyId = gBattlePartyCurrentOrder[slot / 2];
    return (slot & 1) ? partyId & 0xF : partyId >> 4;
}

static void SetPartyIdAtBattleSlot(u32 slot, u32 setVal)
{    
    bool32 modResult = (slot & 1);
    u32 partyId;
    
    slot /= 2;
    partyId = gBattlePartyCurrentOrder[slot];
    
    gBattlePartyCurrentOrder[slot] = modResult ? (partyId & 0xF0) | setVal : (partyId & 0xF) | (setVal << 4);
}

u32 GetPartyIdFromBattlePartyId(u32 battlePartyId)
{
    u32 i, j;

    for (j = i = 0; i < ARRAY_COUNT(gBattlePartyCurrentOrder); ++j, ++i)
    {
        if ((gBattlePartyCurrentOrder[i] >> 4) != battlePartyId)
        {
            ++j;
            if ((gBattlePartyCurrentOrder[i] & 0xF) == battlePartyId)
                return j;
        }
        else
            return j;
    }
    return 0;
}

static void UpdatePartyToBattleOrder(void)
{
    struct Pokemon *partyBuffer = Alloc(sizeof(gPlayerParty));
    u32 i;

    memcpy(partyBuffer, gPlayerParty, sizeof(gPlayerParty));
    
    for (i = 0; i < PARTY_SIZE; ++i)
        memcpy(&gPlayerParty[GetPartyIdFromBattlePartyId(i)], &partyBuffer[i], sizeof(struct Pokemon));
    
    Free(partyBuffer);
}

static void UpdatePartyToFieldOrder(void)
{
    struct Pokemon *partyBuffer = Alloc(sizeof(gPlayerParty));
    u32 i;

    memcpy(partyBuffer, gPlayerParty, sizeof(gPlayerParty));
    
    for (i = 0; i < PARTY_SIZE; ++i)
        memcpy(&gPlayerParty[GetPartyIdFromBattleSlot(i)], &partyBuffer[i], sizeof(struct Pokemon));
    
    Free(partyBuffer);
}

//////////////////////////////////
// MULTI PARTNER PARTY SLIDE IN //
//////////////////////////////////

#define tXPos  data[0]

static void Task_InitMultiPartnerPartySlideIn(u32 taskId)
{
    // The first slide step also sets the sprites offscreen
    gTasks[taskId].tXPos = 256;
    SlideMultiPartyMenuBoxSpritesOneStep(taskId);
    ChangeBgX(2, 0x10000, 0);
    gTasks[taskId].func = Task_MultiPartnerPartySlideIn;
}

static void Task_MultiPartnerPartySlideIn(u32 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    if (!gPaletteFade.active)
    {
        tXPos -= 8;
        SlideMultiPartyMenuBoxSpritesOneStep(taskId);
        
        if (tXPos == 0)
        {
            for (i = MULTI_PARTY_SIZE; i < PARTY_SIZE; ++i)
            {
                if (gMultiPartnerParty[i - MULTI_PARTY_SIZE].species)
                    AnimateSelectedPartyIcon(sPartyMenuBoxes[i].monSpriteId, 0);
            }
            PlaySE(SE_M_HARDEN); // The Harden SE plays once the partners party mons have slid on screen
            gTasks[taskId].func = Task_WaitAfterMultiPartnerPartySlideIn;
        }
    }
}

static void Task_WaitAfterMultiPartnerPartySlideIn(u32 taskId)
{
    // data[0] used as a timer afterwards rather than the x pos
    if (++gTasks[taskId].data[0] == 256)
        Task_ClosePartyMenu(taskId);
}

static void MoveMultiPartyMenuBoxSprite(u32 spriteId, s16 x)
{
    if (x >= 0)
        gSprites[spriteId].x2 = x;
}

static void SlideMultiPartyMenuBoxSpritesOneStep(u32 taskId)
{
    s16 *data = gTasks[taskId].data;
    u32 i;

    for (i = MULTI_PARTY_SIZE; i < PARTY_SIZE; ++i)
    {
        if (gMultiPartnerParty[i - MULTI_PARTY_SIZE].species)
        {
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].monSpriteId, tXPos - 8);
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].itemSpriteId, tXPos - 8);
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].pokeballSpriteId, tXPos - 8);
            MoveMultiPartyMenuBoxSprite(sPartyMenuBoxes[i].statusSpriteId, tXPos - 8);
        }
    }
    ChangeBgX(2, 0x800, 1);
}

#undef tXpos
