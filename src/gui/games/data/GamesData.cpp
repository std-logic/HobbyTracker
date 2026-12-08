#include "GamesData.h"

QString Games::Data::summaryString() const
{
	QString text;
	text += _title;
	text += "<br>";
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Разработчик"), _developer);
	text += Helper::htmlTableRow(tr("Жанр"), _genre);
	text += Helper::htmlTableRow(tr("Год"), yearString());
	text += Helper::htmlTableRow(tr("Оценка"), QString::number(_rating));
	text += Helper::htmlTableEnd();
	return text;
}
