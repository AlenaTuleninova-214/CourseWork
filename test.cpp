#include "pch.h"
#include "../ProcessTimer/ProcessTimer.h"
#include "../ProcessTimer/ProcessTimer.cpp"
TEST(HelpersTest, GetFileName_WindowsPath) {
    ProcessTimer a;
    EXPECT_EQ(a.getFileName("C:\\Windows\\System32\\notepad.exe"), "notepad.exe");
}
TEST(HelpersTest, GetFileName_JustName) {
    ProcessTimer a;
    EXPECT_EQ(a.getFileName("app.exe"), "app.exe");
}
TEST(HelpersTest, ToLower_MixedCase) {
    ProcessTimer a;
    EXPECT_EQ(a.toLower("NoTePaD.ExE"), "notepad.exe");
}
TEST(HelpersTest, FormatHMS_Simple) {
    ProcessTimer a;
    EXPECT_EQ(a.HMS(0.0), "0 ч. 0 мин. 0 с.");
    EXPECT_EQ(a.HMS(59.4), "0 ч. 0 мин. 59 с.");
}
TEST(HelpersTest, FormatHMS_Rounding) {
    ProcessTimer a;
    EXPECT_EQ(a.HMS(59.6), "0 ч. 1 мин. 0 с.");
    EXPECT_EQ(a.HMS(125.3), "0 ч. 2 мин. 5 с.");
}