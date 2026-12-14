#include "TripsDataList.h"

#include <common/Regions.h>

#include <unordered_set>

Trips::DataList::Summary Trips::DataList::summary() const
{
	Summary sum;
	std::unordered_set<QString> list_of_cities;
	for (const auto& data : _data_list) {
		Helper::checkMinMax(data.year(), &sum.min_year, &sum.max_year);
		sum.total_time += data.time();
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			const auto& point = data.point(i);
			if (point.type == PointTypes::Country) {
				sum.list_of_countries.insert(point.name);
			} else if (point.type == PointTypes::City) {
				list_of_cities.insert(point.name);
			}
			sum.accommodation_num += point.accommodation.size();
			for (auto accommodation : point.accommodation) {
				if (accommodation < AccommodationTypes::NumOfAccommodationTypes) {
					++sum.accommodation_num_by_types[static_cast<size_t>(accommodation)];
				}
			}
		}
	}
	sum.trips_num = _data_list.size();
	sum.countries_num = sum.list_of_countries.size();
	sum.cities_num = list_of_cities.size();
	return sum;
}

void Trips::DataList::sort()
{
	std::ranges::sort(_data_list, {}, &Data::dateStart);
}

Trips::DataList::NumbersByStrings Trips::DataList::numbersByYears(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.year(); },
			[](uint32_t val, uint32_t step) { return Helper::epochString(val, step); });
}

Trips::DataList::SublistsByStrings Trips::DataList::tripsByCountries() const
{
	return sublistsByStrings(&Data::countriesUnique);
}

Trips::DataList::NumbersByStringsVec Trips::DataList::numbersByCountries(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::countriesUnique), max_num);
}

Trips::DataList::ListOfStrings Trips::DataList::listOfCountries() const
{
	return listOfStrings(&Data::countriesUnique);
}

Trips::DataList::Sublists2ByStrings Trips::DataList::tripsByRegions() const
{
	Sublists2ByStrings list;
	for (const auto& data : _data_list) {
		const auto countries = data.countriesUnique();
		for (const auto& country : countries) {
			auto region = Regions::region(country);
			list[region][country].push_back(&data);
		}
	}
	return list;
}

Trips::DataList::NumbersByStringsVec Trips::DataList::numbersByRegions(size_t max_num) const
{
	NumbersByStrings list;
	for (const auto& data : _data_list) {
		const auto countries = data.countriesUnique();
		std::set<QString> unique_regions;
		for (const auto& country : countries) {
			auto region = Regions::region(country);
			if (!unique_regions.contains(region)) {
				unique_regions.insert(region);
				++list[region];
			}
		}
	}
	return sortedVec(list, max_num);
}

Trips::DataList::SublistsByStrings Trips::DataList::tripsByTags() const
{
	return sublistsByStrings(&Data::tags);
}

Trips::DataList::NumbersByStringsVec Trips::DataList::numbersByTags(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::tags), max_num);
}

Trips::DataList::ListOfStrings Trips::DataList::listOfTags() const
{
	return listOfStrings(&Data::tags);
}
