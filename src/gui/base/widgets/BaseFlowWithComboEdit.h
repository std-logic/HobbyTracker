#pragma once

#include "BaseFlowContainer.h"

#include <set>

namespace Base
{

class ComboEdit;

class FlowWithComboEdit : public FlowContainer
{
	Q_OBJECT
public:
	explicit FlowWithComboEdit(QWidget* parent = nullptr);
	virtual ~FlowWithComboEdit() = default;

	void setPlaceholderText(const QString& text);
	void setList(const std::set<QString>& list_of_strings);
	void setValues(const QStringList& texts, bool add_one_if_empty = false);

	QStringList values(bool do_not_skip_empty = false) const;
	bool isValid() const;
	ComboEdit* comboEditAt(int index) const;

signals:
	void currentTextChanged(int index, const QString& text);

private slots:
	void addComboEdit(const QString& text);

private:
	std::set<QString> _list_of_strings;
	QString _placeholder_text;
};

} // namespace Base
