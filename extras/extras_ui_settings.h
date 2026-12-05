// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

namespace ExtrasUiSettings {

inline constexpr int kMaxAvatarCorners = 23;

enum class IconPack {
	Default = 0,
	Solar = 1,
	Remix = 2,
};

// 样式初始化前读取一次，切换后在下次启动应用。
void setIconPack(IconPack value);
[[nodiscard]] IconPack iconPack();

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
