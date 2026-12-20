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

// void Base::FlowWithComboEdit::setValues(const QStringList& texts, bool add_one_if_empty)
// {
// 	for (const auto& text : texts) {
// 		addComboEdit(text);
// 	}
// 	if (texts.isEmpty() && add_one_if_empty) {
// 		addComboEdit(QString());
// 	}
// }

Trips::Data::TripPoints Trips::FlowPoints::values() const
{
	// QStringList texts;
	// for (int i = 0; i < count(); ++i) {
	// 	auto edit = comboEditAt(i);
	// 	if (edit && (!edit->currentText().isEmpty() || do_not_skip_empty)) {
	// 		texts.emplace_back(edit->currentText());
	// 	}
	// }
	// return texts;
	return {};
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

Trips::FlowPoint* Trips::FlowPoints::pointAt(int index) const
{
	return dynamic_cast<Trips::FlowPoint*>(widgetAt(index));
}

void Trips::FlowPoints::addPoint(const Trips::Data::TripPoint& data_point)
{
	auto item = new Base::FlowItem(this);
	auto flow_point = new FlowPoint(item);
	connect(flow_point, &FlowPoint::typeChanged, this, [item,this](PointTypes type) {
		int index = indexOf(item);
		if (index != -1) { onTypeChanged(index, type); }
	});
	item->addWidget(flow_point);
	addWidget(item);
}

void Trips::FlowPoints::onTypeChanged(int index, PointTypes type)
{
	auto point = pointAt(index);
	if (!point) { return; }

	if (type == PointTypes::Country) {
		point->setNames(_list_of_countries);
	}
}
