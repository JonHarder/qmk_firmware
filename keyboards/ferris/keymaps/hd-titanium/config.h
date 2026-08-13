/*
Copyright 2020 Pierre Chevalier <pierrechevalier83@gmail.com>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

// Pick good defaults for enabling homerow modifiers
#define TAPPING_TERM 155
#define TAPPING_TERM_THUMB 125
// set tapping term per key via `get_tapping_term`
#define TAPPING_TERM_PER_KEY

// #define PERMISSIVE_HOLD  // Triggers mod if you tap another key while holding.
// #define HOLD_ON_OTHER_KEY_PRESS mutually exclusive with PERMISSIVE_HOLD
#define CHORDAL_HOLD     // Constrains holds to opposite-hand combinations.
#define FLOW_TAP_TERM 100 // Disables holds when typing quickly.
#define COMBO_TERM 40
#define QUICK_TAP_TERM 0
#define LINGER_TIME TAPPING_TERM * 1.1

#define ADAPTIVE_TERM 135

#define EE_HANDS
