#include "FlightsWidgetChart.h"
#include "../common/FlightsCommon.h"
#include "../data/FlightsDataList.h"

Flights::WidgetChart::WidgetChart(QWidget* parent)
	: Base::WidgetChart{parent}
{
}

void Flights::WidgetChart::update(const DataList& data_list)
{
	clearChart();
	switch (static_cast<ChartViewModes>(_view_mode)) {
		case ChartViewModes::ByFlights:		showByFlights(data_list);		break;
		case ChartViewModes::ByDist:		showByDist(data_list);			break;
		case ChartViewModes::ByRegions:		showByRegions(data_list);		break;
		case ChartViewModes::ByCountries:	showByCountries(data_list);		break;
		case ChartViewModes::ByCities:		showByCities(data_list);		break;
		case ChartViewModes::ByAirports:	showByAirports(data_list);		break;
		case ChartViewModes::ByAirportsNum:	showByAirportsNum(data_list);	break;
		default: return;
	}
}

void Flights::WidgetChart::showByFlights(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение полётов по годам"));
	updateBars(data_list.numbersByYears(1, DataList::RangeTypes::Linear));
}

void Flights::WidgetChart::showByDist(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение километров по годам"));
	updateBars(data_list.distByYears(1, DataList::RangeTypes::Linear));
}

void Flights::WidgetChart::showByRegions(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по регионам"));
	updateBars(data_list.numbersByRegions(10));
}

void Flights::WidgetChart::showByCountries(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по странам"));
	updateBars(data_list.numbersByCountries(10));
}

void Flights::WidgetChart::showByCities(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по городам"));
	updateBars(data_list.numbersByCities(10));
}

void Flights::WidgetChart::showByAirports(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по аэропортам"));
	updateBars(data_list.numbersByAirports(10));
}

void Flights::WidgetChart::showByAirportsNum(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение аэропортов по странам"));
	updateBars(data_list.numbersAirportsByCountries(10));
}
