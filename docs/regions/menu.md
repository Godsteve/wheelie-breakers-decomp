# Region 0x800C8000-0x80124C00: menus, tuning, match-up, save

Every function in the range has an entry in `docs/names/menu.json`. The evidence is in each entry. Structs are in `docs/structs/menu.h`.

How sure the names are: names of `...Task` classes, `CTuneProcBase` children and `CRaceCamera...` classes are real, from RTTI strings. All other class names, all method names and all file paths are descriptive. "proven" for those means that the behaviour is clear, not that the name is original.

## Patterns

- **Task**: derives from CLwTask (vtable lbl_802675F0). Slots: +08 dtor, +1c suspend, +28 end, +2c is ended, +30 Init, +34 WaitLoad, +44/48/4c Exec (normal, pause, error), +50 to +64 DrawPre and DrawPost, +68 Draw, +6c DrawMid, +70 ExecChild. Slot names are descriptive.
- **Task, Menu, View**: most small menus are a task, a menu object (Start, Exec, Draw, ExecInput) and a view (Create, Reset, Draw, cursor). These were copied: the GP, story clear, edit and match-up top files are almost the same code.
- **Tuning screens**: derive from CTuneProcBase (vtable lbl_8026F0B8): WaitLoad, Exec, Draw, Release.
- **CMatchUpTask**: three member pointers (Init, Draw, Exec) are copied from the 24 rows of lbl_80274328. Screens: C0000 entry, C2300 Duel Runner, C3210, C3310 and CDekkiSelectMainCpu recipe, C5000 opponent, C6000 race settings.
- **HUD parts**: made by 80067968 with ctor, Create, Reset, Start, Update, Draw, and deleted by 80067744.
- **The many "Model%d" and "ref" users**: these are nw4r `ResNode::ref()` checks compiled inline. The code finds nodes "Model0", "Model1" and so on in a layout model and puts text and buttons at their positions. They are not one class.

## Files (suggested)

