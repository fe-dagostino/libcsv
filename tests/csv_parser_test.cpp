#include "csv_reader.h"
#include "csv_dev_file.h"

#include <gtest/gtest.h>
#include <memory>
#include <string_view>

TEST(CsvParser, KeepsColorFieldWhenCommentsAreEnabled)
{
  using options = csv::csv_dev_file_options;
  auto input = std::make_unique<options>("palette.csv", options::openmode::read);
  auto device = std::make_unique<csv::csv_dev_file>(std::move(input));
  csv::csv_reader reader("palette", std::move(device), nullptr);
  reader.allow_comments(true);

  csv::csv_row row;
  ASSERT_TRUE(reader.read(row));
  ASSERT_EQ(reader.get_header().size(), 2u);
  ASSERT_EQ(row.size(), 2u);
  EXPECT_EQ(static_cast<std::string_view>(row[0].data()), "red");
  EXPECT_EQ(static_cast<std::string_view>(row[1].data()), "#ff0000");

  ASSERT_TRUE(reader.read(row));
  ASSERT_EQ(row.size(), 2u);
  EXPECT_EQ(static_cast<std::string_view>(row[0].data()), "blue");
  EXPECT_EQ(static_cast<std::string_view>(row[1].data()), "navy");
  EXPECT_FALSE(reader.read(row));
  EXPECT_EQ(reader.get_rows(), 2u);
}
