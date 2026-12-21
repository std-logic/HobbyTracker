#include "TripsFlowPoints.h"
#include "TripsFlowPoint.h"

#include <gui/base/widgets/BaseFlowItem.h>

Trips::FlowPoints::FlowPoints(QWidget* parent)
	: Base::FlowContainer{parent}
{
	connect(this, &FlowPoints::addWidgetRequest,
			this, [this]() { addPoint({}); });
}

void Trips::FlowPoints::setCountries(const std::set<QString>& list_of_countries)
{
	_list_of_countries = list_of_countries;
}

void Trips::FlowPoints::setCities(const DataList::CitiesByCountries& cities_by_countries)
{
	_cities_by_countries = cities_by_countries;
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
	// for (int i = 0; i < count(); ++i) {
	// 	auto edit = comboEditAt(i);
	// 	if (edit && !edit->currentText().isEmpty()) {
	// 		return true;
	// 	}
	// }
	return true;
}

QString Trips::FlowPoints::countryAtPoint(FlowPoint* flow_point) const
{
	// int index = indexOf(flow_point->parent());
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
	connect(flow_point, &FlowPoint::typeChanged, this, [flow_point,this](int type) {
		onTypeChanged(flow_point, static_cast<PointTypes>(type));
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
			flow_point->enableName(true);
			flow_point->enableAccommodation(true);
			// if (_cities_by_countries.contains())
			flow_point->setNames({});
		break;
		case PointTypes::Place:
			flow_point->enableName(true);
			flow_point->enableAccommodation(true);
			flow_point->setNames({});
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
