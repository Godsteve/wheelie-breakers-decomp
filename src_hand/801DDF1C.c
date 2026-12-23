/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
class CharWriter {
public:
    ~CharWriter();

    /* 0x00 */ u8 unk00[0x4C];
};

template <typename T>
class TagProcessorBase;

/* Draws whole strings with a CharWriter. T is the type of one character. */
template <typename T>
class TextWriterBase : public CharWriter {
public:
    ~TextWriterBase();

    /* 0x4C */ f32 mCharSpace; /* extra gap between two characters */
    /* 0x50 */ f32 mLineSpace; /* extra gap between two lines */
    /* 0x54 */ int mTabWidth;  /* distance of the tab stops in characters */
    /* 0x58 */ u32 mDrawFlag;
    /* 0x5C */ TagProcessorBase<T>* mTagProcessor;
};

/* The writer owns nothing itself; only the CharWriter below it is cleaned up. */
template <>
/* Destructor of the text writer for wide strings; the parent class does the rest. */
TextWriterBase<wchar_t>::~TextWriterBase() {
}
} // namespace ut
} // namespace nw4hbm
