#pragma once

#include <common/Global.h>
#include <common/Helper.h>

#include <gui/base/data/BaseData.h>

#include <vector>

namespace Flights
{

class Data : public Base::Data
{
	Q_DECLARE_TR_FUNCTIONS(Data)
public:
	struct FlightPoint
	{
		QString country;
		QString city;
		QString airport;
		uint32_t dist = 0;

		bool operator==(const FlightPoint& other) const noexcept = default;
	};
	using FlightPoints = std::vector<FlightPoint>;

public:
	Data() = default;

	void clear()
	{ *this = Data(); }

	inline QString id() const override
	{ return _date; }

	template<typename T>
	inline void setDate(T&& date)
	{ _date = std::forward<T>(date); }
	inline QString date() const
	{ return _date; }

	inline uint32_t year() const
	{ return (_date.size() >= 4) ? _date.first(4).toUInt() : Global::undefined_value; }

	template<typename T>
	inline void setPoints(T&& points)
	{ _points = std::forward<T>(points); }
	void addPointFromString(const QString& str, const QString& delimiter = ", ");
	inline size_t pointsNum() const
	{ return _points.size(); }
	inline FlightPoints points() const
	{ return _points; }
	inline const FlightPoint& point(size_t index) const
	{ return _points[index]; }
	QString pointToString(size_t index, const QString& delimiter = ", ", bool full = true) const;
	QString pointsToString(const QString& delimiter_points = "  →  ",
						   const QString& delimiter = ", ") const;

	inline uint32_t flightsNum() const
	{ return _points.empty() ? 0 : (_points.size() - 1); }
	QString flightToString(size_t index, const QString& delimiter = "  ↔  ") const;
	QString flightReversedToString(size_t index, const QString& delimiter = "  ↔  ") const;

	inline QString country(size_t index) const
	{ return _points[index].country; }
	QStringList countriesUnique() const;
	QStringList countriesAll() const;

	inline QString city(size_t index) const
	{ return _points[index].city; }
	QStringList citiesUnique() const;
	QStringList citiesAll() const;

	inline QString airport(size_t index) const
	{ return _points[index].airport; }
	QStringList airportsUnique() const;
	QStringList airportsAll() const;

	inline QString cityAirport(size_t index) const
	{ return _points[index].city + ", " + _points[index].airport; }

	inline uint32_t dist(size_t index) const
	{ return _points[index].dist; }
	uint32_t distTotal() const;

	QString summaryString() const;

	bool operator==(const Data& other) const noexcept = default;

private:
	QString _date; // YYYY.MM.DD
	FlightPoints _points;
};

} // namespace Flights
