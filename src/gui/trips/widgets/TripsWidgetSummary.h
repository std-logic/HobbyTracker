#pragma once

#include "../common/TripsCommon.h"

#include <gui/base/widgets/BaseWidgetSummary.h>

class QLabel;

namespace Trips
{

class DataList;

class WidgetSummary : public Base::WidgetSummary
{
	Q_OBJECT
public:
	explicit WidgetSummary(QWidget* parent = nullptr);
	~WidgetSummary() = default;

	void update(const DataList& data_list);

private:
	void initWidgets();
	QString accommodationTooltip(uint32_t num,
			const std::array<uint32_t, num_of_accommodation_types>& num_by_types);

private:
	QLabel* _label_years = nullptr;
	QLabel* _label_countries_num = nullptr;
	QLabel* _label_cities_num = nullptr;
	QLabel* _label_accommodation_num = nullptr;
	QLabel* _label_trips_num = nullptr;
	QLabel* _label_total_time = nullptr;
};

} // namespace Trips
