#include "TripsFlowPoint.h"
#include "../data/TripsData.h"

#include <gui/base/widgets/BaseComboBox.h>
#include <gui/base/widgets/BaseComboEdit.h>

#include <common/Global.h>

#include <QHBoxLayout>
#include <QLineEdit>

#include <set>

Trips::FlowPoint::FlowPoint(QWidget* parent)
	: QWidget{parent}
{
	initWidgets();
}

void Trips::FlowPoint::setNames(const std::set<QString>& names)
{
	_combo_name->setList(names);
}

void Trips::FlowPoint::initWidgets()
{
	_layout_main = new QHBoxLayout(this);
	_layout_main->setContentsMargins(0, 0, 0, 0);
	_layout_main->setSpacing(Global::Sizes::default_spacing);

	_combo_type = new Base::ComboBox(this);
	for (size_t i = 0; i < num_of_point_types; ++i) {
		_combo_type->addItem(Data::pointName(static_cast<PointTypes>(i)), i);
	}
	_combo_type->setCurrentIndex(-1);
	connect(_combo_type, &Base::ComboBox::currentDataChanged,
			this, &FlowPoint::onTypeChanged);
	_layout_main->addWidget(_combo_type, 25);

	_combo_name = new Base::ComboEdit(this);
	_layout_main->addWidget(_combo_name, 50);

	_edit_accommodation = new QLineEdit(this);
	_layout_main->addWidget(_edit_accommodation, 25);
}

void Trips::FlowPoint::onTypeChanged(int type)
{
	emit typeChanged(static_cast<PointTypes>(type));
}
