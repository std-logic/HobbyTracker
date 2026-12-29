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
	_label_accommodation_num->setToolTip(accommodationTooltip(
			summary.accommodation_num, summary.accommodation_num_by_types));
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

QString Trips::WidgetSummary::accommodationTooltip(uint32_t num,
		const std::array<uint32_t, num_of_accommodation_types>& num_by_types)
{
	QString text;
	for (size_t i = 0; i < num_of_accommodation_types; ++i) {
		if (num_by_types[i] > 0) {
			if (text.isEmpty()) { text += Helper::htmlTableStart(); }
			text += Helper::htmlTableRow(
					Data::accommodationFullPluralName(static_cast<AccommodationTypes>(i)),
					Helper::percentShortString(num_by_types[i], num)
			);
		}
	}
	if (!text.isEmpty()) { text += Helper::htmlTableEnd(); }
	return text;
}
