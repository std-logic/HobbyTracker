#pragma once

#include <gui/base/widgets/BaseWidgetChart.h>

namespace Trips
{

class DataList;

class WidgetChart : public Base::WidgetChart
{
	Q_OBJECT
public:
	explicit WidgetChart(QWidget* parent = nullptr);
	~WidgetChart() = default;

	void update(const DataList& data_list);

signals:

private:
	void showByYears(const DataList& data_list);
	void showByTime(const DataList& data_list);
	void showByDuration(const DataList& data_list);
	void showByRegions(const DataList& data_list);
	void showByCountries(const DataList& data_list);
	void showByCities(const DataList& data_list);
	void showByCitiesNum(const DataList& data_list);
	void showByTags(const DataList& data_list);
};

} // namespace Trips
