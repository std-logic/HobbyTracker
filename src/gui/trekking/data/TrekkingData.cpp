#include "TrekkingData.h"

QString Trekking::Data::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Старт"), _date_start);
	text += Helper::htmlTableRow(tr("Финиш"), _date_end);
	text += Helper::htmlTableRow(tr("Ночёвок"), QString::number(_time));
	text += Helper::htmlTableRow(tr("Расстояние"), tr("%1 км").arg(_dist));
	text += Helper::htmlTableRow(tr("Высшая точка"), tr("%1 м").arg(_peak));
	text += Helper::htmlTableRow(tr("Тип"), _kind);
	auto countries_head = (_countries.size() > 1) ? tr("Страны") : tr("Страна");
	text += Helper::htmlTableRow(countries_head, countriesToString(QStringLiteral(" • ")));
	text += Helper::htmlTableRow(tr("Маршрут"), _places);
	text += Helper::htmlTableEnd();
	return text;
}
