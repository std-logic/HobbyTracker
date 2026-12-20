#include "TripsData.h"

void Trips::Data::addPointFromString(const QString& str, const QString& delimiter)
{
	if (str.isEmpty()) { return; }
	auto values = str.split(delimiter, Qt::KeepEmptyParts);
	TripPoint point;
	if (values.size() >= 1) { point.type = static_cast<PointTypes>(values[0].toInt()); }
	if (values.size() >= 2) { point.name = values[1]; }
	if (values.size() >= 3) {
		const auto str_list = values[2].split(QChar('+'), Qt::SkipEmptyParts);
		for (const auto& str : str_list) {
			for (size_t i = 0; i < num_of_accommodation_types; ++i) {
				if (str == accommodation_universal_names[i]) {
					point.accommodation.push_back(static_cast<AccommodationTypes>(i));
					break;
				}
			}
		}
	}
	_points.push_back(point);
}

QString Trips::Data::pointToString(size_t index, const QString& delimiter) const
{
	QString str;
	if (index < _points.size()) {
		const auto& point = _points[index];
		str = QString::number(static_cast<int>(point.type));
		if (point.type < PointTypes::NewYear) {
			str += delimiter + point.name + delimiter;
			for (bool first = true; auto accommodation : point.accommodation) {
				if (accommodation < AccommodationTypes::NumOfAccommodationTypes) {
					if (first)	{ first = false; }
					else		{ str += QChar('+'); }
					str += accommodation_universal_names[static_cast<int>(accommodation)];
				}
			}
		}
	}
	return str;
}

QString Trips::Data::pointsToString() const
{
	QString str;
	if (!_tags.isEmpty()) {
		str += " (";
		str += tagsToString(QStringLiteral(" • "));
		str += ")";
	}
	return str;
}

QStringList Trips::Data::countriesUnique() const
{
	QStringList list_of_countries;
	for (const auto& point : _points) {
		if (point.type == PointTypes::Country) {
			if (!list_of_countries.contains(point.name)) {
				list_of_countries.append(point.name);
			}
		}
	}
	return list_of_countries;
}

QStringList Trips::Data::countriesAll() const
{
	QStringList list_of_countries;
	for (const auto& point : _points) {
		if (point.type == PointTypes::Country) {
			list_of_countries.append(point.name);
		}
	}
	return list_of_countries;
}

QStringList Trips::Data::citiesUnique() const
{
	QStringList list_of_cities;
	QString country;
	for (const auto& point : _points) {
		if (point.type == PointTypes::Country) {
			country = point.name;
		} else if (point.type == PointTypes::City) {
			QString city_str = country + ", " + point.name;
			if (!list_of_cities.contains(city_str)) {
				list_of_cities.append(city_str);
			}
		}
	}
	return list_of_cities;
}

QStringList Trips::Data::citiesAll() const
{
	QStringList list_of_cities;
	for (const auto& point : _points) {
		if (point.type == PointTypes::City) {
			list_of_cities.append(point.name);
		}
	}
	return list_of_cities;
}

QString Trips::Data::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Старт"), _date_start);
	text += Helper::htmlTableRow(tr("Финиш"),
			!_date_end.isEmpty() ? _date_end : QStringLiteral("..."));
	text += Helper::htmlTableRow(tr("Дней"), QString::number(_time));
	if (!_tags.isEmpty()) {
		text += Helper::htmlTableRow(tr("Теги"), tagsToString(QStringLiteral(" • ")));
	}
	text += Helper::htmlTableEnd();
	return text;
}

QString Trips::Data::pointName(PointTypes type)
{
	switch (type) {
		case PointTypes::Country:				return tr("Страна");
		case PointTypes::City:					return tr("Город");
		case PointTypes::Place:					return tr("Место");
		case PointTypes::NewYear:				return tr("Новый год");
		default:								return tr("?");
	}
}

QString Trips::Data::accommodationShortName(AccommodationTypes type)
{
	switch (type) {
		case AccommodationTypes::Hotel:			return tr("О");
		case AccommodationTypes::Hostel:		return tr("Х");
		case AccommodationTypes::Apartment:		return tr("А");
		case AccommodationTypes::GuestHouse:	return tr("Г");
		default:								return tr("?");
	}
}

QString Trips::Data::accommodationFullName(AccommodationTypes type)
{
	switch (type) {
		case AccommodationTypes::Hotel:			return tr("Отели");
		case AccommodationTypes::Hostel:		return tr("Хостелы");
		case AccommodationTypes::Apartment:		return tr("Апартаменты");
		case AccommodationTypes::GuestHouse:	return tr("Гостевые дома");
		default:								return tr("?");
	}
}
