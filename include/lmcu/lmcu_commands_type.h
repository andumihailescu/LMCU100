#pragma once

#include <cstdint>

class ECUContext;

using CommandHandler = void (*)(const uint8_t *, uint8_t, ECUContext *);