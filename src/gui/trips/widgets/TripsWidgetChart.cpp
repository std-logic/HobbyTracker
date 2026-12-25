#include "TripsWidgetChart.h"
#include "../common/TripsCommon.h"
#include "../data/TripsDataList.h"

Trips::WidgetChart::WidgetChart(QWidget* parent)
	: Base::WidgetChart{parent}
{
}

void Trips::WidgetChart::update(const DataList& data_list)
{
	clearChart();
	switch (static_cast<ChartViewModes>(_view_mode)) {
		case ChartViewModes::ByYears:		showByYears(data_list);			break;
		case ChartViewModes::ByTime:		showByTime(data_list);			break;
		case ChartViewModes::ByDuration:	showByDuration(data_list);		break;
		case ChartViewModes::ByRegions:		showByRegions(data_list);		break;
		case ChartViewModes::ByCountries:	showByCountries(data_list);		break;
		case ChartViewModes::ByCities:		showByCities(data_list);		break;
		case ChartViewModes::ByCitiesNum:	showByCitiesNum(data_list);		break;
		case ChartViewModes::ByTags:		showByTags(data_list);			break;
		default: return;
	}
}

void Trips::WidgetChart::showByYears(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение путешествий по годам"));
	updateBars(data_list.numbersByYears(1, DataList::RangeTypes::Linear));
}

void Trips::WidgetChart::showByTime(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение дней по годам"));
	updateBars(data_list.timeByYears(1, DataList::RangeTypes::Linear));
}

void Trips::WidgetChart::showByDuration(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение путешествий по длительности"));
	updateBars(data_list.numbersByDuration(1, DataList::RangeTypes::LinearWithMax, 0, 30));
}

void Trips::WidgetChart::showByRegions(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по регионам"));
	updateBars(data_list.numbersByRegions(10));
}

void Trips::WidgetChart::showByCountries(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по странам"));
	updateBars(data_list.numbersByCountries(10));
}

void Trips::WidgetChart::showByCities(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по городам"));
	updateBars(data_list.numbersByCities(10));
}

void Trips::WidgetChart::showByCitiesNum(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение городов по странам"));
	updateBars(data_list.numbersCitiesByCountries(10));
}

void Trips::WidgetChart::showByTags(const DataList& data_list)
{
	chart()->setTitle(tr("Распределение по тегам"));
	updateBars(data_list.numbersByTags(10));
}
