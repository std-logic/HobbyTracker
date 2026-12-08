#include "MusicData.h"

QString Music::Data::summaryString() const
{
	const int w = 120;
	QString text;
	text += _title;
	text += "<br>";
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Жанр"), _genre, w);
	text += Helper::htmlTableRow(tr("Страна основания"), _country, w);
	text += Helper::htmlTableRow(tr("Год основания"), yearString(), w);
	text += Helper::htmlTableRow(tr("Был на концерте"), liveStringYesNo(), w);
	text += Helper::htmlTableRow(tr("Активна"), stateStringYesNo(), w);
	text += Helper::htmlTableEnd();
	return text;
}
