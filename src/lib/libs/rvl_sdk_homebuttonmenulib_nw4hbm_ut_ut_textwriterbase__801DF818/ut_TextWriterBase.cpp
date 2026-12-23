/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase__801DF818/ut_TextWriterBase.cpp: __sinit_\ut_TextWriterBase_cpp. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_textwriterbase.c, kept apart because its declarations differ from its neighbours'. */
/* 801DF818 size 0xA4 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
namespace nw4hbm {
namespace ut {
/* Handles control codes inside a text, such as a new line or a tab. */
template <typename T>
class TagProcessorBase {
public:
    TagProcessorBase();
    ~TagProcessorBase();

    void* const* mVtable;
};

template <typename T>
class TextWriterBase {
public:
    static TagProcessorBase<T> mDefaultTagProcessor;
};

/* The tag processor that every new text writer uses at first. There is one for each kind of string.
   The compiler makes the start-up function from these two definitions. */
template <typename T>
TagProcessorBase<T> TextWriterBase<T>::mDefaultTagProcessor;

template class TextWriterBase<char>;
template class TextWriterBase<wchar_t>;
} // namespace ut
} // namespace nw4hbm
