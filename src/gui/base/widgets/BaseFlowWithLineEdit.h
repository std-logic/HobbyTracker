#pragma once

#include "BaseFlowContainer.h"

class QLineEdit;

namespace Base
{

class FlowWithLineEdit : public FlowContainer
{
	Q_OBJECT
public:
	explicit FlowWithLineEdit(QWidget* parent = nullptr);
	virtual ~FlowWithLineEdit() = default;

	void setPlaceholderText(const QString& text);
	void setValues(const QStringList& texts, bool add_one_if_empty = false);

	QStringList values() const;
	bool isValid() const;
	QLineEdit* lineEditAt(int index) const;

private slots:
	void addLineEdit(const QString& text);

private:
	QString _placeholder_text;
};

} // namespace Base
