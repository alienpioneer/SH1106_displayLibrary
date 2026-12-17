#pragma once
#include "SH1106_monoDisplay.h"
#include "SH1106_Resources.h"

const SH1106_monoDisplay::AsciiFontView terminalFont
{
  &SH1106_RESOURCES::Terminal6x8[0][0],
  96,
  5,
  32
};

const SH1106_monoDisplay::AsciiFontView terminalFont16
{
  &SH1106_RESOURCES::Terminal11x16[0][0],
  96,
  22,
  32
};
