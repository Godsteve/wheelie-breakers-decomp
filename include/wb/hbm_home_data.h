/* The names of the panes, pane groups and files of the Home Button menu, and the times it uses.
 *
 * Only the files for the first functions of the menu include this: these reach all of their data from one
 * starting address, so the compiler has to know the whole data in the order of the game.
 * The names are those of the layout archive; how the tables are divided was compared with the CC0 project ogws.
 * Nothing here is static, because the compiler leaves out static data that the file does not use. */
#ifndef WB_HBM_HOME_DATA_H
#define WB_HBM_HOME_DATA_H

namespace homebutton {

/* the layouts of the four pointers */
const char *scCursorLytName[4] = {
    "P1_Def.brlyt", "P2_Def.brlyt", "P3_Def.brlyt", "P4_Def.brlyt",
};

/* a pointer is made of three panes: one that moves and two that turn it and its shadow */
const char *scCursorPaneName = "N_Trans";
const char *scCursorRotPaneName = "N_Rot";
const char *scCursorSRotPaneName = "N_SRot";

/* the areas of the main buttons; the fourth button is not in use */
const char *HomeButton::scBtnName[4] = {
    "B_btnL_00", "B_btnL_01", "B_btnL_10", NULL,
};

/* the texts on them */
const char *scTxtName[4] = {
    "T_btnL_00", "T_btnL_01", "T_btnL_10", NULL,
};

/* the pane groups of the main buttons */
const char *scGrName[8] = {
    "btnL_00_inOut", "btnL_01_inOut", "btnL_10_inOut", "btnL_11_inOut", "btnL_00_psh", "btnL_01_psh",
    "btnL_10_psh", "btnL_11_psh",
};

/* their animations, see ButtonAnimation */
const char *scAnimName[3] = {
    "_cntBtn_in.brlan", "_cntBtn_psh.brlan", "_cntBtn_out.brlan",
};

/* animations with a fixed pane group, see PairAnimation ... */
const char *scPairGroupAnimName[15] = {
    "_ltrIcn_on.brlan", "_optn_bar_psh.brlan", "_close_bar_psh.brlan", "_hmMenu_bar_in.brlan",
    "_hmMenu_bar_psh.brlan", "_link_msg_in.brlan", "_link_msg_out.brlan", "_cmn_msg_in.brlan",
    "_cmn_msg_out.brlan", "_cntrl_up.brlan", "_cntrl_wndw_opn.brlan", "_cntrl_dwn.brlan",
    "_hmMenu_bar_out.brlan", "_cmn_msg_rtrn.brlan", "_12btn_on.brlan",
};

/* ... and the groups they belong to */
const char *scPairGroupName[15] = {
    "ltrIcn_on", "optn_bar_psh", "close_bar_psh", "hmMenu_bar_in", "hmMenu_bar_psh", "link_msg_in",
    "link_msg_out", "cmn_msg_in", "cmn_msg_out", "cntrl_up", "cntrl_wndw_opn", "cntrl_dwn", "hmMenu_bar_out",
    "cmn_msg_rtrn", "12btn_on",
};

/* the other animations, see GroupAnimation */
const char *scGroupAnimName[22] = {
    "_hmMenu_strt.brlan", "_hmMenu_fnsh.brlan", "_optn_bar_in.brlan", "_optn_bar_out.brlan",
    "_optn_btn_in.brlan", "_optn_btn_psh.brlan", "_vb_btn_wht_psh.brlan", "_optn_btn_out.brlan",
    "_vb_btn_ylw_psh.brlan", "_sound_gry.brlan", "_sound_ylw.brlan", "_cmn_msg_btn_in.brlan",
    "_cmn_msg_btn_out.brlan", "_cmn_msg_btn_psh.brlan", "_vb_btn_ylw_ylw.brlan", "_btry_wink.brlan",
    "_btry_gry.brlan", "_btry_wht.brlan", "_btry_wink_gry.brlan", "_close_bar_in.brlan",
    "_close_bar_out.brlan", "_btry_red.brlan",
};

/* the pane groups they run on, see PaneGroup */
const char *scGroupName[35] = {
    "hmMenu_strt", "hmMenu_fnsh", "hmMenuBck_strt", "hmMenuBck_fnsh", "optn_bar_in", "optn_bar_out",
    "optnBtn_00_inOut", "optnBtn_01_inOut", "optnBtn_10_inOut", "optnBtn_11_inOut", "optnBtn_20_inOut",
    "optnBtn_00_psh", "optnBtn_01_psh", "optnBtn_10_psh", "optnBtn_11_psh", "optnBtn_20_psh",
    "optnBtn_10_cntrl", "msgBtn_00_inOut", "msgBtn_01_inOut", "msgBtn_00_psh", "msgBtn_01_psh", "vol_00",
    "vol_01", "vol_02", "vol_03", "vol_04", "vol_05", "vol_06", "vol_07", "vol_08", "vol_09", "plyr_00",
    "plyr_01", "plyr_02", "plyr_03",
};

/* the picture of a letter and the four players */
const char *scFuncPaneName[5] = {
    "let_icn_00", "N_plyr_00", "N_plyr_01", "N_plyr_02", "N_plyr_03",
};

/* the areas that react to the pointer, see TouchPane */
const char *HomeButton::scFuncTouchPaneName[10] = {
    "B_btn_00", "B_bar_10", "B_optnBtn_00", "B_optnBtn_01", "B_optnBtn_10", "B_optnBtn_11", "B_optnBtn_20",
    "B_BtnA", "B_BtnB", "cntrl_00",
};

/* the texts of the messages */
const char *scFuncTextPaneName[3] = {
    "T_msg_00", "T_msg_01", "T_Dialog",
};

/* the bars of the battery display, four for each player */
extern "C" {
const char *scBatteryPaneName[4][4] = {
    {"btryPwr_00_0", "btryPwr_00_1", "btryPwr_00_2", "btryPwr_00_3"},
    {"btryPwr_01_0", "btryPwr_01_1", "btryPwr_01_2", "btryPwr_01_3"},
    {"btryPwr_02_0", "btryPwr_02_1", "btryPwr_02_2", "btryPwr_02_3"},
    {"btryPwr_03_0", "btryPwr_03_1", "btryPwr_03_2", "btryPwr_03_3"},
};
}

/* times in frames, unless noted otherwise */
extern const int scReConnectTime = 3600;
extern const int scReConnectTime2 = 3570;
extern const int scPadDrawWaitTime = 5;
extern const int scGetPadInfoTime = 100;
extern const int scForcusSEWaitTime = 2;
extern const f32 scOnPaneVibTime = 3.0f;
extern const f32 scOnPaneVibWaitTime = 9.0f;
extern const int scWaitStopMotorTime = 30;
extern const int scWaitDisConnectTime = 180;

} // namespace homebutton

#endif
