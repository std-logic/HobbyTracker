#include "PlayerArtist.h"

QString Player::Artist::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Группа"), _title);
	text += Helper::htmlTableRow(tr("Год"), yearString());
	text += Helper::htmlTableRow(tr("Альбомов"), QString::number(albumsCount()));
	text += Helper::htmlTableRow(tr("Треков"), QString::number(tracksCount()));
	text += Helper::htmlTableRow(tr("Прослушиваний"), QString::number(playCount()));
	text += Helper::htmlTableRow(tr("Жанр"), genre());
	text += Helper::htmlTableRow(tr("Длина"), Helper::timeString(time()));
	text += Helper::htmlTableRow(tr("Размер"), Helper::sizeString(size()));
	text += Helper::htmlTableEnd();
	return text;
}
