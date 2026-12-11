#include "core/mines_counter.hpp"

#include <format>

mswpr::mines_counter::mines_counter(size_t counter) : d_counter(static_cast<int>(counter))
{
}

int mswpr::mines_counter::get_value() const
{
  return d_counter;
}

void mswpr::mines_counter::reset(size_t counter)
{
  d_counter = static_cast<int>(counter);
}

mswpr::mines_counter& mswpr::mines_counter::operator++()
{
  ++d_counter;
  return *this;
}

mswpr::mines_counter& mswpr::mines_counter::operator--()
{
  --d_counter;
  return *this;
}

std::array<char, 3> mswpr::mines_counter::value_to_str() const
{
  std::array<char, 3> str = { '0', '0', '0' };

  if (d_counter > 999)
    return str;

  std::format_to_n(str.begin(), str.size(), "{:03}", d_counter);
  return str;
}
