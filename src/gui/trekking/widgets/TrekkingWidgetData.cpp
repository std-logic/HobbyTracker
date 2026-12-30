#include "TrekkingWidgetData.h"

#include <gui/base/widgets/BaseComboEdit.h>
#include <gui/base/widgets/BaseFlowWithComboEdit.h>
#include <gui/base/widgets/BaseWidgetDateEdit.h>
#include <gui/base/widgets/BaseWidgetDurationEdit.h>
#include <gui/base/widgets/BaseWidgetFileEdit.h>

#include <QLineEdit>
#include <QValidator>

Trekking::WidgetData::WidgetData(size_t index, const DataList& data_list, QWidget* parent)
	: Base::WidgetData{index, data_list.size(), parent}
	, _data_list{data_list}
{
	initData();
	initCommonParams();
	initWidgets();
	copyDataToGui();
}

void Trekking::WidgetData::setPhotoDir(const QString& photo_dir)
{
	_widget_photos->setStartDir(photo_dir);
}

void Trekking::WidgetData::initData()
{
	if (_mode_edit_data) { _data = _data_list[_index]; }
}

void Trekking::WidgetData::initCommonParams()
{
	setWindowTitle(_mode_edit_data ?
			tr("Редактирование похода") :
			tr("Добавление нового похода"));
	setMinimumWidth(600);
}

void Trekking::WidgetData::initWidgets()
{
	add(tr("Старт:"), _edit_date_start);

	add(tr("Финиш:"), _edit_date_end);

	add(tr("Ночёвок:"), _edit_time);
	_edit_time->setDateEdits(_edit_date_start, _edit_date_end);
	_edit_time->setMode(Base::WidgetDurationEdit::Mode::Nights);

	add(tr("Километров:"), _edit_dist);
	_edit_dist->setValidator(new QIntValidator(0, 10000, _edit_dist));

	add(tr("Высшая точка:"), _edit_peak);
	_edit_peak->setValidator(new QIntValidator(0, 10000, _edit_peak));

	add(tr("Тип:"), _combo_kind);

	add(tr("Страны:"), _flow_countries);
	_flow_countries->setFixedItemWidth(220);

	add(tr("Маршрут:"), _edit_places);

	add(tr("Фото:"), _widget_photos);
	_widget_photos->setMode(Base::WidgetFileEdit::ChooseMode::File);
}

void Trekking::WidgetData::copyDataToGui()
{
	if (_mode_edit_data) {
		_edit_date_start->setText(_data.dateStart());

		_edit_date_end->setText(_data.dateEnd());

		_edit_time->setValue(_data.time());

		_edit_dist->setText(QString::number(_data.dist()));

		_edit_peak->setText(QString::number(_data.peak()));

		_edit_places->setText(_data.places());

		_widget_photos->setText(_data.photoLink());
	}

	_combo_kind->setTextAndList(_data.kind(), _data_list.listOfKinds());

	_flow_countries->setList(_data_list.listOfCountries());
	_flow_countries->setValues(_data.countries(), true);
}

bool Trekking::WidgetData::copyGuiToData()
{
	if (!_edit_date_start->isValid()) {
		emit showMessage(tr("Не введена дата старта!"));
		return false;
	}
	_data.setDateStart(_edit_date_start->text());

	if (!_edit_date_end->isValid()) {
		emit showMessage(tr("Не введена дата финиша!"));
		return false;
	}
	_data.setDateEnd(_edit_date_end->text());

	if (!_edit_time->isValid()) {
		emit showMessage(tr("Не введено количество ночёвок!"));
		return false;
	}
	_data.setTime(_edit_time->value());

	if (!_edit_dist->hasAcceptableInput()) {
		emit showMessage(tr("Не введено количество километров!"));
		return false;
	}
	_data.setDist(_edit_dist->text().toUInt());

	if (!_edit_peak->hasAcceptableInput()) {
		emit showMessage(tr("Не введена высшая точка!"));
		return false;
	}
	_data.setPeak(_edit_peak->text().toUInt());

	if (_combo_kind->currentText().isEmpty()) {
		emit showMessage(tr("Не введён тип!"));
		return false;
	}
	_data.setKind(_combo_kind->currentText());

	if (!_flow_countries->isValid()) {
		emit showMessage(tr("Не введены страны!"));
		return false;
	}
	_data.setCountries(_flow_countries->values());

	if (_edit_places->text().isEmpty()) {
		emit showMessage(tr("Не введён маршрут!"));
		return false;
	}
	_data.setPlaces(_edit_places->text());

	_data.setPhotoLink(_widget_photos->text());

	return true;
}

void Trekking::WidgetData::save()
{
	if (copyGuiToData()) {
		emit saveData(_index, _data);
		close();
	}
}
