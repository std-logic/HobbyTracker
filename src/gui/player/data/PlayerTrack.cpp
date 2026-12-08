#include "PlayerTrack.h"

QString Player::Track::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Трек"), _title);
	if (_year != Global::undefined_value) {
		text += Helper::htmlTableRow(tr("Год"), yearString());
	}
	text += Helper::htmlTableRow(tr("Прослушиваний"), QString::number(_play_count));
	text += Helper::htmlTableRow(tr("Жанр"), _genre);
	text += Helper::htmlTableRow(tr("Длина"), Helper::timeString(_time));
	text += Helper::htmlTableRow(tr("Размер"), Helper::sizeString(_size));
	text += Helper::htmlTableRow(tr("Битрейт"), tr("%1 кбит/с (%2)").arg(_bitrate).arg(_format));
	if (!_composer.isEmpty()) {
		text += Helper::htmlTableRow(tr("Композитор"), _composer);
	}
	if (!_publisher.isEmpty()) {
		text += Helper::htmlTableRow(tr("Издатель"), _publisher);
	}
	text += Helper::htmlTableEnd();
	if (!_comments.isEmpty()) {
		text += "<br><br>" + _comments;
	}
	return text;
}
