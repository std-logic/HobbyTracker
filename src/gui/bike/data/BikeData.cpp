#include "BikeData.h"

QString Bike::Data::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Год"), yearString());
	text += Helper::htmlTableRow(tr("Время"), tr("%1 ч").arg(_time));
	text += Helper::htmlTableRow(tr("Расстояние"), tr("%1 км").arg(_dist));
	text += Helper::htmlTableEnd();
	return text;
}
