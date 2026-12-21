#!/usr/bin/env python3
"""Tourmaline: German dialogue next to the English one.

A text that has a German version starts with the control code EXT_CTRL_CODE_TM_LANG and the index
of it in gTourmalineDialogueDe (3 bytes of 7 bits, so a copied text never holds an EOS byte) (asm macro tm_de, written by make_german_dialogue.py). Tourmaline_Localize() follows that
pointer when the game runs in German and skips it otherwise. StringExpandPlaceholders, the
battle string expansion, the text printer and the width functions all call it, so every message
picks its language by itself. Run from the repository root. Refuses to run twice.
"""
import sys

files = {}
def load(p):
    if p not in files:
        files[p] = open(p, encoding='utf-8').read()
    return files[p]

def patch(p, old, new, count=1):
    s = load(p)
    if s.count(old) != count:
        sys.exit('%s: %r found %d times' % (p, old[:70], s.count(old)))
    files[p] = s.replace(old, new)

if 'EXT_CTRL_CODE_TM_LANG' in load('include/constants/characters.h'):
    sys.exit('already patched')

patch('include/constants/characters.h', '#define EXT_CTRL_CODE_TEXT_COLORS            0x1C\n',
      '#define EXT_CTRL_CODE_TEXT_COLORS            0x1C\n'
      '#define EXT_CTRL_CODE_TM_LANG                0x1D // Tourmaline: 3 bytes (7 bits each), index of the German text\n')

patch('asm/macros/event.inc', '\t.macro nop\n', '''\t@ Tourmaline: put before a text that has a German version (see make_german_dialogue.py)
\t.macro tm_de index:req
\t.byte 0xFC, 0x1D, (\\index) & 0x7F, ((\\index) >> 7) & 0x7F, ((\\index) >> 14) & 0x7F
\t.endm

\t.macro nop
''')

patch('include/string_util.h', '#endif', '''// Tourmaline: the German or English version of a text that starts with EXT_CTRL_CODE_TM_LANG.
const u8 *Tourmaline_Localize(const u8 *str);
const u8 *Tourmaline_ReadLangPointer(const u8 *str);

#endif''')

S = 'src/string_util.c'
patch(S, '#include "union_room_chat.h"\n', '#include "union_room_chat.h"\n#include "tourmaline_lang.h"\n\n'
      'extern const u8 *const gTourmalineDialogueDe[];\nextern const u32 gTourmalineDialogueDeCount;\n')
patch(S, '''u8 *StringExpandPlaceholders(u8 *dest, const u8 *src)
{
''', '''const u8 *Tourmaline_ReadLangPointer(const u8 *str)
{
    u32 index = str[0] | (str[1] << 7) | (str[2] << 14);
    if (index >= gTourmalineDialogueDeCount)
        return str + 3;
    return gTourmalineDialogueDe[index];
}

const u8 *Tourmaline_Localize(const u8 *str)
{
    while (str != NULL && str[0] == EXT_CTRL_CODE_BEGIN && str[1] == EXT_CTRL_CODE_TM_LANG)
    {
        if (Tourmaline_IsGerman())
            str = Tourmaline_ReadLangPointer(str + 2);
        else
            str += 5;
    }
    return str;
}

u8 *StringExpandPlaceholders(u8 *dest, const u8 *src)
{
    src = Tourmaline_Localize(src);
''')
patch(S, '''            switch (c)
            {
            case EXT_CTRL_CODE_RESET_FONT:
            case EXT_CTRL_CODE_PAUSE_UNTIL_PRESS:
            case EXT_CTRL_CODE_FILL_WINDOW:''', '''            switch (c)
            {
            case EXT_CTRL_CODE_TM_LANG:
                dest -= 2;
                if (Tourmaline_IsGerman())
                    return StringExpandPlaceholders(dest, Tourmaline_ReadLangPointer(src));
                src += 3;
                break;
            case EXT_CTRL_CODE_RESET_FONT:
            case EXT_CTRL_CODE_PAUSE_UNTIL_PRESS:
            case EXT_CTRL_CODE_FILL_WINDOW:''')
