#include "TripsWidgetData.h"
#include "TripsFlowPoints.h"

#include <gui/base/widgets/BaseFlowWithComboEdit.h>
#include <gui/base/widgets/BaseWidgetDateEdit.h>
#include <gui/base/widgets/BaseWidgetDurationEdit.h>
#include <gui/base/widgets/BaseWidgetFileEdit.h>

#include <QLineEdit>
#include <QValidator>

Trips::WidgetData::WidgetData(size_t index, const DataList& data_list, QWidget* parent)
	: Base::WidgetData{index, data_list.size(), parent}
	, _data_list{data_list}
{
	initData();
	initCommonParams();
	initWidgets();
	copyDataToGui();
}

void Trips::WidgetData::setPhotoDir(const QString& photo_dir)
{
	_widget_photos->setStartDir(photo_dir);
}

void Trips::WidgetData::initData()
{
	if (_mode_edit_data) { _data = _data_list[_index]; }
}

void Trips::WidgetData::initCommonParams()
{
	setWindowTitle(_mode_edit_data ?
			tr("Редактирование путешествия") :
			tr("Добавление нового путешествия"));
	setMinimumWidth(900);
}

void Trips::WidgetData::initWidgets()
{
	add(tr("Старт:"), _edit_date_start);

	add(tr("Финиш:"), _edit_date_end);

	add(tr("Дней:"), _edit_time);
	_edit_time->setDateEdits(_edit_date_start, _edit_date_end);
	_edit_time->setMode(Base::WidgetDurationEdit::Mode::Days);

	add(tr("Теги:"), _flow_tags);
	_flow_tags->setFixedItemWidth(260);

	addLine();

	add(tr("Маршрут:"), _flow_points);
	_flow_points->setFixedItemWidth(393);

	add(tr("Фото:"), _widget_photos);
	_widget_photos->setMode(Base::WidgetFileEdit::ChooseMode::File);
}

void Trips::WidgetData::copyDataToGui()
{
	if (_mode_edit_data) {
		_edit_date_start->setText(_data.dateStart());

		_edit_date_end->setText(_data.dateEnd());

		if (_data.time() != 0) {
			_edit_time->setValue(_data.time());
		}

		_widget_photos->setText(_data.photoLink());
	}

	_flow_tags->setList(_data_list.listOfTags());
	_flow_tags->setValues(_data.tags());

	_flow_points->setCountries(_data_list.listOfCountries());
	_flow_points->setCities(_data_list.citiesByCountries());
	_flow_points->setPlaces(_data_list.placesByCountries());
	_flow_points->setValues(_data.points());
}

bool Trips::WidgetData::copyGuiToData()
{
	if (!_edit_date_start->isValid()) {
		emit showMessage(tr("Не введена дата старта!"));
		return false;
	}
	_data.setDateStart(_edit_date_start->text());

	_data.setDateEnd(_edit_date_end->text());

	if (_data.isCurr() && !_edit_time->isValid()) {
		_data.setTime(0);
	} else {
		if (!_edit_time->isValid()) {
			emit showMessage(tr("Не введено количество дней!"));
			return false;
		}
		_data.setTime(_edit_time->value());
	}

	_data.setTags(_flow_tags->values());

	if (!_flow_points->isValid()) {
		emit showMessage(tr("Маршрут должен начинаться с указания страны"
							" и не содержать пустых названий!"));
		return false;
	}
	_data.setPoints(_flow_points->values());

	_data.setPhotoLink(_widget_photos->text());

	return true;
}

void Trips::WidgetData::save()
{
	if (copyGuiToData()) {
		emit saveData(_index, _data);
		close();
	}
}
