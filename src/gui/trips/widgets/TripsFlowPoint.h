#pragma once

#include "../data/TripsData.h"

#include <QWidget>

class QHBoxLayout;
class QLineEdit;

namespace Base
{
class ComboBox;
class ComboEdit;
}

namespace Trips
{

class FlowPoint : public QWidget
{
	Q_OBJECT
public:
	explicit FlowPoint(QWidget* parent = nullptr);

	void enableName(bool enabled);
	void enableAccommodation(bool enabled);

	void setNames(const std::set<QString>& names);
	void setValue(const Data::TripPoint& point);

	Data::TripPoint value() const;

signals:
	void typeChanged(int type);

private:
	void initWidgets();

private:
	QHBoxLayout* _layout_main = nullptr;
	Base::ComboBox* _combo_type = nullptr;
	Base::ComboEdit* _combo_name = nullptr;
	QLineEdit* _edit_accommodation = nullptr;
};

} // namespace Trips
