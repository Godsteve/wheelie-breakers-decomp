/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
typedef struct HomeButton HomeButton;

/* the only Home Button menu, NULL while there is none */
extern HomeButton *homebutton_HomeButton_spHomeButtonObj;

/* Returns the menu object that createInstance built. */
HomeButton *getInstance__Q210homebutton10HomeButtonFv(void) {
    return homebutton_HomeButton_spHomeButtonObj;
}
