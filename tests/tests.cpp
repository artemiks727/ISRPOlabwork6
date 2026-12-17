#include <gtest/gtest.h>

#include "lib/bmp.hpp"
#include "lib/watermark.hpp"

static void ExpectPixel(Bmp& image, uint32_t x, uint32_t y, int r, int g, int b) {
    const uint8_t* p = image.at(x, y);
    EXPECT_EQ(p[0], r);
    EXPECT_EQ(p[1], g);
    EXPECT_EQ(p[2], b);
}

TEST(Watermark, BlendsColors) {
    Bmp base(2, 2, 0, 200, 0);
    Bmp mark(2, 2, 200, 0, 0);
    ASSERT_TRUE(ApplyWatermark(base, mark, 0.5));
    ExpectPixel(base, 0, 0, 100, 100, 0);
}

TEST(Watermark, SmallMarkChangesOnlyCenter) {
    Bmp base(3, 3, 0, 0, 0);
    Bmp mark(1, 1, 100, 100, 100);
    ASSERT_TRUE(ApplyWatermark(base, mark, 0.5));
    ExpectPixel(base, 1, 1, 50, 50, 50);
    ExpectPixel(base, 0, 0, 0, 0, 0);
}

TEST(Watermark, RejectsBadInput) {
    Bmp empty;
    Bmp image(2, 2);
    EXPECT_FALSE(ApplyWatermark(empty, image));
    EXPECT_FALSE(ApplyWatermark(image, image, 1.5));
}

TEST(BmpFile, MissingFile) {
    Bmp image;
    EXPECT_FALSE(image.load("no_such_file.bmp"));
}

TEST(BmpFile, SaveAndLoadWithPadding) {
    Bmp source(3, 2, 10, 20, 30);
    Bmp loaded;
    ASSERT_TRUE(source.save("roundtrip.bmp"));
    ASSERT_TRUE(loaded.load("roundtrip.bmp"));
    EXPECT_EQ(loaded.width(), 3u);
    EXPECT_EQ(loaded.height(), 2u);
    EXPECT_EQ(loaded.pixels(), source.pixels());
}
