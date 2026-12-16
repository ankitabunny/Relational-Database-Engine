#include <gtest/gtest.h>
#include "db/catalog/schema_serde.hpp"
using namespace db;

static Schema Sample() {
  return Schema({{"id", TypeId::Integer, 0, false, true},
                 {"name", TypeId::Varchar, 64, true, false},
                 {"score", TypeId::Double}});
}

TEST(SchemaSerdeTest, RoundTrip) {
  ByteWriter w; WriteSchema(w, Sample());
  ByteReader r(w.Bytes().data(), w.Bytes().size());
  auto s = ReadSchema(r);
  ASSERT_TRUE(s);
  ASSERT_EQ(s->ColumnCount(), 3u);
  EXPECT_EQ(s->GetColumn(1).name, "name");
  EXPECT_EQ(s->GetColumn(1).max_length, 64u);
  EXPECT_TRUE(s->GetColumn(1).not_null);
  EXPECT_TRUE(s->GetColumn(0).primary_key);
  EXPECT_EQ(r.Remaining(), 0u);
}

TEST(SchemaSerdeTest, EveryTruncationIsRejected) {
  ByteWriter w; WriteSchema(w, Sample());
  for (size_t len = 0; len < w.Bytes().size(); ++len) {
    ByteReader r(w.Bytes().data(), len);
    EXPECT_FALSE(ReadSchema(r)) << "len=" << len;
  }
}

TEST(SchemaSerdeTest, RejectsBadTypeAndFlags) {
  ByteWriter w; w.PutU32(1); w.PutString("a"); w.PutU8(99); w.PutU32(0); w.PutU8(0);
  ByteReader r(w.Bytes().data(), w.Bytes().size());
  EXPECT_FALSE(ReadSchema(r));
}
