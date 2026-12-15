#pragma once

#include <QtCore/QByteArray>

#ifdef Q_OS_WIN
namespace ExtrasUiSettings {

enum class FontRendering {
	Default,
	Grayscale,
	Unhinted,
	Vertical,
	Enhanced,
};

// 平台插件和字体缓存必须共用启动时选定的渲染方式。
[[nodiscard]] inline FontRendering fontRendering() {
	static const auto mode = [] {
		const auto value = qgetenv("ASTRAGRAM_FONT_RENDERING");
		if (value == "gray") {
			return FontRendering::Grayscale;
		} else if (value == "unhinted") {
			return FontRendering::Unhinted;
		} else if (value == "vertical") {
			return FontRendering::Vertical;
		}
		return (value == "enhanced")
			? FontRendering::Enhanced
			: FontRendering::Default;
	}();
	return mode;
}

} // namespace ExtrasUiSettings
#endif // Q_OS_WIN
