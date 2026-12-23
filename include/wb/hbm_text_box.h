/* Measuring text for the text boxes of the Home Button menu's layout library.
 * These functions are private to the original file, so their symbol names contain the name of that file. */
#ifndef WB_HBM_TEXT_BOX_H
#define WB_HBM_TEXT_BOX_H

#include "wb/hbm_lyt.h"

namespace {
using namespace nw4hbm;

/* Measures one line of text. Reading stops at the end of the text, at a line break, or when the line
 * becomes wider than maxWidth. In the last case *isTooWide is set, and the character that did not fit
 * is left for the next line. Returns the number of characters that belong to the line. */
template <typename T>
int CalcLineRectImpl(ut::Rect *result, ut::TextWriterBase<T> *writer, const T *text, int length, f32 maxWidth, bool *isTooWide) {
    ut::PrintContext<T> context = {writer, text, 0.0f, 0.0f, 0};
    const ut::Font *font = writer->GetFont();
    f32 x = 0.0f;
    bool addSpace = false;      /* no gap in front of the first character */

    ut::CharStrmReader reader = font->GetCharStrmReader();
    const T *lastGood = static_cast<const T *>(reader.GetCurrentPos());

    /* the line height can be negative, for text that runs upwards */
    result->left = 0.0f;
    result->right = 0.0f;
    result->top = ut::Min(0.0f, writer->GetLineHeight());
    result->bottom = ut::Max(0.0f, writer->GetLineHeight());
    *isTooWide = false;

    reader.Set(text);
    ut::Rect lastGoodRect = *result;

    /* before each new character, remember place and size of what has fitted so far */
    for (u16 code = reader.Next(); static_cast<const T *>(reader.GetCurrentPos()) - text <= length;
         lastGood = static_cast<const T *>(reader.GetCurrentPos()), code = reader.Next(), lastGoodRect = *result) {
        if ((int)code < L' ') {
            /* control code: the tag processor says how much room it takes and how to go on */
            ut::Operation operation;
            ut::Rect rect(x, 0.0f, 0.0f, 0.0f);

            context.str = static_cast<const T *>(reader.GetCurrentPos());
            context.flags = 0;
            context.flags |= addSpace ? 0 : 1;
            writer->SetCursorX(x);

            operation = writer->GetTagProcessor().CalcRect(&rect, code, &context);
            reader.Set(context.str);

            result->left = ut::Min(result->left, rect.left);
            result->top = ut::Min(result->top, rect.top);
            result->right = ut::Max(result->right, rect.right);
            result->bottom = ut::Max(result->bottom, rect.bottom);
            x = writer->GetCursorX();

            if (result->GetWidth() > maxWidth) {
                *isTooWide = true;
                break;
            }

            if (operation == ut::OPERATION_END_DRAW) {
                return length;
            } else if (operation == ut::OPERATION_NO_CHAR_SPACE) {
                addSpace = false;
            } else if (operation == ut::OPERATION_CHAR_SPACE) {
                addSpace = true;
            } else if (operation == ut::OPERATION_NEXT_LINE) {
                goto lineEnd;
            }
        } else {
            /* ordinary character */
            if (addSpace) {
                x += writer->GetCharSpace();
            }
            addSpace = true;

            if (writer->IsWidthFixed()) {
                x += writer->GetFixedWidth();
            } else {
                x += writer->GetFont()->GetCharWidth(code) * writer->GetScaleH();
            }

            result->left = ut::Min(result->left, x);
            result->right = ut::Max(result->right, x);

            if (result->GetWidth() > maxWidth) {
                *isTooWide = true;
                goto lineEnd;
            }
        }
    }

lineEnd:
    if (*isTooWide && lastGood) {
        *result = lastGoodRect;
        return lastGood - text;
    } else {
        return static_cast<const T *>(reader.GetCurrentPos()) - text;
    }
}

/* Counts the characters of the next line and measures its width. The work is done with
 * a copy of the writer, because measuring moves its cursor. */
template <typename T>
int CalcLineLength(f32 *width, ut::TextWriterBase<T> *writer, const T *text, int length, f32 maxWidth, bool *isTooWide) {
    ut::Rect rect;
    ut::TextWriterBase<T> copy = *writer;
    copy.SetCursor(0.0f, 0.0f);

    int count = CalcLineRectImpl(&rect, &copy, text, length, maxWidth, isTooWide);
    *width = rect.GetWidth();
    return count;
}

/* Measures a text of several lines: the smallest rectangle that holds all of them. */
template <typename T>
void CalcStringRectImpl(ut::Rect *result, ut::TextWriterBase<T> *writer, const T *text, int length, f32 maxWidth) {
    int remaining = length;
    const T *position = text;

    result->left = 0.0f;
    result->right = 0.0f;
    result->top = 0.0f;
    result->bottom = 0.0f;
    writer->SetCursor(0.0f, 0.0f);

    do {
        ut::Rect rect;
        bool isTooWide;
        int count = CalcLineRectImpl(&rect, writer, position, remaining, maxWidth, &isTooWide);

        if (isTooWide) {
            /* the text has no line break here, so one is put in to move the cursor down */
            CalcLineRectImpl(&rect, writer, L"\n", 1, maxWidth, &isTooWide);
        }

        position += count;
        remaining -= count;

        result->left = ut::Min(result->left, rect.left);
        result->top = ut::Min(result->top, rect.top);
        result->right = ut::Max(result->right, rect.right);
        result->bottom = ut::Max(result->bottom, rect.bottom);
    } while (remaining > 0);
}

template <typename T>
void CalcStringRect(ut::Rect *result, ut::TextWriterBase<T> *writer, const T *text, int length, f32 maxWidth) {
    ut::TextWriterBase<T> copy = *writer;
    CalcStringRectImpl(result, &copy, text, length, maxWidth);
}
}

namespace nw4hbm {
namespace lyt {

/* How the free room is shared out between left and right: 0 = all on the right side of
 * the text, 0.5 = half on each side, 1 = all on the left. */
inline f32 TextBox::GetTextMagH() const {
    f32 share = 0.0f;
    switch (GetTextPositionH()) {
    default:
    case HORIZONTALPOSITION_LEFT:
        share = 0.0f;
        break;
    case HORIZONTALPOSITION_CENTER:
        share = 0.5f;
        break;
    case HORIZONTALPOSITION_RIGHT:
        share = 1.0f;
        break;
    }
    return share;
}

/* The same for the room above and below the text. */
inline f32 TextBox::GetTextMagV() const {
    f32 share = 0.0f;
    switch (GetTextPositionV()) {
    default:
    case VERTICALPOSITION_TOP:
        share = 0.0f;
        break;
    case VERTICALPOSITION_CENTER:
        share = 0.5f;
        break;
    case VERTICALPOSITION_BOTTOM:
        share = 1.0f;
        break;
    }
    return share;
}

}
}

#endif
