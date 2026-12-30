#pragma once

#include "TripsData.h"

#include <gui/base/data/BaseDataList.h>

namespace Trips
{

class DataList : public Base::DataList<Data>
{
	Q_DECLARE_TR_FUNCTIONS(DataList)
public:
	DataList() = default;

	struct Summary
	{
		uint32_t min_year = Global::undefined_value;
		uint32_t max_year = Global::undefined_value;
		uint32_t trips_num = 0;
		uint32_t total_time = 0;
		uint32_t countries_num = 0;
		uint32_t cities_num = 0;
		uint32_t accommodation_num = 0;
		std::array<uint32_t, num_of_accommodation_types> accommodation_num_by_types = {};
		std::unordered_set<QString> list_of_countries;
	};
	Summary summary() const;

	void sort() override;

	SublistsByStrings tripsByYears(uint32_t step = 1) const;
	NumbersByStrings numbersByYears(uint32_t step = 1,
			RangeTypes range_type = RangeTypes::Discrete,
			uint32_t required_min = 0, uint32_t required_max = 0) const;

	NumbersByStrings timeByYears(uint32_t step = 1,
			RangeTypes range_type = RangeTypes::Discrete,
			uint32_t required_min = 0, uint32_t required_max = 0) const;

	NumbersByStrings numbersByDuration(uint32_t step = 1,
			RangeTypes range_type = RangeTypes::Discrete,
			uint32_t required_min = 0, uint32_t required_max = 0) const;

	Sublists2ByStrings tripsByRegions() const;
	NumbersByStringsVec numbersByRegions(size_t max_num) const;

	SublistsByStrings tripsByCountries() const;
	NumbersByStringsVec numbersByCountries(size_t max_num) const;
	ListOfStrings listOfCountries() const;

	SublistsByStrings tripsByCities() const;
	NumbersByStringsVec numbersByCities(size_t max_num) const;
	ListOfStrings listOfCities(const QString& country) const;

	using CitiesByCountries = std::unordered_map<QString, std::set<QString>>;
	CitiesByCountries citiesByCountries() const;
	NumbersByStringsVec numbersCitiesByCountries(size_t max_num) const;

	using PlacesByCountries = std::unordered_map<QString, std::set<QString>>;
	PlacesByCountries placesByCountries() const;

	SublistsByStrings tripsByTags() const;
	NumbersByStringsVec numbersByTags(size_t max_num) const;
	ListOfStrings listOfTags() const;

	Sublists3ByStrings tripsByPlacesTree() const;

	static uint32_t countryNumInSublist(const QString& country, const SubListContainer& sublist);
	static uint32_t cityNumInSublist(const QString& city, const SubListContainer& sublist);
};

} // namespace Trips