patch(S, '''        [EXT_CTRL_CODE_TEXT_COLORS]            = 4,
    };''', '''        [EXT_CTRL_CODE_TEXT_COLORS]            = 4,
        [EXT_CTRL_CODE_TM_LANG]                = 4,
    };''')

T = 'src/text.c'
patch(T, '''    sTempTextPrinter.printerTemplate = *printerTemplate;
''', '''    sTempTextPrinter.printerTemplate = *printerTemplate;
    sTempTextPrinter.printerTemplate.currentChar = Tourmaline_Localize(sTempTextPrinter.printerTemplate.currentChar);
''')
patch(T, '''            case EXT_CTRL_CODE_SKIP:
                textPrinter->printerTemplate.currentX = *textPrinter->printerTemplate.currentChar + textPrinter->printerTemplate.x;''', '''            case EXT_CTRL_CODE_TM_LANG:
                if (Tourmaline_IsGerman())
                    textPrinter->printerTemplate.currentChar = Tourmaline_ReadLangPointer(textPrinter->printerTemplate.currentChar);
                else
                    textPrinter->printerTemplate.currentChar += 3;
                return RENDER_REPEAT;
            case EXT_CTRL_CODE_SKIP:
                textPrinter->printerTemplate.currentX = *textPrinter->printerTemplate.currentChar + textPrinter->printerTemplate.x;''')
patch(T, '''            case EXT_CTRL_CODE_SPEAKER:
                ++strPos;
                break;''', '''            case EXT_CTRL_CODE_TM_LANG:
                strPos += 3;
                break;
            case EXT_CTRL_CODE_SPEAKER:
                ++strPos;
                break;''', count=2)
patch(T, '''            case EXT_CTRL_CODE_SPEAKER:
                ++str;
                break;''', '''            case EXT_CTRL_CODE_TM_LANG:
                str += 3;
                break;
            case EXT_CTRL_CODE_SPEAKER:
                ++str;
                break;''')
patch(T, '''    isJapanese = 0;
    minGlyphWidth = 0;

    func = GetFontWidthFunc(fontId);''', '''    str = Tourmaline_Localize(str);
    isJapanese = 0;
    minGlyphWidth = 0;

    func = GetFontWidthFunc(fontId);''')
s = load(T)
if '#include "string_util.h"' not in s:
    i = s.index('\n', s.index('#include')) + 1
    files[T] = s[:i] + '#include "string_util.h"\n' + s[i:]
s = load(T)
if '#include "tourmaline_lang.h"' not in s:
    i = s.index('\n', s.index('#include')) + 1
    files[T] = s[:i] + '#include "tourmaline_lang.h"\n' + s[i:]

B = 'src/battle_message.c'
patch(B, '''    u8 fontId = FONT_NORMAL;

    if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))''', '''    u8 fontId = FONT_NORMAL;

    src = Tourmaline_Localize(src);
    if (HasAnyBattleFlags(BATTLE_TYPE_RECORDED_LINK))''')

ES = 'data/event_scripts.s'
s = load(ES)
files[ES] = s.rstrip('\n') + '\n\t.include "data/text_de/dialogue_de.inc"\n'

import os
os.makedirs('data/text_de', exist_ok=True)
if not os.path.exists('data/text_de/dialogue_de.inc'):
    open('data/text_de/dialogue_de.inc', 'w', encoding='utf-8').write('@ Tourmaline: German dialogue, made by make_german_dialogue.py\n'
        '\t.align 2\ngTourmalineDialogueDeCount::\n\t.4byte 0\ngTourmalineDialogueDe::\n\t.4byte 0\n')

for p, s in files.items():
    open(p, 'w', encoding='utf-8').write(s)
print('patched', len(files), 'files')
