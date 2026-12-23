/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
class CharWriter {
public:
    /* 0x00 */ u8 unk00[0x4C];
};

template <typename T>
class TagProcessorBase;

/* Draws whole strings with a CharWriter. T is the type of one character. */
template <typename T>
class TextWriterBase : public CharWriter {
public:
    f32 GetCharSpace() const;

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* Returns the extra gap between two characters. */
template <>
/* Returns the extra space between characters. */
f32 TextWriterBase<wchar_t>::GetCharSpace() const {
    return mCharSpace;
}
} // namespace ut
} // namespace nw4hbm
