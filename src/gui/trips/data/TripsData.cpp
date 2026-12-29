#include "TripsData.h"

#include <QDate>

uint32_t Trips::Data::yearStart() const
{
	return (_date_start.size() >= 4) ?
			_date_start.first(4).toUInt() :
			Global::undefined_value;
}

uint32_t Trips::Data::yearEnd() const
{
	return (_date_end.size() >= 4) ?
			_date_end.first(4).toUInt() :
			QDate::currentDate().year();
}

std::pair<uint32_t, uint32_t> Trips::Data::years() const
{
	return {yearStart(), yearEnd()};
}

uint32_t Trips::Data::timeCalculated(int year) const
{
	if ((year == 0) && ((_time != 0) || !isCurr())) { return _time; }

	auto date_start = QDate::fromString(_date_start, QStringLiteral("yyyy.MM.dd"));
	if (!date_start.isValid()) { return _time; }
	auto date_end = isCurr() ? QDate::currentDate() :
			QDate::fromString(_date_end, QStringLiteral("yyyy.MM.dd"));

	if (date_end < date_start) { return 0; }
	if ((date_start.year() == date_end.year()) && (_time != 0)) { return _time; }

	if (year != 0) {
		if (date_start.year() < year) { date_start.setDate(year, 1, 1); }
		if (date_end.year() > year) { date_end.setDate(year, 12, 31); }
	}

	return date_start.daysTo(date_end) + 1;
}

void Trips::Data::addPointFromString(const QString& str, const QString& delimiter)
{
	if (str.isEmpty()) { return; }
	auto values = str.split(delimiter, Qt::KeepEmptyParts);
	TripPoint point;
	if (values.size() >= 1) {
		point.type = static_cast<PointTypes>(values[0].toInt());
	}
	if (values.size() >= 2) {
		point.name = values[1];
	}
	if (values.size() >= 3) {
		point.accommodation_list = accommodationFromUniversalNamesString(values[2]);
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
			str += delimiter;
			str += point.name;
			str += delimiter;
			str += accommodationToUniversalNamesString(point.accommodation_list);
		}
	}
	return str;
}

