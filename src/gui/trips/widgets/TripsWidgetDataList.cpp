#include "TripsWidgetDataList.h"
#include "../common/TripsCommon.h"
#include "../data/TripsDataList.h"

#include <gui/base/widgets/BaseWidgetTreeItem.h>

#include <common/Regions.h>

#include <QDate>

Trips::WidgetDataList::WidgetDataList(QWidget* parent)
	: Base::WidgetTree{parent}
{
}

void Trips::WidgetDataList::update(const DataList& data_list)
{
	clear();
	setRootIsDecorated(static_cast<DataListViewModes>(_view_mode) != DataListViewModes::Simple);
	switch (static_cast<DataListViewModes>(_view_mode)) {
		case DataListViewModes::ByYears:		showByYears(data_list);			break;
		case DataListViewModes::ByRegions:		showByRegions(data_list);		break;
		case DataListViewModes::ByCountries:	showByCountries(data_list);		break;
		case DataListViewModes::ByCities:		showByCities(data_list);		break;
		case DataListViewModes::ByCitiesNum:	showByCitiesNum(data_list);		break;
		case DataListViewModes::ByTags:			showByTags(data_list);			break;
		case DataListViewModes::PlacesTree:		showPlacesTree(data_list);		break;
		case DataListViewModes::Simple:			showSimple(data_list);			break;
		default: return;
	}
	updateSearch();
}

