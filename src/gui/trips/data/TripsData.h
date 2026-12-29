#pragma once

#include "../common/TripsCommon.h"

#include <common/Global.h>
#include <common/Helper.h>

#include <gui/base/data/BaseData.h>

#include <vector>

namespace Trips
{

class Data : public Base::Data
{
	Q_DECLARE_TR_FUNCTIONS(Data)
public:
	using AccommodationList = std::vector<AccommodationTypes>;
	struct TripPoint
	{
		PointTypes type = PointTypes::City;
		QString name;
		AccommodationList accommodation_list;

		bool operator==(const TripPoint& other) const noexcept = default;
	};
	using TripPoints = std::vector<TripPoint>;

public:
	Data() = default;

	void clear()
	{ *this = Data(); }

	inline QString id() const override
	{ return _date_start; }

	template<typename T>
	inline void setDateStart(T&& date_start)
	{ _date_start = std::forward<T>(date_start); }
	inline QString dateStart() const
	{ return _date_start; }

	template<typename T>
	inline void setDateEnd(T&& date_end)
	{ _date_end = std::forward<T>(date_end); }
	inline QString dateEnd() const
	{ return _date_end; }

	inline QString dates() const
	{
		return QStringLiteral("%1 - %2").arg(_date_start,
			((_date_end.size() == 10) ? _date_end.mid(5) : QStringLiteral("...")));
	}

	inline bool isCurr() const
	{ return _date_end.isEmpty(); }

	uint32_t yearStart() const;
	uint32_t yearEnd() const;
	std::pair<uint32_t, uint32_t> years() const;

	inline void setTime(uint32_t time)
	{ _time = time; }
	inline uint32_t time() const
	{ return _time; }
	uint32_t timeCalculated(int year = 0) const;

	template<typename T>
	inline void setTags(T&& tags)
	{ _tags = std::forward<T>(tags); }
	inline void setTagsFromString(const QString& str, const QString& delimiter = ", ")
	{ _tags = str.split(delimiter, Qt::SkipEmptyParts); }
	inline QStringList tags() const
	{ return _tags; }
	inline size_t tagsNum() const
	{ return _tags.size(); }
	inline QString tag(size_t index) const
	{ return _tags[index]; }
	inline QString tagsToString(const QString& delimiter = ", ") const
	{ return _tags.join(delimiter); }

	template<typename T>
	inline void setPhotoLink(T&& photo_link)
	{ _photo_link = std::forward<T>(photo_link); }
	inline QString photoLink() const
	{ return _photo_link; }

	template<typename T>
	inline void setPoints(T&& points)
	{ _points = std::forward<T>(points); }
	void addPointFromString(const QString& str, const QString& delimiter = ", ");
	inline size_t pointsNum() const
	{ return _points.size(); }
	inline TripPoints points() const
	{ return _points; }
	inline const TripPoint& point(size_t index) const noexcept
	{ return _points[index]; }
	QString pointToString(size_t index, const QString& delimiter = ", ") const;
	QString pointsToString(uint32_t year = 0) const;

	QStringList countriesUnique() const;
	QStringList countriesAll() const;

	QStringList citiesUnique() const;
	QStringList citiesAll() const;

	uint32_t accommodationNum() const;

	QString summaryString() const;

	static QString pointName(PointTypes type);
	static QString accommodationShortName(AccommodationTypes type);
	static QString accommodationFullSingularName(AccommodationTypes type);
	static QString accommodationFullPluralName(AccommodationTypes type);
	static AccommodationList accommodationFromUniversalNamesString(
			const QString& universal_str);
	static QString accommodationToUniversalNamesString(
			const AccommodationList& accommodation_list);
	static AccommodationList accommodationFromShortNamesString(
			const QString& short_str);
	static QString accommodationToShortNamesString(
			const AccommodationList& accommodation_list);
	static QString accommodationToFullNamesString(
			const AccommodationList& accommodation_list);

	bool operator==(const Data& other) const noexcept = default;

private:
	QString _date_start; // YYYY.MM.DD
	QString _date_end; // YYYY.MM.DD
	uint32_t _time = 0; // days
	QStringList _tags;
	QString _photo_link;
	TripPoints _points;
};

} // namespace Trips
