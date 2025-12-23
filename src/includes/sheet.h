#pragma once

#include "defs.h"
#include <stdint.h>

void print_hand(dice_set hand);

void set(sheet *player_sheet, dice_set value);

void state(sheet *player_sheet);
