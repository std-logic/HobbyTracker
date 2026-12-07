#include "BaseFlowWithComboEdit.h"
#include "BaseFlowItem.h"
#include "BaseComboEdit.h"

#include <QLineEdit>

Base::FlowWithComboEdit::FlowWithComboEdit(QWidget* parent)
	: FlowContainer{parent}
{
	connect(this, &FlowWithComboEdit::addWidgetRequest,
			this, [this]() { addComboEdit(QString()); });
}

void Base::FlowWithComboEdit::setList(const std::set<QString>& list_of_strings)
{
	_list_of_strings = list_of_strings;
}

void Base::FlowWithComboEdit::setValues(const QStringList& texts, bool add_one_if_empty)
{
	for (const auto& text : texts) {
		addComboEdit(text);
	}
	if (texts.isEmpty() && add_one_if_empty) {
		addComboEdit(QString());
	}
}

QStringList Base::FlowWithComboEdit::values(bool do_not_skip_empty) const
{
	QStringList texts;
	for (int i = 0; i < count(); ++i) {
		auto edit = comboEditAt(i);
		if (edit && (!edit->currentText().isEmpty() || do_not_skip_empty)) {
			texts.emplace_back(edit->currentText());
		}
	}
	return texts;
}

bool Base::FlowWithComboEdit::isValid() const
{
	for (int i = 0; i < count(); ++i) {
		auto edit = comboEditAt(i);
		if (edit && !edit->currentText().isEmpty()) {
			return true;
		}
	}
	return false;
}

void Base::FlowWithComboEdit::setPlaceholderText(const QString& text)
{
	_placeholder_text = text;
}

Base::ComboEdit* Base::FlowWithComboEdit::comboEditAt(int index) const
{
	return dynamic_cast<ComboEdit*>(widgetAt(index));
}

void Base::FlowWithComboEdit::addComboEdit(const QString& text)
{
	auto item = new Base::FlowItem(this);
	auto edit = new Base::ComboEdit(item);
	edit->setTextAndList(text, _list_of_strings);
	edit->lineEdit()->setPlaceholderText(_placeholder_text);
	connect(edit, &ComboEdit::currentTextChanged, this, [item,this](const QString& text) {
		int index = indexOf(item);
		if (index != -1) { emit currentTextChanged(index, text); }
	});
	item->addWidget(edit);
	addWidget(item);
}
