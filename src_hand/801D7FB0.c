/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
/* reads a text character by character; which function does the work depends on the encoding */
class CharStrmReader {
public:
    typedef u16 (CharStrmReader::*ReadFunc)();
    CharStrmReader(ReadFunc function) : text(NULL), readNext(function) {}

private:
    /* 0x0 */ const void *text;
    /* 0x4 */ const ReadFunc readNext;
};

/* only the part of the class that is needed here */
class Font {
public:
    CharStrmReader GetCharStrmReader() const;

private:
    /* 0x0 */ void *vtable;
    /* 0x4 */ CharStrmReader::ReadFunc readFunction;
};

/* Makes a reader for texts in the encoding of this font. It does not point to a text yet. */
CharStrmReader Font::GetCharStrmReader() const {
    return CharStrmReader(readFunction);
}
}
}
