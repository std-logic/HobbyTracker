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

void Trips::FlowPoint::enableName(bool enabled)
{
	if (!enabled) { _combo_name->clear(); _combo_name->clearEditText(); }
	_combo_name->setEnabled(enabled);
}

void Trips::FlowPoint::enableAccommodation(bool enabled)
{
	if (!enabled) { _edit_accommodation->clear(); }
	_edit_accommodation->setEnabled(enabled);
}

void Trips::FlowPoint::setNames(const std::set<QString>& names)
{
	_combo_name->setList(names);
}

void Trips::FlowPoint::updateNames(const std::set<QString>& names)
{
	_combo_name->updateList(names);
}

void Trips::FlowPoint::clearNames()
{
	_combo_name->updateList({});
}

void Trips::FlowPoint::setValue(const Data::TripPoint& point)
{
	_combo_type->setCurrentText(Data::pointName(point.type));
	_combo_name->setCurrentText(point.name);
	_edit_accommodation->setText(Data::accommodationToShortNamesString(point.accommodation_list));
}

Trips::Data::TripPoint Trips::FlowPoint::value() const
{
	Data::TripPoint point;
	point.type = type();
	point.name = name();
	point.accommodation_list = accommodationList();
	return point;
}

Trips::PointTypes Trips::FlowPoint::type() const
{
	return static_cast<PointTypes>(_combo_type->currentData().toInt());
}

QString Trips::FlowPoint::name() const
{
	return _combo_name->currentText();
}

Trips::Data::AccommodationList Trips::FlowPoint::accommodationList() const
{
	return Data::accommodationFromShortNamesString(_edit_accommodation->text());
}

Trips::Data::AccommodationList Trips::FlowPoint::lastAccommodation() const
{
	return Data::accommodationFromShortNamesString(
			_edit_accommodation->text().section(QChar('+'), -1));
}

void Trips::FlowPoint::initWidgets()
{
	_layout_main = new QHBoxLayout(this);
	_layout_main->setContentsMargins(0, 0, 0, 0);
	_layout_main->setSpacing(Global::Sizes::default_spacing);

	_combo_type = new Base::ComboBox(this);
	_combo_type->addItem(Data::pointName(PointTypes::Country),
						 static_cast<int>(PointTypes::Country));
	_combo_type->setItemData(0, QColor(0, 150, 0), Qt::ForegroundRole);
	_combo_type->addItem(Data::pointName(PointTypes::City),
						 static_cast<int>(PointTypes::City));
	_combo_type->setItemData(1, QColor(0, 0, 180), Qt::ForegroundRole);
	_combo_type->addItem(Data::pointName(PointTypes::Place),
						 static_cast<int>(PointTypes::Place));
	_combo_type->setItemData(2, QColor(180, 0, 0), Qt::ForegroundRole);
	_combo_type->addItem(Data::pointName(PointTypes::NewYear),
						 static_cast<int>(PointTypes::NewYear));
	_combo_type->setItemData(3, QColor(150, 0, 150), Qt::ForegroundRole);
	_combo_type->setCurrentIndex(-1);
	connect(_combo_type, &Base::ComboBox::currentDataChanged,
			this, &FlowPoint::typeChanged);
	connect(_combo_type, &Base::ComboBox::currentIndexChanged,
			this, &FlowPoint::onTypeIndexChanged);
	_layout_main->addWidget(_combo_type, 25);

	_combo_name = new Base::ComboEdit(this);
	_combo_name->lineEdit()->setPlaceholderText(tr("Название"));
	connect(_combo_name, &Base::ComboEdit::currentTextChanged,
			this, [this](const QString& text) {
		if (type() == PointTypes::Country) {
			emit countryChanged(text);
		}
	});
	_layout_main->addWidget(_combo_name, 55);

	_edit_accommodation = new QLineEdit(this);
	_edit_accommodation->setPlaceholderText(tr("Жильё"));
	QString accommodation_tooltip;
	accommodation_tooltip += tr("Список жилья, разделённый знаками '+'");
	accommodation_tooltip += "<br>";
	accommodation_tooltip += Helper::htmlTableStart();
	for (size_t i = 0; i < num_of_accommodation_types; ++i) {
		accommodation_tooltip += Helper::htmlTableRow(
			Data::accommodationShortName(static_cast<AccommodationTypes>(i)),
			Data::accommodationFullSingularName(static_cast<AccommodationTypes>(i)),
			20
		);
	}
	accommodation_tooltip += Helper::htmlTableEnd();
	_edit_accommodation->setToolTip(accommodation_tooltip);
	_edit_accommodation->setToolTipDuration(1000000);
	_layout_main->addWidget(_edit_accommodation, 20);
}

void Trips::FlowPoint::onTypeIndexChanged(int index)
{
	if (index >= 0) {
		QVariant bg = _combo_type->itemData(index, Qt::ForegroundRole);
		QString style = QStringLiteral("QComboBox{");
		if (bg.canConvert<QColor>()) {
			style += QStringLiteral("color:%1;").arg(bg.value<QColor>().name());
		}
		style += QStringLiteral("}");
		_combo_type->setStyleSheet(style);
	} else {
		_combo_type->setStyleSheet("");
	}
}
