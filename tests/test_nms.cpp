// Specification for vpipe::iou and vpipe::nms.
// Remove the DISABLED_ prefixes once they are implemented (core/src/nms.cpp).

#include <gtest/gtest.h>

#include <vector>

#include "vpipe/nms.hpp"

using vpipe::Box;
using vpipe::Detection;

TEST(Nms, DISABLED_IouOfIdenticalBoxesIsOne) {
    const Box box{0.f, 0.f, 10.f, 10.f};
    EXPECT_FLOAT_EQ(vpipe::iou(box, box), 1.f);
}

TEST(Nms, DISABLED_IouOfDisjointBoxesIsZero) {
    EXPECT_FLOAT_EQ(vpipe::iou(Box{0.f, 0.f, 10.f, 10.f}, Box{20.f, 20.f, 30.f, 30.f}), 0.f);
}

TEST(Nms, DISABLED_IouOfHalfOverlap) {
    // Intersection 50, union 150.
    EXPECT_NEAR(vpipe::iou(Box{0.f, 0.f, 10.f, 10.f}, Box{5.f, 0.f, 15.f, 10.f}), 1.f / 3.f, 1e-5f);
}

TEST(Nms, DISABLED_SuppressesOverlappingBoxesOfSameClass) {
    const std::vector<Detection> input{
        {Box{1.f, 1.f, 11.f, 11.f}, 0.8f, 0},
        {Box{0.f, 0.f, 10.f, 10.f}, 0.9f, 0},
        {Box{50.f, 50.f, 60.f, 60.f}, 0.7f, 0},
    };
    const auto kept = vpipe::nms(input, 0.5f);
    ASSERT_EQ(kept.size(), 2u);
    EXPECT_FLOAT_EQ(kept[0].score, 0.9f);
    EXPECT_FLOAT_EQ(kept[1].score, 0.7f);
}

TEST(Nms, DISABLED_KeepsOverlappingBoxesOfDifferentClasses) {
    const std::vector<Detection> input{
        {Box{0.f, 0.f, 10.f, 10.f}, 0.9f, 0},
        {Box{0.f, 0.f, 10.f, 10.f}, 0.8f, 1},
    };
    EXPECT_EQ(vpipe::nms(input, 0.5f).size(), 2u);
}
