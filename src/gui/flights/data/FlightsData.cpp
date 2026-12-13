#include "FlightsData.h"

void Flights::Data::addPointFromString(const QString& str, const QString& delimiter)
{
	if (str.isEmpty()) { return; }
	auto values = str.split(delimiter, Qt::SkipEmptyParts);
	FlightPoint point;
	if (values.size() >= 1) { point.country = values[0]; }
	if (values.size() >= 2) { point.city = values[1]; }
	if (values.size() >= 3) { point.airport = values[2]; }
	if (values.size() >= 4) { point.dist = values[3].toUInt(); }
	_points.push_back(point);
}

QString Flights::Data::pointToString(size_t index, const QString& delimiter, bool full) const
{
	QString str;
	if (index < _points.size()) {
		str =	_points[index].country + delimiter +
				_points[index].city + delimiter +
				_points[index].airport;
		if (full) { str += delimiter + QString::number(_points[index].dist); }
	}
	return str;
}

QString Flights::Data::pointsToString(const QString& delimiter_points,
									  const QString& delimiter) const
{
	QString str;
	for (size_t i = 0; i < _points.size(); ++i) {
		str += pointToString(i, delimiter, false);
		if (i != (_points.size() - 1)) {
			str += delimiter_points;
		}
	}
	return str;
}

QString Flights::Data::flightToString(size_t index, const QString& delimiter) const
{
	QString str;
	if (index < flightsNum()) {
		str =	_points[index].country + ", " + _points[index].city +
				delimiter +
				_points[index+1].country + ", " + _points[index+1].city;
	}
	return str;
}

QString Flights::Data::flightReversedToString(size_t index, const QString& delimiter) const
{
	QString str;
	if (index < flightsNum()) {
		str =	_points[index+1].country + ", " + _points[index+1].city +
				delimiter +
				_points[index].country + ", " + _points[index].city;
	}
	return str;
}

QStringList Flights::Data::countriesUnique() const
{
	QStringList list_of_countries;
	for (const auto& point : _points) {
		if (!list_of_countries.contains(point.country)) {
			list_of_countries.append(point.country);
		}
	}
	return list_of_countries;
}

QStringList Flights::Data::countriesAll() const
{
	QStringList list_of_countries;
	for (const auto& point : _points) {
		list_of_countries.append(point.country);
	}
	return list_of_countries;
}

QStringList Flights::Data::citiesUnique() const
{
	QStringList list_of_cities;
	for (const auto& point : _points) {
		QString city_str = point.country + ", " + point.city;
		if (!list_of_cities.contains(city_str)) {
			list_of_cities.append(city_str);
		}
	}
	return list_of_cities;
}

QStringList Flights::Data::citiesAll() const
{
	QStringList list_of_cities;
	for (const auto& point : _points) {
		list_of_cities.append(point.city);
	}
	return list_of_cities;
}

QStringList Flights::Data::airportsUnique() const
{
	QStringList list_of_airports;
	for (const auto& point : _points) {
		QString airport_str = point.country + ", " + point.city + ", " + point.airport;
		if (!list_of_airports.contains(airport_str)) {
			list_of_airports.append(airport_str);
		}
	}
	return list_of_airports;
}

QStringList Flights::Data::airportsAll() const
{
	QStringList list_of_airports;
	for (const auto& point : _points) {
		list_of_airports.append(point.airport);
	}
	return list_of_airports;
}

uint32_t Flights::Data::distTotal() const
{
	uint32_t dist_total = 0;
	for (const auto& point : _points) { dist_total += point.dist; }
	return dist_total;
}

QString Flights::Data::summaryString() const
{
	QString text;
	text += Helper::htmlTableStart();
	text += Helper::htmlTableRow(tr("Дата"), _date);
	text += Helper::htmlTableRow(tr("Расстояние"), tr("%1 км").arg(distTotal()));
	for (size_t i = 0; i < _points.size(); ++i) {
		text += Helper::htmlTableRow(
					tr("Точка %1").arg(i+1),
					tr("%1 км").arg(_points[i].dist),
					pointToString(i, ", ", false),
					100, 90);
	}
	text += Helper::htmlTableEnd();
	return text;
}
