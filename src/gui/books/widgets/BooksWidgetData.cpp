#include "BooksWidgetData.h"

#include <gui/base/widgets/BaseComboEdit.h>
#include <gui/base/widgets/BaseFlowWithComboEdit.h>
#include <gui/base/widgets/BaseWidgetRating.h>

#include <QLineEdit>

Books::WidgetData::WidgetData(size_t index, const DataList& data_list, QWidget* parent)
	: Base::WidgetData{index, data_list.size(), parent}
	, _data_list{data_list}
{
	initData();
	initCommonParams();
	initWidgets();
	copyDataToGui();

	// strictly after initialization finished, because we need only real changes
	connect(_flow_author_tr, &Base::FlowWithComboEdit::currentTextChanged,
			this, &WidgetData::authorTrChanged);
}

void Books::WidgetData::initData()
{
	if (_mode_edit_data) { _data = _data_list[_index]; }
}

void Books::WidgetData::initCommonParams()
{
	setWindowTitle(_mode_edit_data ?
			tr("Редактирование данных произведения") :
			tr("Добавление нового произведения"));
	setMinimumWidth(650);
}

void Books::WidgetData::initWidgets()
{
	add(tr("Автор:"), _flow_author_tr);
	_flow_author_tr->setFixedItemWidth(250);

	addLine();

	add(tr("Автор (ориг.):"), _flow_author_orig);
	_flow_author_orig->setPlaceholderText(tr("Необязательное поле"));
	_flow_author_orig->setFixedItemWidth(250);
	_flow_author_orig->connectContainers(_flow_author_tr);

	add(tr("Название:"), _edit_title_tr);

	add(tr("Название (ориг.):"), _edit_title_orig);
	_edit_title_orig->setPlaceholderText(tr("Необязательное поле"));

	add(tr("Жанр:"), _combo_genre);

	add(tr("Теги:"), _flow_tags);
	_flow_tags->setFixedItemWidth(250);

	add(tr("Год:"), _edit_year);
	_edit_year->setValidator(new QIntValidator(1, 2100, _edit_year));

	add(tr("Оценка:"), _widget_rating);
}

void Books::WidgetData::copyDataToGui()
{
	_flow_author_tr->setList(_data_list.listOfAuthorsTr());
	_flow_author_tr->setValues(_data.authorsTr(), true);

	_flow_author_orig->setList(_data_list.listOfAuthorsOrig());
	_flow_author_orig->setValues(_data.authorsOrig(), true);

	_edit_title_tr->setText(_data.titleTr());

	_edit_title_orig->setText(_data.titleOrig());

	_combo_genre->setTextAndList(_data.genre(), _data_list.listOfGenres());

	_flow_tags->setList(_data_list.listOfTags());
	_flow_tags->setValues(_data.tags());

	_edit_year->setText(_data.yearString());

	_widget_rating->setRating(_data.rating());
}

bool Books::WidgetData::copyGuiToData()
{
	if (!_flow_author_tr->isValid()) {
		emit showMessage(tr("Не введён автор!"));
		return false;
	}
	_data.setAuthorsTr(_flow_author_tr->values());

	_data.setAuthorsOrig(_flow_author_orig->values(true));

	if (_edit_title_tr->text().isEmpty()) {
		emit showMessage(tr("Не введено название!"));
		return false;
	}
	_data.setTitleTr(_edit_title_tr->text());

	_data.setTitleOrig(_edit_title_orig->text());

	if (_combo_genre->currentText().isEmpty()) {
		emit showMessage(tr("Не введён жанр!"));
		return false;
	}
	_data.setGenre(_combo_genre->currentText());

	_data.setTags(_flow_tags->values());

	if (!_edit_year->hasAcceptableInput()) {
		emit showMessage(tr("Не введён год!"));
		return false;
	}
	_data.setYear(_edit_year->text().toUInt());

	if (!_widget_rating->isValid()) {
		emit showMessage(tr("Не выбрана оценка!"));
		return false;
	}
	_data.setRating(_widget_rating->rating());

	return true;
}

void Books::WidgetData::save()
{
	if (copyGuiToData()) {
		emit saveData(_index, _data);
		close();
	}
}

void Books::WidgetData::authorTrChanged(int index, const QString& author_tr)
{
	auto combo_author_tr = _flow_author_tr->comboEditAt(index);
	auto combo_author_orig = _flow_author_orig->comboEditAt(index);
	if (!combo_author_tr || !combo_author_orig) { return; }

	if (!author_tr.isEmpty() && (combo_author_tr->findText(author_tr) >= 0)) {
		combo_author_orig->lineEdit()->setText(_data_list.findAuthorOrigByTr(author_tr));
	} else {
		combo_author_orig->lineEdit()->clear();
	}
}
