#pragma once

#include "FlightsData.h"

#include <gui/base/data/BaseDataList.h>

namespace Flights
{

class DataList : public Base::DataList<Data>
{
public:
	DataList() = default;

	struct Summary
	{
		uint32_t min_year = Global::undefined_value;
		uint32_t max_year = Global::undefined_value;
		uint32_t flights_num = 0;
		uint32_t local_num = 0;
		uint32_t international_num = 0;
		uint32_t countries_num = 0;
		uint32_t cities_num = 0;
		uint32_t airports_num = 0;
		uint32_t dist = 0;
		std::unordered_set<QString> list_of_countries;
	};
	Summary summary() const;

	void sort() override;

	SublistsByStrings flightsByYears(uint32_t step = 1) const;
	NumbersByStrings numbersByYears(uint32_t step = 1,
			RangeTypes range_type = RangeTypes::Discrete,
			uint32_t required_min = 0, uint32_t required_max = 0) const;

	Sublists2ByStrings flightsByRegions() const;
	NumbersByStringsVec numbersByRegions(size_t max_num) const;

	SublistsByStrings flightsByCountries() const;
	NumbersByStringsVec numbersByCountries(size_t max_num) const;
	ListOfStrings listOfCountries() const;

	SublistsByStrings flightsByCities() const;
	NumbersByStringsVec numbersByCities(size_t max_num) const;
	ListOfStrings listOfCities(const QString& country) const;

	SublistsByStrings flightsByAirports() const;
	NumbersByStringsVec numbersByAirports(size_t max_num) const;
	ListOfStrings listOfAirports(const QString& city) const;

	using AirportsByCountries = std::unordered_map<QString, std::unordered_set<QString>>;
	AirportsByCountries airportsByCountries() const;
	NumbersByStringsVec numbersAirportsByCountries(size_t max_num) const;

	SublistsByStrings flightsByRoutes() const;

	static uint32_t flightsNumInSublist(const SubListContainer& sublist);
	static uint32_t distInSublist(const SubListContainer& sublist);
	static uint32_t countryNumInSublist(const QString& country, const SubListContainer& sublist);
	static uint32_t cityNumInSublist(const QString& city, const SubListContainer& sublist);
	static uint32_t airportNumInSublist(const QString& airport, const SubListContainer& sublist);

	using DistList = std::unordered_map<QString, uint32_t>;
	DistList distList() const;
	NumbersByStrings distByYears(uint32_t step = 1,
			RangeTypes range_type = RangeTypes::Discrete,
			uint32_t required_min = 0, uint32_t required_max = 0) const;
};

} // namespace Flights
