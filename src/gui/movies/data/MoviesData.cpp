#include "MoviesData.h"

QString Movies::Data::timeString() const
{
	return	(_time < 60) ?
			tr("%1 мин").arg(_time) :
			tr("%1 ч %2 мин").arg(_time / 60).arg(_time % 60);
}

void Movies::Data::setYearFromString(const QString& str)
{
	_year_start = (str.size() >= 4) ? str.first(4).toUInt() : Global::undefined_value;
	_year_end = (str.size() == 9) ? str.last(4).toUInt() : Global::undefined_value;
}

QString Movies::Data::summaryString() const
{
	QString text;
	text += Helper::fullTrAndOrigString(_title_tr, _title_orig, true);
	text += "<br>";
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Тип"), _kind);
	text += Helper::htmlTableRow(tr("Жанр"), genresToString());
	text += Helper::htmlTableRow(tr("Страна"), countriesToString());
	if (!_directors.isEmpty()) {
		text += Helper::htmlTableRow(tr("Режиссёр"), directorsToString());
	}
	if (!_writers.isEmpty()) {
		text += Helper::htmlTableRow(tr("Сценарист"), writersToString());
	}
	if (!_actors.isEmpty()) {
		text += Helper::htmlTableRow(tr("Актёры"),
				Helper::stringListToStringWithBreaks(_actors, ", ", 5));
	}
	text += Helper::htmlTableRow(tr("Длительность"), timeString());
	text += Helper::htmlTableRow(tr("Год"), yearString());
	text += Helper::htmlTableRow(tr("Оценка"), QString::number(_rating));
	text += Helper::htmlTableEnd();
	return text;
}
