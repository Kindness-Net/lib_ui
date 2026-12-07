// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

namespace ExtrasUiSettings {

inline constexpr int kMaxAvatarCorners = 23;
inline constexpr int kMinMessageFontSize = 11;
inline constexpr int kDefaultMessageFontSize = 13;
inline constexpr int kMaxMessageFontSize = 24;

void setMessageFontSize(int size);
[[nodiscard]] int getMessageFontSize(int baseSize, int scale);

void setMonoFont(QString newFont);
QString getMonoFont();

void setWideMultiplier(double val);

bool isWideMultiplied();
int getWideMultiplied(int width, double mult);

void setMaterialSwitches(bool val);
bool isMaterialSwitches();

void setAvatarCorners(int val);
int getAvatarCorners();

void setDialogTitle(QString (*resolver)());
[[nodiscard]] QString dialogTitle();

}
