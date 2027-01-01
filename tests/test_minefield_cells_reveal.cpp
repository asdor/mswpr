#include "core/game_difficulty.hpp"
#include "core/minefield.hpp"
#include "test_utils/mocked_mines_generator.hpp"

#include <vector>

#include <gtest/gtest.h>

namespace
{
  void check_not_bombs_are_opened(const mswpr::minefield& field, int offset_y = 0)
  {
    for (size_t y = 0; y < field.get_height() - offset_y; ++y)
    {
      for (size_t x = 0; x < field.get_width(); ++x)
      {
        const auto& cell = field[x, y];
        if (cell.is_bomb())
        {
          EXPECT_TRUE(cell.is_closed()) << "at (" << x << ", " << y << ")\n";
        }
        else
        {
          EXPECT_TRUE(cell.is_opened()) << "at (" << x << ", " << y << ")\n";
        }
      }
    }
  }
}  // namespace

TEST(MinefieldRevealCells, RevealCells)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({
    { 0, 2 },
  });

  const mswpr::game_difficulty difficulty{
    .field_width = 3,
    .field_height = 3,
    .mines_count = mocked_generator.get_mines_cnt(),
  };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(1, 0);

  check_not_bombs_are_opened(field);
}

TEST(MinefieldRevealCells, AngleComponent)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({
    { 2, 0 },
    { 1, 4 },
  });
  const mswpr::game_difficulty difficulty{
    .field_width = 3,
    .field_height = 5,
    .mines_count = mocked_generator.get_mines_cnt(),
  };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(0, 2);

  check_not_bombs_are_opened(field, 1);

  // process last line manually
  EXPECT_TRUE((field[0, 4].is_closed()));
  EXPECT_TRUE((field[1, 4].is_closed()));
  EXPECT_TRUE((field[2, 4].is_closed()));
}

TEST(MinefieldRevealCells, MineInTheMiddleComponent)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({
    { 2, 2 },
  });

  const mswpr::game_difficulty difficulty{
    .field_width = 5,
    .field_height = 5,
    .mines_count = mocked_generator.get_mines_cnt(),
  };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(0, 0);

  check_not_bombs_are_opened(field);
}

TEST(MinefieldRevealCells, OneComponentByDiagonal)
{
  const mswpr::unit_tests::mocked_generator mocked_generator({
    { 0, 0 },
    { 3, 3 },
  });

  const mswpr::game_difficulty difficulty{
    .field_width = 4,
    .field_height = 4,
    .mines_count = mocked_generator.get_mines_cnt(),
  };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(3, 0);

  check_not_bombs_are_opened(field);
}

TEST(MinefieldRevealCells, UnflagEmptyThenRevealThenWinIsDetected)
{
  // * * 1 .
  // 2 2 1 .
  // . . 1 1
  // . . 1 *
  const mswpr::unit_tests::mocked_generator mocked_generator({
    { 0, 0 },
    { 1, 0 },
    { 3, 3 },
  });

  const mswpr::game_difficulty difficulty{
    .field_width = 4,
    .field_height = 4,
    .mines_count = mocked_generator.get_mines_cnt(),
  };
  mswpr::minefield field(difficulty);
  field.generate(mocked_generator);

  field.reveal_closed(3, 0);
  field.toggle_flag(0, 3);
  field.reveal_closed(1, 2);
  EXPECT_FALSE(field.is_deminied());
  field.toggle_flag(0, 3);
  field.reveal_closed(0, 3);

  check_not_bombs_are_opened(field);
  EXPECT_TRUE(field.is_deminied());
}
