#include "PlayerAlbum.h"

QString Player::Album::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Альбом"), _title);
	QString year_str = yearString();
	if (!year_str.isEmpty()) {
		text += Helper::htmlTableRow(tr("Год"), year_str);
	}
	text += Helper::htmlTableRow(tr("Треков"), QString::number(tracksCount()));
	text += Helper::htmlTableRow(tr("Прослушиваний"), QString::number(playCount()));
	text += Helper::htmlTableRow(tr("Жанр"), genre());
	text += Helper::htmlTableRow(tr("Длина"), Helper::timeString(time()));
	text += Helper::htmlTableRow(tr("Размер"), Helper::sizeString(size()));
	QString publ_str = publisher();
	if (!publ_str.isEmpty()) {
		text += Helper::htmlTableRow(tr("Издатель"), publ_str);
	}
	text += Helper::htmlTableEnd();
	return text;
}
