#pragma once

#include "../data/TripsDataList.h"

#include <gui/base/widgets/BaseFlowContainer.h>

namespace Trips
{

class FlowPoint;

class FlowPoints : public Base::FlowContainer
{
	Q_OBJECT
public:
	explicit FlowPoints(QWidget* parent = nullptr);
	virtual ~FlowPoints() = default;

	void setCountries(const DataList::ListOfStrings& list_of_countries);
	void setCities(const DataList::CitiesByCountries& cities_by_countries);
	void setPlaces(const DataList::PlacesByCountries& places_by_countries);
	void setValues(const Data::TripPoints& data_points);

	Data::TripPoints values() const;
	bool isValid() const;
	FlowPoint* pointAt(int index) const;

private slots:
	void addPoint(const Trips::Data::TripPoint& data_point);
	void onTypeChanged(Trips::FlowPoint* flow_point, Trips::PointTypes type);
	void onCountryChanged(Trips::FlowPoint* country_flow_point, const QString& country);
	void onWidgetDeleted(int index);
	void onWidgetMoved(int from, int to);

private:
	QString countryAtPoint(FlowPoint* flow_point) const;
	void updateNamesEverywhere();

private:
	DataList::ListOfStrings _list_of_countries;
	DataList::CitiesByCountries _cities_by_countries;
	DataList::PlacesByCountries _places_by_countries;
};

} // namespace Trips
