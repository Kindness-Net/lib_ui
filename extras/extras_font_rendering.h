#pragma once

#include <QtGui/QFont>

#ifdef Q_OS_WIN
#include "base/options.h"

#include <optional>

namespace ExtrasUiSettings {

enum class FontRendering {
	Default,
	Grayscale,
	Unhinted,
	Vertical,
	Enhanced,
};

struct FontRenderingChoice {
	FontRendering mode;
	QStringView key;
};

inline constexpr FontRenderingChoice kFontRenderingChoices[] = {
	{ FontRendering::Default, u"default" },
	{ FontRendering::Grayscale, u"gray" },
	{ FontRendering::Unhinted, u"unhinted" },
	{ FontRendering::Vertical, u"vertical" },
	{ FontRendering::Enhanced, u"enhanced" },
};
inline constexpr auto kHanStrokeOpacity = 0.32;
inline constexpr char kOptionFontRendering[] = "font-rendering";
extern base::options::option<QString> OptionFontRendering;

[[nodiscard]] inline QString fontRenderingKey(FontRendering mode) {
	return kFontRenderingChoices[int(mode)].key.toString();
}

[[nodiscard]] inline std::optional<FontRendering> parseFontRendering(QStringView key) {
	for (const auto &choice : kFontRenderingChoices) {
		if (choice.key == key) {
			return choice.mode;
		}
	}
	return std::nullopt;
}

[[nodiscard]] inline FontRendering savedFontRendering() {
	return parseFontRendering(OptionFontRendering.value()).value_or(FontRendering::Default);
}

[[nodiscard]] inline std::optional<FontRendering> fontRenderingOverride() {
	static const auto mode = parseFontRendering(qEnvironmentVariable("ASTRAGRAM_FONT_RENDERING"));
	return mode;
}

// 平台插件和字体缓存共用启动快照，保存设置时不改变当前引擎。
[[nodiscard]] inline FontRendering fontRendering() {
	static const auto mode = fontRenderingOverride().value_or(savedFontRendering());
	return mode;
}

inline void applyFontRendering(QFont &font, FontRendering mode) {
	font.setStyleStrategy((mode == FontRendering::Default)
		? QFont::ForceOutline
		: QFont::StyleStrategy(QFont::ForceOutline | QFont::NoSubpixelAntialias));
	font.setHintingPreference((mode == FontRendering::Unhinted)
		? QFont::PreferNoHinting
		: (mode == FontRendering::Vertical || mode == FontRendering::Enhanced)
		? QFont::PreferVerticalHinting
		: QFont::PreferDefaultHinting);
}

} // namespace ExtrasUiSettings
#endif // Q_OS_WIN
