#include "BikeTrip.h"

QString Bike::Trip::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Старт"), _date_start);
	text += Helper::htmlTableRow(tr("Финиш"), _date_end);
	text += Helper::htmlTableRow(tr("Ночёвок"), QString::number(_time));
	text += Helper::htmlTableRow(tr("Расстояние"), tr("%1 км").arg(_dist));
	auto countries_head = (_countries.size() > 1) ? tr("Страны") : tr("Страна");
	text += Helper::htmlTableRow(countries_head, countriesToString(QStringLiteral(" • ")));
	text += Helper::htmlTableRow(tr("Маршрут"), placesToString(QStringLiteral(" → ")));
	text += Helper::htmlTableEnd();
	return text;
}
