#pragma once

#include "../data/TripsData.h"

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
	Data::TripPoints values() const;
	bool isValid() const;
	FlowPoint* pointAt(int index) const;

public slots:
	void addPoint(const Trips::Data::TripPoint& data_point);

private slots:
	void onTypeChanged(int index, Trips::PointTypes type);

private:
	std::set<QString> _list_of_countries;
};

} // namespace Trips
