#include "TripsFlowPoints.h"
#include "TripsFlowPoint.h"

#include <gui/base/widgets/BaseFlowItem.h>

Trips::FlowPoints::FlowPoints(QWidget* parent)
	: Base::FlowContainer{parent}
{
	connect(this, &FlowPoints::addWidgetRequest, this, [this]() {
		Data::TripPoint data_point;
		if (isEmpty()) {
			data_point.type = PointTypes::Country;
		} else if (count() >= 2) {
			// after NY we clone previous place with it last accomodation
			auto prev_point = pointAt(count()-1);
			if (prev_point->type() == PointTypes::NewYear) {
				auto pre_NY_point = pointAt(count()-2);
				auto pre_NY_type = pre_NY_point->type();
				if ((pre_NY_type == PointTypes::City) ||
					(pre_NY_type == PointTypes::Place)) {
					data_point.type = pre_NY_type;
					data_point.name = pre_NY_point->name();
					data_point.accommodation_list = pre_NY_point->lastAccommodation();
				}
			}
		}
		addPoint(data_point);
	});
	connect(this, &FlowPoints::widgetDeleted,
			this, &FlowPoints::onWidgetDeleted);
	connect(this, &FlowPoints::widgetMoved,
			this, &FlowPoints::onWidgetMoved);
}

void Trips::FlowPoints::setCountries(const DataList::ListOfStrings& list_of_countries)
{
	_list_of_countries = list_of_countries;
}

void Trips::FlowPoints::setCities(const DataList::CitiesByCountries& cities_by_countries)
{
	_cities_by_countries = cities_by_countries;
}

void Trips::FlowPoints::setPlaces(const DataList::PlacesByCountries& places_by_countries)
{
	_places_by_countries = places_by_countries;
}

void Trips::FlowPoints::setValues(const Data::TripPoints& data_points)
{
	for (const auto& data_point : data_points) {
		addPoint(data_point);
	}
	if (data_points.empty()) {
		Data::TripPoint data_point;
		data_point.type = PointTypes::Country;
		addPoint(data_point);
	}
}

Trips::Data::TripPoints Trips::FlowPoints::values() const
{
	Data::TripPoints data_points;
	for (int i = 0; i < count(); ++i) {
		auto flow_point = pointAt(i);
		if (flow_point) { data_points.push_back(flow_point->value()); }
	}
	return data_points;
}

bool Trips::FlowPoints::isValid() const
{
	if (isEmpty()) { return false; }
	for (int i = 0; i < count(); ++i) {
		auto flow_point = pointAt(i);
		if ((i == 0) && (flow_point->type() != PointTypes::Country)) {
			return false;
		}
		if ((flow_point->type() < PointTypes::NewYear) && flow_point->name().isEmpty()) {
			return false;
		}
	}
	return true;
}

Trips::FlowPoint* Trips::FlowPoints::pointAt(int index) const
{
	return dynamic_cast<Trips::FlowPoint*>(widgetAt(index));
}

void Trips::FlowPoints::addPoint(const Trips::Data::TripPoint& data_point)
{
	auto item = new Base::FlowItem(this);
	auto flow_point = new FlowPoint(item);
	onTypeChanged(flow_point, data_point.type);
	flow_point->setValue(data_point);
	connect(flow_point, &FlowPoint::typeChanged,
			this, [flow_point,this](int type) {
		onTypeChanged(flow_point, static_cast<PointTypes>(type));
	});
	connect(flow_point, &FlowPoint::countryChanged,
			this, [flow_point,this](const QString& country) {
		onCountryChanged(flow_point, country);
	});
	item->addWidget(flow_point);
	addWidget(item);
}

void Trips::FlowPoints::onTypeChanged(Trips::FlowPoint* flow_point, PointTypes type)
{
	switch (type) {
		case PointTypes::Country:
			flow_point->enableName(true);
			flow_point->enableAccommodation(false);
			flow_point->setNames(_list_of_countries);
		break;
		case PointTypes::City:
		{
			flow_point->enableName(true);
			flow_point->enableAccommodation(true);
			auto country = countryAtPoint(flow_point);
			if (!country.isEmpty() && _cities_by_countries.contains(country)) {
				flow_point->updateNames(_cities_by_countries[country]);
			} else {
				flow_point->clearNames();
			}
		}
		break;
		case PointTypes::Place:
		{
			flow_point->enableName(true);
			flow_point->enableAccommodation(true);
			auto country = countryAtPoint(flow_point);
			if (!country.isEmpty() && _places_by_countries.contains(country)) {
				flow_point->updateNames(_places_by_countries[country]);
			} else {
				flow_point->clearNames();
			}
		}
		break;
		case PointTypes::NewYear:
			flow_point->enableName(false);
			flow_point->enableAccommodation(false);
		break;
		default:
			flow_point->enableName(false);
			flow_point->enableAccommodation(false);
		break;
	}
}

void Trips::FlowPoints::onCountryChanged(FlowPoint* country_flow_point, const QString& country)
{
	int index = indexOf(country_flow_point->parentWidget());
	if ((index < 0) || (index == (count() - 1))) { return; }

	std::set<QString> cities;
	if (!country.isEmpty() && _cities_by_countries.contains(country)) {
		cities = _cities_by_countries[country];
	}
	std::set<QString> places;
	if (!country.isEmpty() && _places_by_countries.contains(country)) {
		places = _places_by_countries[country];
	}

	// change cities and places names from the next point ...
	for (int i = index + 1; i < count(); ++i) {
		auto flow_point = pointAt(i);
		switch (flow_point->type()) {
			case PointTypes::Country:
				return; // ... till the next country
			case PointTypes::City:
				flow_point->updateNames(cities);
			break;
			case PointTypes::Place:
				flow_point->updateNames(places);
			break;
			default: break;
		}
	}
}

void Trips::FlowPoints::onWidgetDeleted(int /*index*/)
{
	updateNamesEverywhere();
}

void Trips::FlowPoints::onWidgetMoved(int /*from*/, int /*to*/)
{
	updateNamesEverywhere();
}

QString Trips::FlowPoints::countryAtPoint(FlowPoint* flow_point) const
{
	int index = indexOf(flow_point->parentWidget());
	if (index < 0) { index = count() - 1; }
	while (index >= 0) {
		auto flow_point = pointAt(index);
		if (flow_point->type() == PointTypes::Country) {
			return flow_point->name();
		}
		--index;
	}
	return QString();
}

void Trips::FlowPoints::updateNamesEverywhere()
{
	std::set<QString> cities, places;
	for (int i = 0; i < count(); ++i) {
		auto flow_point = pointAt(i);
		switch (flow_point->type()) {
			case PointTypes::Country:
			{
				auto country = flow_point->name();
				if (!country.isEmpty() && _cities_by_countries.contains(country)) {
					cities = _cities_by_countries[country];
				} else {
					cities.clear();
				}
				if (!country.isEmpty() && _places_by_countries.contains(country)) {
					places = _places_by_countries[country];
				} else {
					places.clear();
				}
			}
			break;
			case PointTypes::City:
				flow_point->updateNames(cities);
			break;
			case PointTypes::Place:
				flow_point->updateNames(places);
			break;
			default: break;
		}
	}
}
