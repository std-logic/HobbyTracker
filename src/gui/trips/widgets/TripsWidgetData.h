#pragma once

#include "../data/TripsDataList.h"

#include <gui/base/widgets/BaseWidgetData.h>

class QLineEdit;

namespace Base
{
class FlowWithComboEdit;
class WidgetDateEdit;
class WidgetDurationEdit;
class WidgetFileEdit;
}

namespace Trips
{

class FlowPoints;

class WidgetData : public Base::WidgetData
{
	Q_OBJECT
public:
	explicit WidgetData(size_t index, const DataList& data_list, QWidget* parent = nullptr);
	~WidgetData() = default;

	void setPhotoDir(const QString& photo_dir);

signals:
	void saveData(size_t index, const Trips::Data& data);

private:
	void initData();
	void initCommonParams();
	void initWidgets();

	void copyDataToGui();
	bool copyGuiToData();

private slots:
	void save() override;

private:
	Base::WidgetDateEdit* _edit_date_start = nullptr;
	Base::WidgetDateEdit* _edit_date_end = nullptr;
	Base::WidgetDurationEdit* _edit_time = nullptr;
	Base::FlowWithComboEdit* _flow_tags = nullptr;
	FlowPoints* _flow_points = nullptr;
	Base::WidgetFileEdit* _widget_photos = nullptr;

	DataList _data_list;
	Data _data;
};

} // namespace Trips
