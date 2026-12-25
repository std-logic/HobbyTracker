#include "FlightsDataList.h"

#include <common/Regions.h>

#include <unordered_set>

Flights::DataList::Summary Flights::DataList::summary() const
{
	Summary sum;
	std::unordered_set<QString> list_of_cities, list_of_airports;
	for (const auto& data : _data_list) {
		Helper::checkMinMax(data.year(), &sum.min_year, &sum.max_year);
		sum.flights_num += data.flightsNum();
		sum.dist += data.distTotal();
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			sum.list_of_countries.insert(data.country(i));
			list_of_cities.insert(data.city(i));
			list_of_airports.insert(data.airport(i));
			if (i > 0) {
				if (data.country(i) == data.country(i-1)) {
					++sum.local_num;
				}
			}
		}
	}
	sum.international_num = sum.flights_num - sum.local_num;
	sum.countries_num = sum.list_of_countries.size();
	sum.cities_num = list_of_cities.size();
	sum.airports_num = list_of_airports.size();
	return sum;
}

void Flights::DataList::sort()
{
	std::ranges::stable_sort(_data_list, {}, &Data::date);
}

Flights::DataList::SublistsByStrings Flights::DataList::flightsByYears(uint32_t step) const
{
	return sublistsByEpochStrings(&Data::year, step);
}

Flights::DataList::NumbersByStrings Flights::DataList::numbersByYears(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.year(); },
			[](const Data& data, uint32_t /*val*/) { return data.flightsNum(); },
			[](uint32_t val, uint32_t step) { return Helper::epochString(val, step); });
}

Flights::DataList::Sublists2ByStrings Flights::DataList::flightsByRegions() const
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

Flights::DataList::NumbersByStringsVec Flights::DataList::numbersByRegions(size_t max_num) const
{
	NumbersByStrings list;
	for (const auto& data : _data_list) {
		const auto countries = data.countriesAll();
		for (const auto& country : countries) {
			auto region = Regions::region(country);
			++list[region];
		}
	}
	return sortedVec(list, max_num);
}

Flights::DataList::SublistsByStrings Flights::DataList::flightsByCountries() const
{
	return sublistsByStrings(&Data::countriesUnique);
}

Flights::DataList::NumbersByStringsVec Flights::DataList::numbersByCountries(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::countriesAll), max_num);
}

Flights::DataList::ListOfStrings Flights::DataList::listOfCountries() const
{
	return listOfStrings(&Data::countriesUnique);
}

Flights::DataList::SublistsByStrings Flights::DataList::flightsByCities() const
{
	return sublistsByStrings(&Data::citiesUnique);
}

Flights::DataList::NumbersByStringsVec Flights::DataList::numbersByCities(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::citiesAll), max_num);
}

Flights::DataList::ListOfStrings Flights::DataList::listOfCities(const QString& country) const
{
	ListOfStrings list;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			if (data.country(i) == country) {
				list.insert(data.city(i));
			}
		}
	}
	return list;
}

Flights::DataList::SublistsByStrings Flights::DataList::flightsByAirports() const
{
	return sublistsByStrings(&Data::airportsUnique);
}

Flights::DataList::NumbersByStringsVec Flights::DataList::numbersByAirports(size_t max_num) const
{
	return sortedVec(numbersByStrings(&Data::airportsAll), max_num);
}

Flights::DataList::ListOfStrings Flights::DataList::listOfAirports(const QString& city) const
{
	ListOfStrings list;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			if (data.city(i) == city) {
				list.insert(data.airport(i));
			}
		}
	}
	return list;
}

Flights::DataList::AirportsByCountries Flights::DataList::airportsByCountries() const
{
	AirportsByCountries list;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.pointsNum(); ++i) {
			list[data.country(i)].insert(data.cityAirport(i));
		}
	}
	return list;
}

Flights::DataList::NumbersByStringsVec Flights::DataList::numbersAirportsByCountries(size_t max_num) const
{
	auto airports_by_countries = airportsByCountries();
	NumbersByStrings list;
	for (const auto& [country, airports] : airports_by_countries) {
		list[country] = airports.size();
	}
	return sortedVec(list, max_num);
}

Flights::DataList::SublistsByStrings Flights::DataList::flightsByRoutes() const
{
	SublistsByStrings list;
	for (const auto& data : _data_list) {
		for (size_t i = 0; i < data.flightsNum(); ++i) {
			QString flight_reversed = data.flightReversedToString(i);
			if (list.contains(flight_reversed)) {
				list[flight_reversed].push_back(&data);
			} else {
				QString flight = data.flightToString(i);
				list[flight].push_back(&data);
			}
		}
	}
	return list;
}

uint32_t Flights::DataList::flightsNumInSublist(const SubListContainer& sublist)
{
	uint32_t flights_num = 0;
	for (auto data : sublist) {
		flights_num += data->flightsNum();
	}
	return flights_num;
}

uint32_t Flights::DataList::distInSublist(const SubListContainer& sublist)
{
	uint32_t dist = 0;
	for (auto data : sublist) {
		dist += data->distTotal();
	}
	return dist;
}

uint32_t Flights::DataList::countryNumInSublist(const QString& country,
												const SubListContainer& sublist)
{
	uint32_t country_num = 0;
	for (auto data : sublist) {
		for (size_t i = 0; i < data->pointsNum(); ++i) {
			if (data->country(i) == country) {
				++country_num;
			}
		}
	}
	return country_num;
}

uint32_t Flights::DataList::cityNumInSublist(const QString& city,
											 const SubListContainer& sublist)
{
	uint32_t city_num = 0;
	for (auto data : sublist) {
		for (size_t i = 0; i < data->pointsNum(); ++i) {
			if (data->city(i) == city) {
				++city_num;
			}
		}
	}
	return city_num;
}

uint32_t Flights::DataList::airportNumInSublist(const QString& airport,
												const SubListContainer& sublist)
{
	uint32_t airport_num = 0;
	for (auto data : sublist) {
		for (size_t i = 0; i < data->pointsNum(); ++i) {
			if (data->airport(i) == airport) {
				++airport_num;
			}
		}
	}
	return airport_num;
}

Flights::DataList::DistList Flights::DataList::distList() const
{
	DistList dist_list;
	for (const auto& data : _data_list) {
		for (size_t i = 1; i < data.pointsNum(); ++i) {
			uint32_t dist = data.dist(i);
			if (dist > 0) {
				QString from = data.airport(i-1);
				QString to = data.airport(i);
				dist_list[from+to] = dist_list[to+from] = dist;
			}
		}
	}
	return dist_list;
}

Flights::DataList::NumbersByStrings Flights::DataList::distByYears(uint32_t step,
		RangeTypes range_type, uint32_t required_min, uint32_t required_max) const
{
	return numbersInRange(step, range_type, required_min, required_max,
			[](const Data& data) { return data.year(); },
			[](const Data& data, uint32_t /*val*/) { return data.distTotal(); },
			[](uint32_t val, uint32_t step) { return Helper::epochString(val, step); });
}
