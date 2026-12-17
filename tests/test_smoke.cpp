#include <gtest/gtest.h>

#include <string>

#include "vpipe/decoder.hpp"
#include "vpipe/vpipe.h"

TEST(CApi, ReportsVersion) {
    const char* version = vpipe_version();
    ASSERT_NE(version, nullptr);
    EXPECT_FALSE(std::string(version).empty());
}

TEST(CApi, CreatesAndDestroysPipeline) {
    vpipe_pipeline* pipeline = nullptr;
    ASSERT_EQ(vpipe_create(nullptr, &pipeline), VPIPE_OK);
    ASSERT_NE(pipeline, nullptr);
    vpipe_destroy(pipeline);
}

TEST(CApi, RejectsNullArguments) {
    EXPECT_EQ(vpipe_create(nullptr, nullptr), VPIPE_ERR_INVALID_ARGUMENT);
    EXPECT_EQ(vpipe_start(nullptr), VPIPE_ERR_INVALID_ARGUMENT);
    EXPECT_EQ(vpipe_get_stats(nullptr, nullptr), VPIPE_ERR_INVALID_ARGUMENT);
}

TEST(Decoder, ReportsErrorForMissingInput) {
    vpipe::Decoder decoder("definitely-missing-file.mp4", 0);
    std::string error;
    EXPECT_FALSE(decoder.open(&error));
    EXPECT_FALSE(error.empty());
    EXPECT_FALSE(decoder.is_open());
}
