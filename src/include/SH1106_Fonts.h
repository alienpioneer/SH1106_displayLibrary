#pragma once
#include "SH1106_monoDisplay.h"
#include "SH1106_Resources.h"

namespace SH1106
{

const SH1106_monoDisplay::AsciiFontView terminalFont
{
  &SH1106_RESOURCES::Terminal6x8[0][0], // data
  96, // glyphCount
  5,  // bytesPerGlyph
  5,  // widthColumns
  1,  // heightPages
  32  // firstCharacterCode
};

const SH1106_monoDisplay::AsciiFontView terminalFont16
{
  &SH1106_RESOURCES::Terminal11x16[0][0],
  96, // glyphCount
  22, // bytesPerGlyph
  11, // widthColumns
  2,  // heightPages
  32  // firstCharacterCode
};

} // namespace SH1106
