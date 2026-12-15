// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "extras_ui_settings.h"

#include "extras_font_rendering.h"
#include "ui/style/style_core_scale.h"

#include <utility>

namespace ExtrasUiSettings {

#ifdef Q_OS_WIN
base::options::option<QString> OptionFontRendering({
	.id = kOptionFontRendering,
	.name = "Font rendering",
	.defaultValue = QStringLiteral("default"),
	.scope = base::options::windows,
	.restartRequired = true,
});
#endif // Q_OS_WIN

QString monoFont;
int messageFontSize = kDefaultMessageFontSize;
double wideMultiplier = 1.0;
bool materialSwitches;
int avatarCorners = kMaxAvatarCorners;
QString (*dialogTitleResolver)() = nullptr;

void setMessageFontSize(int size) {
	messageFontSize = size;
}

int getMessageFontSize(int baseSize, int scale) {
	return style::ConvertScale(
		baseSize + messageFontSize - kDefaultMessageFontSize,
		scale);
}

void setMonoFont(QString newFont) {
	monoFont = std::move(newFont);
}

QString getMonoFont() {
	return monoFont;
}

void setWideMultiplier(double val) {
	wideMultiplier = val;
}

bool isWideMultiplied() {
	return abs(wideMultiplier - 1.0) > 0.01;
}

int getWideMultiplied(int width, double mult) {
	if (!isWideMultiplied()) {
		return width;
	}
	const auto res = width * (wideMultiplier * mult);
	return std::max(width, static_cast<int>(std::round(res)));
}

void setMaterialSwitches(bool val) {
	materialSwitches = val;
}

bool isMaterialSwitches() {
	return materialSwitches;
}

void setAvatarCorners(int val) {
	avatarCorners = val;
}

int getAvatarCorners() {
	return avatarCorners;
}

void setDialogTitle(QString (*resolver)()) {
	dialogTitleResolver = resolver;
}

QString dialogTitle() {
	return dialogTitleResolver ? dialogTitleResolver() : QString();
}

}
