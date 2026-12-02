#include "BaseButtonSettings.h"

Base::ButtonSettings::ButtonSettings(QWidget* parent)
	: QPushButton{QIcon(":/icons/icons/settings.png"), QStringLiteral(""), parent}
{
}