QString Trips::Data::pointsToString(uint32_t year) const
{
	QString str;
	QString delimiter;
	QString curr_country;
	QString curr_place;
	bool country_printed = false;
	bool cut_by_year = false;
	auto curr_year = yearStart();
	if ((year != 0) && (curr_year != yearEnd())) {
		cut_by_year = true;
	}

	for (const auto& point : _points) {
		switch (point.type) {
			case PointTypes::Country:
				if (cut_by_year && (curr_year != year)) {
					curr_country = point.name;
					continue;
				}
				str += delimiter + QStringLiteral("[") + point.name + QStringLiteral("]");
				delimiter = QStringLiteral(" ");
				country_printed = true;
				curr_place.clear();
			break;
			case PointTypes::City:
			case PointTypes::Place:
				if (cut_by_year && (curr_year != year)) { continue; }
				if (curr_place == point.name) { continue; }
				if (!country_printed && !curr_country.isEmpty()) {
					str += delimiter + QStringLiteral("[") + curr_country + QStringLiteral("]");
					delimiter = QStringLiteral(" ");
					country_printed = true;
				}
				str += delimiter;
				str += point.name;
				curr_place = point.name;
				delimiter = QStringLiteral(" → ");
			break;
			case PointTypes::NewYear:
				++curr_year;
			break;
			default: break;
		}
	}

	if (!_tags.isEmpty()) {
		str += QStringLiteral(" (");
		str += tagsToString(QStringLiteral(" • "));
		str += QStringLiteral(")");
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
			QString city_str = country + QStringLiteral(", ") + point.name;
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
	for (size_t i = 0; i < _points.size(); ++i) {
		const auto& point = _points[i];
		if (point.type == PointTypes::City) {
			if (i >= 2) {
				// if city before NY == city after NY -> glue them together
				const auto& prev_point = _points[i-1];
				if (prev_point.type == PointTypes::NewYear) {
					const auto& pre_NY_point = _points[i-2];
					if ((pre_NY_point.type == PointTypes::City) &&
						(pre_NY_point.name == point.name)) {
						continue;
					}
				}
			}
			list_of_cities.append(point.name);
		}
	}
	return list_of_cities;
}

uint32_t Trips::Data::accommodationNum() const
{
	uint32_t accommodation_num = 0;
	for (size_t i = 0; i < _points.size(); ++i) {
		const auto& point = _points[i];
		uint32_t point_accommodation_num = point.accommodation_list.size();
		if ((point_accommodation_num > 0) && (i >= 2)) {
			// if accommodation before NY == accommodation after NY -> glue them together
			const auto& prev_point = _points[i-1];
			if (prev_point.type == PointTypes::NewYear) {
				const auto& pre_NY_point = _points[i-2];
				if ((pre_NY_point.type == point.type) &&
					(pre_NY_point.name == point.name) &&
					!pre_NY_point.accommodation_list.empty() &&
					(pre_NY_point.accommodation_list.back() == point.accommodation_list.front())) {
					--point_accommodation_num;
				}
			}
		}
		accommodation_num += point_accommodation_num;
	}
	return accommodation_num;
}

QString Trips::Data::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Старт"), _date_start);
	text += Helper::htmlTableRow(tr("Финиш"),
			!_date_end.isEmpty() ? _date_end : QStringLiteral("..."));
	text += Helper::htmlTableRow(tr("Дней"), QString::number(timeCalculated()));
	uint32_t accommodation_num = accommodationNum();
	if (accommodation_num > 0) {
		text += Helper::htmlTableRow(tr("Жилья"), QString::number(accommodation_num));
	}
	if (!_tags.isEmpty()) {
		text += Helper::htmlTableRow(tr("Теги"), tagsToString(QStringLiteral(" • ")));
	}
	text += Helper::htmlTableEnd();
	text += "<br>";
	text += Helper::htmlTableStart();
	QString country;
	auto year = yearStart();
	for (const auto& point : _points) {
		switch (point.type) {
			case PointTypes::Country:
				country = point.name;
			break;
			case PointTypes::City:
			case PointTypes::Place:
			{
				auto acc = Helper::htmlColorGray(
						accommodationToFullNamesString(point.accommodation_list));
				text += Helper::htmlTableRow(country, point.name, acc, 100, 160);
				country.clear();
			}
			break;
			case PointTypes::NewYear:
				text += Helper::htmlTableRow(QString(),
								Helper::htmlColor(tr("Новый год %1").arg(++year),
										QStringLiteral("#990099")));
			break;
			default: break;
		}
	}
	if (!country.isEmpty()) {
		text += Helper::htmlTableRow(country, "");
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

QString Trips::Data::accommodationFullSingularName(AccommodationTypes type)
{
	switch (type) {
		case AccommodationTypes::Hotel:			return tr("Отель");
		case AccommodationTypes::Hostel:		return tr("Хостел");
		case AccommodationTypes::Apartment:		return tr("Апартаменты");
		case AccommodationTypes::GuestHouse:	return tr("Гостевой дом");
		default:								return tr("?");
	}
}

QString Trips::Data::accommodationFullPluralName(AccommodationTypes type)
{
	switch (type) {
		case AccommodationTypes::Hotel:			return tr("Отели");
		case AccommodationTypes::Hostel:		return tr("Хостелы");
		case AccommodationTypes::Apartment:		return tr("Апартаменты");
		case AccommodationTypes::GuestHouse:	return tr("Гостевые дома");
		default:								return tr("?");
	}
}

Trips::Data::AccommodationList Trips::Data::accommodationFromUniversalNamesString(
		const QString& universal_str)
{
	AccommodationList accommodation;
	const auto str_list = universal_str.split(QChar('+'), Qt::SkipEmptyParts);
	for (const auto& str : str_list) {
		for (size_t i = 0; i < num_of_accommodation_types; ++i) {
			if (str == accommodation_universal_names[i]) {
				accommodation.push_back(static_cast<AccommodationTypes>(i));
				break;
			}
		}
	}
	return accommodation;
}

QString Trips::Data::accommodationToUniversalNamesString(
		const AccommodationList& accommodation_list)
{
	QString str;
	for (bool first = true; auto accommodation : accommodation_list) {
		if (accommodation < AccommodationTypes::NumOfAccommodationTypes) {
			if (first) { first = false; } else { str += QChar('+'); }
			str += accommodation_universal_names[static_cast<int>(accommodation)];
		}
	}
	return str;
}

Trips::Data::AccommodationList Trips::Data::accommodationFromShortNamesString(
		const QString& short_str)
{
	AccommodationList accommodation;
	const auto str_list = short_str.toUpper().split(QChar('+'), Qt::SkipEmptyParts);
	for (const auto& str : str_list) {
		for (size_t i = 0; i < num_of_accommodation_types; ++i) {
			if (str == accommodationShortName(static_cast<AccommodationTypes>(i))) {
				accommodation.push_back(static_cast<AccommodationTypes>(i));
				break;
			}
		}
	}
	return accommodation;
}

QString Trips::Data::accommodationToShortNamesString(
		const AccommodationList& accommodation_list)
{
	QString str;
	for (bool first = true; auto accommodation : accommodation_list) {
		if (accommodation < AccommodationTypes::NumOfAccommodationTypes) {
			if (first) { first = false; } else { str += QChar('+'); }
			str += accommodationShortName(accommodation);
		}
	}
	return str;
}

QString Trips::Data::accommodationToFullNamesString(
		const AccommodationList& accommodation_list)
{
	QString str;
	for (bool first = true; auto accommodation : accommodation_list) {
		if (accommodation < AccommodationTypes::NumOfAccommodationTypes) {
			if (first) { first = false; } else { str += QStringLiteral(" + "); }
			str += accommodationFullSingularName(accommodation);
		}
	}
	return str;
}
