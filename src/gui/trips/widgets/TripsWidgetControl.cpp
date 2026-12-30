#include "TripsWidgetControl.h"
#include "../common/TripsCommon.h"

Trips::WidgetControl::WidgetControl(QWidget* parent)
	: Base::WidgetControl{parent}
{
	initWidgets();
}

void Trips::WidgetControl::start()
{
	_button_data_list->setChecked(true);
}

void Trips::WidgetControl::initWidgets()
{
	addButtonSave();

	// data list
	{
		addSpacing();
		addButtonShow(_button_data_list, tr("Список"), &WidgetControl::showDataList);
		addButtonAdd(_button_add_data, &WidgetControl::addData);
		addButtonCollapse(_button_collapse_data_list, &WidgetControl::collapseDataList);
		addButtonExpand(_button_expand_data_list, &WidgetControl::expandDataList);
		addComboBox(_combo_data_list_view_mode, &WidgetControl::setDataListViewMode, {
				{tr("По годам"), static_cast<int>(DataListViewModes::ByYears)},
				{tr("По регионам"), static_cast<int>(DataListViewModes::ByRegions)},
				{tr("По странам"), static_cast<int>(DataListViewModes::ByCountries)},
				{tr("По городам"), static_cast<int>(DataListViewModes::ByCities)},
				{tr("По к-ву городов"), static_cast<int>(DataListViewModes::ByCitiesNum)},
				{tr("По тегам"), static_cast<int>(DataListViewModes::ByTags)},
				{tr("Полное древо"), static_cast<int>(DataListViewModes::PlacesTree)},
				{tr("Простой список"), static_cast<int>(DataListViewModes::Simple)},
		});

		_button_data_list->addSlaveWidgets({
			_button_add_data,
			_button_collapse_data_list,
			_button_expand_data_list,
			_combo_data_list_view_mode,
		});
	}

	// chart
	{
		addSpacing();
		addButtonShow(_button_chart, tr("Статистика"), &WidgetControl::showChart);
		addComboBox(_combo_chart_view_mode, &WidgetControl::setChartViewMode, {
				{tr("По количеству"), static_cast<int>(ChartViewModes::ByYears)},
				{tr("По дням"), static_cast<int>(ChartViewModes::ByTime)},
				{tr("По длительности"), static_cast<int>(ChartViewModes::ByDuration)},
				{tr("По регионам"), static_cast<int>(ChartViewModes::ByRegions)},
				{tr("По странам"), static_cast<int>(ChartViewModes::ByCountries)},
				{tr("По городам"), static_cast<int>(ChartViewModes::ByCities)},
				{tr("По к-ву городов"), static_cast<int>(ChartViewModes::ByCitiesNum)},
				{tr("По тегам"), static_cast<int>(ChartViewModes::ByTags)},
		});

		_button_chart->addSlaveWidgets({
			_combo_chart_view_mode,
		});
	}

	addStretch();
	addEditSearch();
	addButtonSettings();
}
