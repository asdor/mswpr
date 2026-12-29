#include "core/cell.hpp"

#include <gtest/gtest.h>

TEST(Cell, DefaultConstructor)
{
  const mswpr::cell cell;
  EXPECT_EQ(cell.get_value(), mswpr::cell_value::BOMB);
  EXPECT_EQ(cell.get_state(), mswpr::cell_state::CLOSED);
}

TEST(Cell, CellValueConstructor)
{
  const mswpr::cell cell(mswpr::cell_value::THREE);
  EXPECT_EQ(cell.get_value(), mswpr::cell_value::THREE);
  EXPECT_EQ(cell.get_state(), mswpr::cell_state::CLOSED);
}

TEST(Cell, CopyConstructor)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);

  const mswpr::cell another_cell = cell;
  EXPECT_EQ(another_cell.get_value(), mswpr::cell_value::TWO);
  EXPECT_EQ(another_cell.get_state(), mswpr::cell_state::OPENED);
}

TEST(Cell, MoveConstructor)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);

  const mswpr::cell another_cell(std::move(cell));  // NOLINT(performance-move-const-arg)
  EXPECT_EQ(another_cell.get_value(), mswpr::cell_value::TWO);
  EXPECT_EQ(another_cell.get_state(), mswpr::cell_state::OPENED);
}

TEST(Cell, SetValue)
{
  const mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.get_value(), mswpr::cell_value::TWO);
}

TEST(Cell, SetState)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);
  EXPECT_EQ(cell.get_state(), mswpr::cell_state::OPENED);
}

TEST(Cell, IsEmpty)
{
  const mswpr::cell cell(mswpr::cell_value::EMPTY);
  EXPECT_TRUE(cell.is_empty());
}

TEST(Cell, IsBomb)
{
  const mswpr::cell cell;
  EXPECT_TRUE(cell.is_bomb());
}

TEST(Cell, IsClosed)
{
  mswpr::cell cell;
  EXPECT_TRUE(cell.is_closed());
}

TEST(Cell, IsOpened)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);
  EXPECT_TRUE(cell.is_opened());
}

TEST(Cell, IsDetonated)
{
  mswpr::cell cell;
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::DETONATED);
}

TEST(Cell, ToggleFlagOnBomb)
{
  mswpr::cell cell;
  cell.toggle_flag();
  EXPECT_TRUE(cell.is_flagged());
  cell.toggle_flag();
  EXPECT_FALSE(cell.is_flagged());
}

TEST(Cell, ToggleFlagOnNumber)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  cell.toggle_flag();
  EXPECT_TRUE(cell.is_flagged());
  cell.toggle_flag();
  EXPECT_FALSE(cell.is_flagged());
}

TEST(Cell, FlagIsNotToggledIfCellIsOpened)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);
  cell.toggle_flag();
  EXPECT_FALSE(cell.is_flagged());
}

TEST(Cell, NumberOnOpen_WasClosed)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);
}

TEST(Cell, NumberOnOpen_WasOpened)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::OPENED);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::IGNORED);
}

TEST(Cell, NumberOnOpen_WasFlagged)
{
  mswpr::cell cell(mswpr::cell_value::TWO);
  cell.toggle_flag();
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::IGNORED);
}

TEST(Cell, BombOnOpen_WasClosed)
{
  mswpr::cell cell;
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::DETONATED);
}

TEST(Cell, BombOnOpen_WasDetonated)
{
  mswpr::cell cell;
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::DETONATED);
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::DETONATED);
}

TEST(Cell, BombOnOpen_WasFlagged)
{
  mswpr::cell cell;
  cell.toggle_flag();
  EXPECT_EQ(cell.open(), mswpr::open_cell_result::IGNORED);
}
