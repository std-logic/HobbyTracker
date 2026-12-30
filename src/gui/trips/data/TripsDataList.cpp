#include "TripsDataList.h"

#include <common/Regions.h>

#include <unordered_set>

Trips::DataList::Summary Trips::DataList::summary() const
{
	Summary sum;
	std::unordered_set<QString> list_of_cities;
	const Data::TripPoint* pre_NY_point = nullptr;
	for (const auto& data : _data_list) {
		Helper::checkMin(data.yearStart(), &sum.min_year);
		Helper::checkMax(data.yearEnd(), &sum.max_year);
		sum.total_time += data.timeCalculated();
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			const auto& point = data.point(i);
			switch (point.type) {
				case PointTypes::Country:
					sum.list_of_countries.insert(point.name);
				break;
				case PointTypes::City:
					list_of_cities.insert(point.name);
				break;
				case PointTypes::NewYear:
					if (i > 0) { pre_NY_point = &data.point(i-1); }
				break;
				default: break;
			}

			for (auto accommodation : point.accommodation_list) {
				if (accommodation >= AccommodationTypes::NumOfAccommodationTypes) {
					continue;
				}
				// if accommodation before NY == accommodation after NY -> glue them together
				if (pre_NY_point &&
					(pre_NY_point->type == point.type) &&
					(pre_NY_point->name == point.name) &&
					!pre_NY_point->accommodation_list.empty() &&
					(pre_NY_point->accommodation_list.back() == accommodation)) {
					pre_NY_point = nullptr;
					continue;
				}
				++sum.accommodation_num_by_types[static_cast<size_t>(accommodation)];
				++sum.accommodation_num;
			}

			if (point.type != PointTypes::NewYear) { pre_NY_point = nullptr; }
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

Trips::DataList::SublistsByStrings Trips::DataList::tripsByYears(uint32_t step) const
{
	return sublistsByEpochStrings(&Data::years, step);
}

Trips::DataList::NumbersByStrings Trips::DataList::numbersByYears(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.years(); },
			[](uint32_t val, uint32_t step) { return Helper::epochString(val, step); });
}

Trips::DataList::NumbersByStrings Trips::DataList::timeByYears(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.years(); },
			[](const Data& data, uint32_t val) { return data.timeCalculated(val); },
			[](uint32_t val, uint32_t step) { return Helper::epochString(val, step); });
}

Trips::DataList::NumbersByStrings Trips::DataList::numbersByDuration(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.timeCalculated(); },
			[](uint32_t val, uint32_t /*step*/)
					{ return QStringLiteral("%1").arg(val, 2, 10, QChar(' ')); });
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

Trips::DataList::SublistsByStrings Trips::DataList::tripsByCountries() const
{
	return sublistsByStrings(&Data::countriesUnique);
}

Trips::DataList::NumbersByStringsVec Trips::DataList::numbersByCountries(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::countriesAll), max_num);
}

Trips::DataList::ListOfStrings Trips::DataList::listOfCountries() const
{
	return listOfStrings(&Data::countriesUnique);
}

Trips::DataList::SublistsByStrings Trips::DataList::tripsByCities() const
{
	return sublistsByStrings(&Data::citiesUnique);
}

Trips::DataList::NumbersByStringsVec Trips::DataList::numbersByCities(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::citiesAll), max_num);
}

Trips::DataList::ListOfStrings Trips::DataList::listOfCities(const QString& country) const
{
	ListOfStrings list;
	for (const auto& data : _data_list) {
		bool country_ok = false;
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			const auto& point = data.point(i);
			if (point.type == PointTypes::Country) {
				country_ok = (point.name == country);
			} else if (point.type == PointTypes::City) {
				if (country_ok) {
					list.insert(point.name);
				}
			}
		}
	}
	return list;
}

Trips::DataList::CitiesByCountries Trips::DataList::citiesByCountries() const
{
	CitiesByCountries list;
	QString country;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			const auto& point = data.point(i);
			if (point.type == PointTypes::Country) {
				country = point.name;
			} else if (point.type == PointTypes::City) {
				if (!country.isEmpty()) {
					list[country].insert(point.name);
				}
			}
		}
	}
	return list;
}

Trips::DataList::NumbersByStringsVec Trips::DataList::numbersCitiesByCountries(size_t max_num) const
{
	auto cities_by_countries = citiesByCountries();
	NumbersByStrings list;
	for (const auto& [country, cities] : cities_by_countries) {
		list[country] = cities.size();
	}
	return sortedVec(list, max_num);
}

Trips::DataList::PlacesByCountries Trips::DataList::placesByCountries() const
{
	PlacesByCountries list;
	QString country;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			const auto& point = data.point(i);
			if (point.type == PointTypes::Country) {
				country = point.name;
			} else if (point.type == PointTypes::Place) {
				if (!country.isEmpty()) {
					list[country].insert(point.name);
				}
			}
		}
	}
	return list;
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

Trips::DataList::Sublists3ByStrings Trips::DataList::tripsByPlacesTree() const
{
	Sublists3ByStrings list;
	QString country;
	for (const auto& data : _data_list) {
		std::set<QString> unique_cities, unique_places;
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			const auto& point = data.point(i);
			switch (point.type) {
				case PointTypes::Country:
					country = point.name;
				break;
				case PointTypes::City:
					if (!country.isEmpty() && !unique_cities.contains(point.name)) {
						unique_cities.insert(point.name);
						list[country][tr("Города")][point.name].push_back(&data);
					}
				break;
				case PointTypes::Place:
					if (!country.isEmpty() && !unique_places.contains(point.name)) {
						unique_places.insert(point.name);
						list[country][tr("Места")][point.name].push_back(&data);
					}
				break;
				default: break;
			}
		}
	}
	return list;
}

uint32_t Trips::DataList::countryNumInSublist(const QString& country,
											  const SubListContainer& sublist)
{
	uint32_t country_num = 0;
	for (auto data : sublist) {
		for (size_t i = 0; i < data->pointsNum(); ++i) {
			const auto& point = data->point(i);
			if ((point.type == PointTypes::Country) && (point.name == country)) {
				++country_num;
			}
		}
	}
	return country_num;
}

uint32_t Trips::DataList::cityNumInSublist(const QString& city,
										   const SubListContainer& sublist)
{
	uint32_t city_num = 0;
	for (auto data : sublist) {
		for (size_t i = 0; i < data->pointsNum(); ++i) {
			const auto& point = data->point(i);
			if (((point.type == PointTypes::City) ||
				 (point.type == PointTypes::Place)) &&
				(point.name == city)) {
				if (i >= 2) {
					// if city before NY == city after NY -> glue them together
					const auto& prev_point = data->point(i-1);
					if (prev_point.type == PointTypes::NewYear) {
						const auto& pre_NY_point = data->point(i-2);
						if ((pre_NY_point.type == point.type) &&
							(pre_NY_point.name == city)) {
							continue;
						}
					}
				}
				++city_num;
			}
		}
	}
	return city_num;
}