void Trips::WidgetDataList::showByYears(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_COUNT, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_DATE, CLMN_POINTS});
	initColumns({tr("Год / Даты"), tr("К-во"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_SMALL, WIDTH_COUNT, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE, Qt::DescendingOrder);

	auto trips_by_years = data_list.tripsByYears();
	auto curr_year = QString::number(QDate::currentDate().year());

	for (const auto& [year, trips] : trips_by_years) {
		auto item_year = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_year->setText(CLMN_DATE, year);
		item_year->setNumb(CLMN_COUNT, trips.size());
		if (year == curr_year) { item_year->setExpanded(true); }
		uint32_t year_time = 0;
		int year_int = year.toInt();

		for (const auto trip : trips) {
			auto item_trip = new Base::WidgetTreeItem(item_year);
			item_trip->setText(CLMN_DATE, trip->dates());
			auto trip_time = trip->timeCalculated(year_int);
			item_trip->setNumb(CLMN_TIME, trip_time);
			item_trip->setText(CLMN_POINTS, trip->pointsToString(year_int));
			item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip->photoLink());
			item_trip->setHoveredToolTip(trip->summaryString());
			item_trip->setId(trip->id());
			if (trip->isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
			year_time += trip_time;
		}

		item_year->setNumb(CLMN_TIME, year_time);
	}
}

void Trips::WidgetDataList::showByRegions(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_COUNT, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_DATE, CLMN_POINTS});
	initColumns({tr("Регион / Страна / Даты"), tr("К-во"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_SMALL, WIDTH_COUNT, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE);

	auto trips_by_regions = data_list.tripsByRegions();

	for (const auto& [region, trips_by_countries] : trips_by_regions) {
		auto item_region = new Base::WidgetTreeItem(this, Global::Colors::tree_level_2);
		item_region->setText(CLMN_DATE, region);
		std::unordered_set<QString> present_countries;
		std::unordered_set<QString> ids;

		for (const auto& [country, trips] : trips_by_countries) {
			auto item_country = new Base::WidgetTreeItem(item_region, Global::Colors::tree_level_1);
			item_country->setCountry(CLMN_DATE, country);
			item_country->setNumb(CLMN_COUNT, DataList::countryNumInSublist(country, trips));
			present_countries.insert(country);

			for (const auto trip : trips) {
				auto item_trip = new Base::WidgetTreeItem(item_country);
				item_trip->setText(CLMN_DATE, trip->dates());
				item_trip->setNumb(CLMN_TIME, trip->timeCalculated());
				item_trip->setText(CLMN_POINTS, trip->pointsToString());
				item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip->photoLink());
				item_trip->setHoveredToolTip(trip->summaryString());
				item_trip->setId(trip->id());
				ids.insert(trip->id());
				if (trip->isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
			}
		}

		item_region->setNumb(CLMN_COUNT, ids.size());
		item_region->setHoveredToolTip(Regions::progress(region, present_countries));
	}
}

void Trips::WidgetDataList::showByCountries(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_COUNT, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_DATE, CLMN_POINTS});
	initColumns({tr("Страна / Даты"), tr("К-во"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_SMALL, WIDTH_COUNT, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE);

	auto trips_by_countries = data_list.tripsByCountries();

	for (const auto& [country, trips] : trips_by_countries) {
		auto item_country = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_country->setText(CLMN_DATE, country);
		item_country->setNumb(CLMN_COUNT, DataList::countryNumInSublist(country, trips));

		for (const auto trip : trips) {
			auto item_trip = new Base::WidgetTreeItem(item_country);
			item_trip->setText(CLMN_DATE, trip->dates());
			item_trip->setNumb(CLMN_TIME, trip->timeCalculated());
			item_trip->setText(CLMN_POINTS, trip->pointsToString());
			item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip->photoLink());
			item_trip->setHoveredToolTip(trip->summaryString());
			item_trip->setId(trip->id());
			if (trip->isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
		}
	}
}

void Trips::WidgetDataList::showByCities(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_COUNT, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_DATE, CLMN_POINTS});
	initColumns({tr("Город / Даты"), tr("К-во"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_BIG, WIDTH_COUNT, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE);

	auto trips_by_cities = data_list.tripsByCities();

	for (const auto& [city, trips] : trips_by_cities) {
		auto item_city = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_city->setText(CLMN_DATE, city);
		item_city->setNumb(CLMN_COUNT, DataList::cityNumInSublist(city.section(", ", -1), trips));

		for (const auto trip : trips) {
			auto item_trip = new Base::WidgetTreeItem(item_city);
			item_trip->setText(CLMN_DATE, trip->dates());
			item_trip->setNumb(CLMN_TIME, trip->timeCalculated());
			item_trip->setText(CLMN_POINTS, trip->pointsToString());
			item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip->photoLink());
			item_trip->setHoveredToolTip(trip->summaryString());
			item_trip->setId(trip->id());
			if (trip->isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
		}
	}
}

void Trips::WidgetDataList::showByCitiesNum(const DataList& data_list)
{
	enum Columns {CLMN_CITIES, CLMN_COUNT};
	setSearchColumns({CLMN_CITIES});
	initColumns({tr("Страна / Город"), tr("К-во")},
				{WIDTH_DATE_BIG, 0});
	initSorting(CLMN_CITIES);

	auto cities_by_countries = data_list.citiesByCountries();

	for (const auto& [country, cities] : cities_by_countries) {
		auto item_country = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_country->setCountry(CLMN_CITIES, country);
		item_country->setNumb(CLMN_COUNT, cities.size());

		for (const auto& city : cities) {
			auto item_city = new Base::WidgetTreeItem(item_country);
			item_city->setText(CLMN_CITIES, city);
		}
	}
}

void Trips::WidgetDataList::showByTags(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_COUNT, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_POINTS});
	initColumns({tr("Тег / Даты"), tr("К-во"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_SMALL, WIDTH_COUNT, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE);

	auto trips_by_tags = data_list.tripsByTags();

	for (const auto& [tag, trips] : trips_by_tags) {
		auto item_tag = new Base::WidgetTreeItem(this, Global::Colors::tree_level_1);
		item_tag->setText(CLMN_DATE, tag);
		item_tag->setNumb(CLMN_COUNT, trips.size());

		for (const auto trip : trips) {
			auto item_trip = new Base::WidgetTreeItem(item_tag);
			item_trip->setText(CLMN_DATE, trip->dates());
			item_trip->setNumb(CLMN_TIME, trip->timeCalculated());
			item_trip->setText(CLMN_POINTS, trip->pointsToString());
			item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip->photoLink());
			item_trip->setHoveredToolTip(trip->summaryString());
			item_trip->setId(trip->id());
			if (trip->isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
		}
	}
}

void Trips::WidgetDataList::showPlacesTree(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_COUNT, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_DATE, CLMN_POINTS});
	initColumns({tr("Страна / Тип / Название / Даты"), tr("К-во"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_BIG, WIDTH_COUNT, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE);

	auto types_by_countries = data_list.tripsByPlacesTree();

	for (const auto& [country, names_by_types] : types_by_countries) {
		auto item_country = new Base::WidgetTreeItem(this, Global::Colors::tree_level_3);
		item_country->setCountry(CLMN_DATE, country);
		uint32_t country_visit_num = 0;

		for (const auto& [type, trips_by_names] : names_by_types) {
			auto item_type = new Base::WidgetTreeItem(item_country, Global::Colors::tree_level_2);
			item_type->setText(CLMN_DATE, type);
			uint32_t type_visit_num = 0;

			for (const auto& [name, trips] : trips_by_names) {
				auto item_name = new Base::WidgetTreeItem(item_type, Global::Colors::tree_level_1);
				item_name->setText(CLMN_DATE, name);
				uint32_t name_visit_num = DataList::cityNumInSublist(name, trips);
				item_name->setNumb(CLMN_COUNT, name_visit_num);
				type_visit_num += name_visit_num;

				for (const auto trip : trips) {
					auto item_trip = new Base::WidgetTreeItem(item_name);
					item_trip->setText(CLMN_DATE, trip->dates());
					item_trip->setNumb(CLMN_TIME, trip->timeCalculated());
					item_trip->setText(CLMN_POINTS, trip->pointsToString());
					item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip->photoLink());
					item_trip->setHoveredToolTip(trip->summaryString());
					item_trip->setId(trip->id());
					if (trip->isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
				}
			}

			item_type->setNumb(CLMN_COUNT, type_visit_num);
			country_visit_num += type_visit_num;
		}

		item_country->setNumb(CLMN_COUNT, country_visit_num);
	}
}

void Trips::WidgetDataList::showSimple(const DataList& data_list)
{
	enum Columns {CLMN_DATE, CLMN_TIME, CLMN_POINTS, CLMN_PHOTOS};
	setSearchColumns({CLMN_POINTS});
	initColumns({tr("Даты"), tr("Дней"), tr("Маршрут"), ""},
				{WIDTH_DATE_SMALL, WIDTH_TIME, WIDTH_POINTS, WIDTH_PHOTOS});
	initPhotoColumn(CLMN_PHOTOS);
	initSorting(CLMN_DATE, Qt::DescendingOrder);

	for (const auto& trip : data_list) {
		auto item_trip = new Base::WidgetTreeItem(this);
		item_trip->setText(CLMN_DATE, trip.dates());
		item_trip->setNumb(CLMN_TIME, trip.timeCalculated());
		item_trip->setText(CLMN_POINTS, trip.pointsToString());
		item_trip->setPhotoLink(CLMN_PHOTOS, _photo_dir, trip.photoLink());
		item_trip->setHoveredToolTip(trip.summaryString());
		item_trip->setId(trip.id());
		if (trip.isCurr()) { item_trip->setBackgroundEverywhere(Colors::curr_trip); }
	}
}
