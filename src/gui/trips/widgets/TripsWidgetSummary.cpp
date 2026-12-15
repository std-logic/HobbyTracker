#include "TripsWidgetSummary.h"
#include "../data/TripsDataList.h"

#include <common/Helper.h>
#include <common/Regions.h>

#include <QLabel>

Trips::WidgetSummary::WidgetSummary(QWidget* parent)
	: Base::WidgetSummary{parent}
{
	initWidgets();
}

void Trips::WidgetSummary::update(const DataList& data_list)
{
	if (data_list.empty()) {
		clear();
		return;
	}

	auto summary = data_list.summary();

	_label_years->setText(Helper::yearString(summary.min_year, summary.max_year));
	_label_countries_num->setText(QString::number(summary.countries_num));
	_label_countries_num->setToolTip(Regions::progress(summary.list_of_countries));
	_label_cities_num->setText(QString::number(summary.cities_num));
	_label_accommodation_num->setText(QString::number(summary.accommodation_num));
	_label_trips_num->setText(QString::number(summary.trips_num));
	_label_total_time->setText(QString::number(summary.total_time));
}

void Trips::WidgetSummary::initWidgets()
{
	addWidget(tr("Годы:"), _label_years);
	addWidget(tr("Стран:"), _label_countries_num);
	addWidget(tr("Городов:"), _label_cities_num);
	addWidget(tr("Жилья:"), _label_accommodation_num);
	addWidget(tr("Путешествий:"), _label_trips_num);
	addWidget(tr("Дней:"), _label_total_time, 0);

	addStretch();
}
