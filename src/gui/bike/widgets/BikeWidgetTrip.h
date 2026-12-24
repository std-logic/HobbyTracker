#pragma once

#include "../data/BikeTripList.h"

#include <gui/base/widgets/BaseWidgetData.h>

class QLineEdit;

namespace Base
{
class FlowWithComboEdit;
class WidgetDateEdit;
class WidgetDurationEdit;
class WidgetFileEdit;
}

namespace Bike
{

class WidgetTrip : public Base::WidgetData
{
	Q_OBJECT
public:
	explicit WidgetTrip(size_t index, const TripList& list,
						const QString& photo_dir, QWidget* parent = nullptr);
	~WidgetTrip() = default;

signals:
	void saveData(size_t index, const Bike::Trip& data);

private:
	void initData();
	void initCommonParams();
	void initWidgets(const QString& photo_dir);

	void copyDataToGui();
	bool copyGuiToData();

private slots:
	void save() override;

private:
	Base::WidgetDateEdit* _edit_date_start = nullptr;
	Base::WidgetDateEdit* _edit_date_end = nullptr;
	Base::WidgetDurationEdit* _edit_time = nullptr;
	QLineEdit* _edit_dist = nullptr;
	Base::FlowWithComboEdit* _flow_countries = nullptr;
	Base::FlowWithComboEdit* _flow_places = nullptr;
	Base::WidgetFileEdit* _widget_photos = nullptr;

	TripList _data_list;
	Trip _data;
};

} // namespace Bike