| start | file | classes | what it does |
|---|---|---|---|
| 800C80B8 | game/cardshop/card_list_panel.cpp | CCardListPanel | shop and trade list of four card slots |
| 800C96B8 | game/tune/tune_proc_base.cpp | CTuneProcBase | base class of the tuning screens |
| 800C9708 | game/cardshop/card_shop_list.cpp | CCardShopList | list of cards on sale |
| 800C9AB0 | game/cardshop/card_shop.cpp | CCardShop, ResNode | card shop screen |
| 800CB860 | game/cardshop/card_shop_task.cpp | CCardShopTask | card shop task |
| 800CBAE0 | game/tune/dwhell_tune_edit.cpp | CDwhellTuneEditMain, CDwhellTuneView | Duel Runner part editing |
| 800CF0C4 | game/menu/card_info_window.cpp | CCardInfoWindow | card text window, singleton gCardInfoWindow |
| 800D04A8 | game/menu/card_set.cpp | CCardSet | 126 card entries, stock and deck lists, sort and filter |
| 800D179C | game/menu/card_thumb.cpp | CCardThumb | card picture model with shared archive |
| 800D1BCC | game/menu/deck_view.cpp | CDeckView | grid of the deck cards |
| 800D368C | game/menu/scroll_list.cpp | CScrollList | plain scrolling list |
| 800D3984 | game/menu/text_pane_set.cpp | CTextPaneSet, CTextPane | text panes read from layout nodes named font_SIZE_ALIGN_VARIANT |
| 800D4298 | game/story/prologue_task.cpp | CPrologue, CPrologueFile, CPrologueTask | story prologue |
| 800D5008 | game/tune/dekki_tune_menu_view.cpp | CDekkiTuneMenuView | deck tuning menu |
| 800D5CEC | game/tune/dekki_recipe_list.cpp | CDekkiRecipeList | the ten deck recipes |
| 800D6924 | game/tune/dekki_tune_menu.cpp | CDekkiTuneMenu | deck tuning menu |
| 800D79CC | game/tune/dekki_tune_task.cpp | CDekkiTuneTask | deck tuning menu |
| 800D7C4C | game/tune/dekki_edit_main.cpp | CDekkiEditMain, CDekkiEditView | deck editor |
| 800D9A4C | game/tune/dekki_recipe_read_main.cpp | CDekkiRecipeReadMain | load a recipe |
| 800DA4D8 | game/tune/dekki_recipe_write_main.cpp | CDekkiRecipeWriteMain | save a recipe |
| 800DB1A8 | game/tune/destiny_draw.cpp | CDestinyDraw | favourite card choice |
| 800DBE5C | game/tune/destiny_draw_task.cpp | CDestinyDrawTask | task of the favourite card choice |
| 800DC0DC | game/tune/dwhell_tune_menu.cpp | CDwhellTuneMenu, CDwhellTuneMenuView | Duel Runner tuning menu |
| 800DCE28 | game/tune/dwhell_tune_task.cpp | CDwhellTuneTask | Duel Runner tuning menu |
| 800DD004 | game/tune/dwhell_tune_cng_main.cpp | CDwhellTuneCngMain, CDwhellTuneCngView | change Duel Runner |
| 800DE060 | game/tune/test_riding.cpp | CTestRiding, CTestRidingView | test ride, 13 courses |
| 800DF3F0 | game/tune/test_riding_task.cpp | CTestRidingTask | task of the test ride |
| 800DF728 | game/save/wii_remote_save.cpp | CWiiRemoteSave, CWiiRemoteSaveView | write profile to a Wii Remote |
| 800E17E0 | game/save/wii_remote_save_task.cpp | CWiiRemoteSaveTask | task of the Wii Remote write screen |
| 800E19C8 | game/race/race_card_motion.cpp | CRaceCardMotion | per racer card effect, role partly guessed |
| 800E2584 | game/race/race_hud_map.cpp | CRaceMapHud | course map of the race HUD |
| 800E3F24 | game/story/ending_task.cpp | CEndingTask, CStaffRoll, CStaffRollFile | staff roll |
| 800E49AC | game/race/race_hud_title.cpp | RaceTitleHud | course name, rule and race name before a race |
| 800E52B4 | game/race/race_hud_ranking.cpp | RaceRankingHud | eight slots by rank with character and name |
| 800E6724 | game/title/konami_logo_task.cpp | CKonamiLogoView, CKonamiLogo, CKonamiLogoFile, CKonamiLogoTask | logo at start-up |
| 800E7254 | game/menu/yes_no_window.cpp | CYesNoWindow | two button dialog |
| 800E8188 | game/race/race_pause_menu.cpp | CRacePauseMenu | pause and retry menus |
| 800EADE0 | game/system/init_task.cpp | CInitTask | creates the resident tasks |
| 800EAFCC | game/title/opening.cpp | COpening, COpeningCut | opening demo: /OpDemo cuts driven by _Movie_Text.txt |
| 800EDB98 | game/title/opening_task.cpp | COpeningTask | task of the opening demo |
| 800EDDEC | game/menu/keyboard_task.cpp | CKeybord, CKeybordTask | player name |
| 800EE5CC | game/menu/keyboard_window.cpp | CKeyboardWindow | on-screen keyboard, 75 keys |
| 800F0F54 | game/story/story_char_file.cpp | CStoryCharFile | character picture files |
| 800F111C | game/story/gp_inter_task.cpp | CGPInterMenu, CGPInterView, CGPInterTask | Intermission menu between cup races |
| 800F28AC | game/story/gp_complete_task.cpp | CGPCompleteMenu, CGPCompleteTask, CGPCompleteView | picture after the last cup |
| 800F33D8 | game/story/gp_clear_task.cpp | CGPClearMenu, CGPClearTask, CGPClearView | cup won picture |
| 800F4078 | game/story/gp_over_task.cpp | CGPOverMenu, CGPOverTask, CGPOverView | lost race window with advice text |
| 800F4E5C | game/matchup/match_up_opponent.cpp | CMatchUpOpponentSelect | computer opponents, 15 characters |
| 800F6F54 | game/tune/dekki_select_main_cpu.cpp | CDekkiSelectMainCpu | recipe select, one player |
| 800F7794 | game/matchup/match_up_unk_window.cpp | CMatchUpUnkWindow | use not found |
| 800F7900 | game/matchup/match_up_task.cpp | CMatchUpTask | state machine of the match-up menus |
| 800F9320 | game/matchup/match_up_race_settings.cpp | CMatchUpRaceSettings | rules, course, laps, music |
| 800FB060 | game/race/race_hud_time.cpp | RaceTimeHud | lap and total times, only in mode 3 |
| 800FCF28 | game/story/story_clear_task.cpp | CStoryClearMenu, CStoryClearTask, CStoryClearView | story end pictures |
| 800FDA80 | game/story/story_clear_b_task.cpp | CStoryClearBMenu, CStoryClearBTask, CStoryClearBView | story end pictures |
| 800FE5D8 | game/matchup/match_up_unk_screen.cpp | CMatchUpUnkScreen | use not found |
| 800FE744 | game/race/racer_status_hud_2p.cpp | RacerStatusHud2P | life, face and icons for 1 or 2 views |
| 801057A0 | game/race/racer_status_hud_4p.cpp | RacerStatusHud4P | the same for 3 or 4 views |
| 80106A5C | game/system/now_loading_task.cpp | CNowLoadingTask | loading picture |
| 80106DF0 | game/option/ds_link.cpp | DsLink | link to WCS 2009 on a DS, own thread |
| 801071A0 | game/matchup/match_up_recipe_select_2p.cpp | CMatchUpRecipeSelect2P | recipe select, two players |
| 80108158 | game/race/race_hud_cleared.cpp | RaceClearedHud | "Cleared" text, only in mode 2 |
| 80108618 | game/matchup/match_up_runner_select.cpp | CMatchUpRunnerSelect | Duel Runner choice |
| 80109728 | game/matchup/match_up_recipe_select_4p.cpp | CMatchUpRecipeSelect4P | recipe select, up to four players |
| 8010BE0C | game/menu/ride_preview.cpp | CRidePreview | 3D preview of bike and rider |
| 8010E034 | game/menu/card_detail_panel.cpp | CCardDetailPanel | card panel with icons, stats and text |
| 8010F350 | game/tune/dekki_recipe_name_cng_main.cpp | CDekkiRecipeNameCngMain | rename a recipe |
| 8010FFB8 | game/matchup/match_up_entry.cpp | MatchUpEntry, CMatchUpEntry | players join and choose console or Remote data |
| 80112FB8 | game/race/race_camera_replay.cpp | CRaceCameraReplay, CReplayCameraBox | replay camera from cam/box nodes of the course |
| 80114DD0 | game/tune/player_edit_task.cpp | CPlayerEditMenu, CPlayerEditTask, CPlayerEditView | list for choice of the player character, "Character Design" |
| 801165D4 | game/tune/dwhell_edit_task.cpp | CDWhellEditMenu, CDWhellEditTask, CDWhellEditView | the same list for Duel Runners |
| 80117D94 | game/tune/keybord_dwhell_task.cpp | CKeybordDwhellMenu, CKeybordDwhellTask | Duel Runner name |
| 801185C8 | game/race/race_hud_replay.cpp | RaceReplayHud | "Replay" text |
| 801189BC | game/menu/button_guide.cpp | CButtonGuide | button help picture, Remote or Nunchuk |
| 80118D58 | game/story/unlock_task.cpp | CUnLockView, CUnLockMenu, CUnLockTask | unlock messages |
| 80119AE0 | game/story/game_over_file.cpp | CGameOverFile | files of the GP over window |
| 80119CAC | game/save/load_task.cpp | CLoadTask | load at start-up |
| 80119F14 | game/save/save_load_task.cpp | CSaveLoadTask | save, load and create with dialogs |
| 8011ABC8 | game/system/file_delete_task.cpp | CFileDeleteTask | frees files after the disc is done |
| 8011AF44 | game/system/dvd_err_task.cpp | CDVDErrTask | disc error screen |
| 8011B3C0 | game/menu/new_mark.cpp | CNewMark | NEW mark |
| 8011B820 | game/matchup/match_up_top_task.cpp | CMatchUpTopMenu, CMatchUpTopTask, CMatchUpTopView | match-up top menu |
| 8011CBD8 | game/system/error_window.cpp | CErrorWindow | error message window |
| 8011D258 | game/system/pad_err_task.cpp | CPadErrTask | Remote and Nunchuk errors |
| 8011D80C | game/story/story_next_task.cpp | CStoryNextMenu, CStoryNextTask, CStoryNextView | next stage or exit |
| 8011E8A0 | game/title/warning_logo_task.cpp | CWarningLogoView, CWarningLogo, CWarningLogoFile, CWarningLogoTask | controller strap warning picture |
| 8011F368 | game/race/ai_difficulty.cpp | AIDifficulty | AIDifficult.txt |
| 801207F8 | game/race/race_camera_summon.cpp | CRaceCameraSummon | summon camera |
| 80120E98 | game/race/race_hud_cutin.cpp | RaceCutinHud | mc and character cut-ins |
| 80122360 | game/race/race_camera_course.cpp | CRaceCameraCourse | course camera |
| 80123000 | game/option/option_summon_camera_view.cpp | OptionSummonCameraView | option "Summoning Camera" |
| 80123C98 | game/race/course_light_glare.cpp | CourseLightGlare | lens flare |
| 80124134 | game/race/race_ai_data.cpp | RaceAIData | holds AICardData and AIDifficulty |
| 80124270 | game/race/race_camera_back.cpp | CRaceCameraBack | camera behind the racer |

File borders come from class changes, vtable order and static init functions. They are suggestions.

## Open questions

- CMatchUpTask +2c and +30 (dtors 800F7794 and 800FE5D8) are freed, but no code that creates them was found. They may be left-over screens.
- RaceAIData 80124258 and 80124264 both only clear byte +8. Its reader was not found here.
- CSaveLoadTask modes 0 and 1 both save. The exact reason for two modes is not known.
- Empty functions called as Reset or Update are named from their place in the caller only.
