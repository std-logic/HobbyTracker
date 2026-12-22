#include "BaseComboEdit.h"

#include <QLineEdit>

Base::ComboEdit::ComboEdit(QWidget* parent)
	: QComboBox{parent}
{
	setEditable(true);
	setInsertPolicy(QComboBox::NoInsert);
}

void Base::ComboEdit::setList(const std::set<QString>& list_of_strings, bool choose_if_single)
{
	clear();
	for (const auto& str : list_of_strings) {
		if (!str.isEmpty()) {
			addItem(str);
		}
	}
	if ((count() == 1) && choose_if_single) { return; }
	setCurrentIndex(-1);
}

void Base::ComboEdit::updateList(const std::set<QString>& list_of_strings)
{
	auto text = lineEdit()->text();
	setList(list_of_strings);
	lineEdit()->setText(text);
}

void Base::ComboEdit::setTextAndList(const QString& text, const std::set<QString>& list_of_strings)
{
	setList(list_of_strings);
	lineEdit()->setText(text);
}
