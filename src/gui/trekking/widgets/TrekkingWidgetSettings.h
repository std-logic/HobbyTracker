#pragma once

#include "../data/TrekkingSettings.h"

#include <gui/base/widgets/BaseWidgetSettings.h>

namespace Base
{
class WidgetCsvSettings;
class WidgetFileEdit;
}

namespace Trekking
{

class WidgetSettings : public Base::WidgetSettings
{
	Q_OBJECT
public:
	explicit WidgetSettings(const Settings& settings, QWidget* parent = nullptr);
	~WidgetSettings() = default;

signals:
	void readCsvData(const Csv::Settings& csv_settings);
	void saveSettings(const Trekking::Settings& settings);

private:
	void initWidgets();

	void copySettingsToGui();
	void copyGuiToSettings();

private slots:
	void save() override;

private:
	Base::WidgetCsvSettings* _widget_csv_settings = nullptr;
	Base::WidgetFileEdit* _widget_photo_dir = nullptr;

	Settings _settings;
};

} // namespace Trekking
