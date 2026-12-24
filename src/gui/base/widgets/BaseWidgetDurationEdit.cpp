#include "BaseWidgetDurationEdit.h"
#include "BaseWidgetDateEdit.h"

#include <common/Global.h>

#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>

#include <QDate>
#include <QValidator>

Base::WidgetDurationEdit::WidgetDurationEdit(QWidget* parent)
	: QWidget{parent}
{
	initWidgets();
}

void Base::WidgetDurationEdit::setDateEdits(const WidgetDateEdit* start,
											const WidgetDateEdit* end)
{
	_edit_date_start = start;
	_edit_date_end = end;
}

void Base::WidgetDurationEdit::setValue(uint32_t val)
{
	_edit_duration->setText(QString::number(val));
}

uint32_t Base::WidgetDurationEdit::value() const
{
	return _edit_duration->text().toUInt();
}

bool Base::WidgetDurationEdit::isValid() const
{
	return !_edit_duration->text().isEmpty() &&
			_edit_duration->hasAcceptableInput();
}

void Base::WidgetDurationEdit::initWidgets()
{
	_layout_main = new QHBoxLayout(this);
	_layout_main->setContentsMargins(0, 0, 0, 0);
	_layout_main->setSpacing(Global::Sizes::default_spacing);

	_edit_duration = new QLineEdit(this);
	_edit_duration->setValidator(new QIntValidator(0, 9999, _edit_duration));
	_layout_main->addWidget(_edit_duration);

	_button_calc = new QPushButton(QIcon::fromTheme(QIcon::ThemeIcon::ViewRefresh), "", this);
	_button_calc->setToolTip(tr("Рассчитать по датам"));
	_button_calc->setFixedWidth(24);
	connect(_button_calc, &QPushButton::clicked, this, &WidgetDurationEdit::calc);
	_layout_main->addWidget(_button_calc);

	_button_sub = new QPushButton(QIcon::fromTheme(QIcon::ThemeIcon::ListRemove), "", this);
	_button_sub->setToolTip(tr("Меньше"));
	_button_sub->setFixedWidth(24);
	_button_sub->setAutoRepeat(true);
	connect(_button_sub, &QPushButton::clicked, this, &WidgetDurationEdit::sub);
	_layout_main->addWidget(_button_sub);

	_button_add = new QPushButton(QIcon::fromTheme(QIcon::ThemeIcon::ListAdd), "", this);
	_button_add->setToolTip(tr("Больше"));
	_button_add->setFixedWidth(24);
	_button_add->setAutoRepeat(true);
	connect(_button_add, &QPushButton::clicked, this, &WidgetDurationEdit::add);
	_layout_main->addWidget(_button_add);
}

void Base::WidgetDurationEdit::calc()
{
	if (!_edit_date_start || !_edit_date_end) { return; }

	auto date_start = QDate::fromString(_edit_date_start->text(), QStringLiteral("yyyy.MM.dd"));
	if (!date_start.isValid()) { return; }

	auto date_end = QDate::fromString(_edit_date_end->text(), QStringLiteral("yyyy.MM.dd"));
	if (!date_end.isValid()) { date_end = QDate::currentDate(); }

	if (date_end >= date_start) {
		auto diff = date_start.daysTo(date_end);
		setValue((_mode == Mode::Days) ? (diff + 1) : diff);
	} else {
		setValue(0);
	}
}

void Base::WidgetDurationEdit::sub()
{
	auto val = value();
	setValue((val > 0) ? (val - 1) : 0);
}

void Base::WidgetDurationEdit::add()
{
	auto val = value();
	setValue(val + 1);
}
