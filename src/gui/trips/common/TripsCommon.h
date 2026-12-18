#pragma once

#include <QColor>

#include <cstdint>

namespace Trips
{

enum class PointTypes
{
	Country,
	City,
	Place,
	NewYear = 100,
	NumOfPointTypes,
};

enum class AccommodationTypes : uint8_t
{
	Hotel,
	GuestHouse,
	Apartment,
	Hostel,
	NumOfAccommodationTypes,
};

constexpr size_t num_of_accommodation_types =
		static_cast<size_t>(AccommodationTypes::NumOfAccommodationTypes);

inline const char* accommodation_names[num_of_accommodation_types] =
{
	"Hotel",
	"GuestHouse",
	"Apartment",
	"Hostel",
};

enum class DataListViewModes
{
	ByYears,
	ByRegions,
	ByCountries,
	ByCities,
	ByCitiesNum,
	ByTags,
	Simple,
};

enum class ChartViewModes
{
	ByYears,
	ByRegions,
	ByCountries,
	ByCities,
	ByCitiesNum,
	ByTags,
};

enum CsvFiles
{
	CsvFileData,
	NumOfCsvFiles
};

inline const char* csv_file_names[NumOfCsvFiles] =
{
	"hobby_trips_data.csv",
};

inline const char settings_group_name[] = "trips";

namespace Colors
{
	inline const QColor curr_trip = QColor(180, 245, 190);
} // namespace Colors

} // namespace Trips
