#pragma once

#include "../data/TripsDataList.h"

#include <gui/base/widgets/BaseFlowContainer.h>

#include <set>

namespace Trips
{

class FlowPoint;

class FlowPoints : public Base::FlowContainer
{
	Q_OBJECT
public:
	explicit FlowPoints(QWidget* parent = nullptr);
	virtual ~FlowPoints() = default;

	void setCountries(const std::set<QString>& list_of_countries);
	void setCities(const DataList::CitiesByCountries& cities_by_countries);
	void setValues(const Data::TripPoints& data_points);
	Data::TripPoints values() const;
	bool isValid() const;
	FlowPoint* pointAt(int index) const;
	QString countryAtPoint(FlowPoint* flow_point) const;

public slots:
	void addPoint(const Trips::Data::TripPoint& data_point);

private slots:
	void onTypeChanged(Trips::FlowPoint* flow_point, Trips::PointTypes type);

private:
	std::set<QString> _list_of_countries;
	DataList::CitiesByCountries _cities_by_countries;
};

} // namespace Trips
