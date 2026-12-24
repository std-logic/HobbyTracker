#pragma once

#include <QWidget>

class QHBoxLayout;
class QPushButton;
class QLineEdit;

namespace Base
{

class WidgetDateEdit;

class WidgetDurationEdit : public QWidget
{
	Q_OBJECT
public:
	enum class Mode
	{
		Days,	// duration = end - start + 1
		Nights,	// duration = end - start
	};

public:
	explicit WidgetDurationEdit(QWidget* parent = nullptr);
	virtual ~WidgetDurationEdit() = default;

	void setDateEdits(const WidgetDateEdit* start, const WidgetDateEdit* end);
	void setMode(Mode mode) { _mode = mode; }
	void setValue(uint32_t val);

	uint32_t value() const;
	bool isValid() const;

private:
	void initWidgets();

private slots:
	void calc();
	void sub();
	void add();

private:
	QHBoxLayout* _layout_main = nullptr;
	QLineEdit* _edit_duration = nullptr;
	QPushButton* _button_calc = nullptr;
	QPushButton* _button_sub = nullptr;
	QPushButton* _button_add = nullptr;

	const WidgetDateEdit* _edit_date_start = nullptr;
	const WidgetDateEdit* _edit_date_end = nullptr;

	Mode _mode = Mode::Days;
};

} // namespace Base
