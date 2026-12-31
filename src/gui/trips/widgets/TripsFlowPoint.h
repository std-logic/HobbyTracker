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
	void updateNames(const std::set<QString>& names);
	void clearNames();
	void setValue(const Data::TripPoint& point);

	Data::TripPoint value() const;
	PointTypes type() const;
	QString name() const;
	Data::AccommodationList accommodationList() const;
	Data::AccommodationList lastAccommodation() const;

signals:
	void typeChanged(int type);
	void countryChanged(const QString& country);

private:
	void initWidgets();

private slots:
	void onTypeIndexChanged(int index);

private:
	QHBoxLayout* _layout_main = nullptr;
	Base::ComboBox* _combo_type = nullptr;
	Base::ComboEdit* _combo_name = nullptr;
	QLineEdit* _edit_accommodation = nullptr;
};

} // namespace Trips
