#pragma once

#include "../common/TripsCommon.h"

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

	void setNames(const std::set<QString>& names);

signals:
	void typeChanged(Trips::PointTypes type);

private:
	void initWidgets();

private slots:
	void onTypeChanged(int type);

private:
	QHBoxLayout* _layout_main = nullptr;
	Base::ComboBox* _combo_type = nullptr;
	Base::ComboEdit* _combo_name = nullptr;
	QLineEdit* _edit_accommodation = nullptr;
};

} // namespace Trips
