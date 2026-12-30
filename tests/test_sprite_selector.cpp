#include "core/cell.hpp"
#include "core/sprite_selector.hpp"
#include "core/types.hpp"

#include <gtest/gtest.h>

TEST(SpriteSelector, ClosedBomb)
{
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::CLOSED, false), mswpr::sprite_type::EMPTY_CLOSED);
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::CLOSED, true), mswpr::sprite_type::BOMB_FAILED);
}

TEST(SpriteSelector, FlaggedBombStaysFlaggedOnEnding)
{
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::FLAGGED, true), mswpr::sprite_type::FLAG);
}

TEST(SpriteSelector, DetonatedBombIsRedOnEnding)
{
  EXPECT_EQ(mswpr::get_sprite_for_bomb(mswpr::cell_state::OPENED, true), mswpr::sprite_type::BOMB_RED);
}
