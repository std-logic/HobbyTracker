#include "ConcertsData.h"

QString Concerts::Data::artistsAndDescriptionToString(const QString& delimiter) const
{
	QString str;
	if (!_artists.empty()) {
		str = artistsToString(delimiter);
		if (!_description.isEmpty()) {
			str += " (" + _description + ")";
		}
	} else if (!_description.isEmpty()) {
		str = Helper::startWithCapital(_description);
	}
	return str;
}

QString Concerts::Data::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Дата"), _date);
	if (!_artists.isEmpty()) {
		auto artists_head = (_artists.size() > 1) ? tr("Группы") : tr("Группа");
		text += Helper::htmlTableRow(artists_head, artistsToString(QStringLiteral(" • ")));
	}
	if (!_description.isEmpty()) {
		text += Helper::htmlTableRow(tr("Описание"), Helper::startWithCapital(_description));
	}
	text += Helper::htmlTableRow(tr("Страна"), _country);
	text += Helper::htmlTableRow(tr("Город"), _city);
	text += Helper::htmlTableRow(tr("Место"), Helper::startWithCapital(_place));
	text += Helper::htmlTableEnd();
	return text;
}
